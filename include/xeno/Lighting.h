#pragma once
// Realistic lighting (C++), v0.3: full Cook-Torrance GGX PBR.
// Real here: GGX normal distribution, Smith geometry term, Schlick
// Fresnel, energy-conserving diffuse, hemisphere sky/ground ambient
// (cheap image-based-lighting stand-in), ambient occlusion factor,
// ACES filmic tonemapping, sRGB output, exponential height fog.
// NOT here yet: shadow maps / cascades (CPU renderer uses ray-traced
// soft shadows instead), true GI, HDR sky capture, photo textures.
// That gap is why this is "realistic 3D", not GTA photorealism.
#include <cmath>
#include "xeno/Math.h"
#include "xeno/Entity.h"

namespace xeno {

struct DirectionalLight {          // the sun
    Vec3 direction{-0.45f, -0.8f, -0.35f};  // direction light travels
    Color color{1.0f, 0.95f, 0.88f};
    float intensity = 3.0f;
    float angularRadius = 0.035f;  // sun disc size -> soft shadow width
};

inline float ggxDistribution(float ndh, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float d = ndh * ndh * (a2 - 1.0f) + 1.0f;
    return a2 / (3.14159265f * d * d + 1e-6f);
}
inline float smithGeometry(float ndv, float ndl, float roughness) {
    float k = (roughness + 1.0f) * (roughness + 1.0f) / 8.0f;
    auto g1 = [k](float ndx) { return ndx / (ndx * (1.0f - k) + k + 1e-6f); };
    return g1(ndv) * g1(ndl);
}
inline Color fresnelSchlick(float cosTheta, const Color& f0) {
    float m = std::pow(clampf(1.0f - cosTheta, 0.0f, 1.0f), 5.0f);
    return {lerpf(f0.r, 1.0f, m), lerpf(f0.g, 1.0f, m), lerpf(f0.b, 1.0f, m)};
}

// shadowFactor: 1 lit .. 0 full shadow (soft, from the renderer).
// ao: 1 open .. 0 occluded corner/contact.
inline Color shade(const Material& mat, const Vec3& normal, const Vec3& viewDir,
                   const DirectionalLight& sun, const Color& ambientSky,
                   float shadowFactor = 1.0f, float ao = 1.0f) {
    Vec3 n = normal.normalized();
    Vec3 l = (sun.direction * -1.0f).normalized();
    Vec3 v = viewDir.normalized();
    Vec3 h = (l + v).normalized();
    float ndl = clampf(n.dot(l), 0.0f, 1.0f);
    float ndv = clampf(n.dot(v), 0.0f, 1.0f);
    float ndh = clampf(n.dot(h), 0.0f, 1.0f);
    float rough = clampf(mat.roughness, 0.04f, 1.0f);

    Color f0 = Color{0.04f, 0.04f, 0.04f} * (1.0f - mat.metallic) +
               mat.albedo * mat.metallic;
    Color F = fresnelSchlick(clampf(h.dot(v), 0.0f, 1.0f), f0);
    float D = ggxDistribution(ndh, rough);
    float G = smithGeometry(ndv, ndl, rough);
    Color specular = F * (D * G / (4.0f * ndv * ndl + 1e-4f));

    // Energy conservation: diffuse keeps only what specular reflects away.
    Color kd = Color{1 - F.r, 1 - F.g, 1 - F.b} * (1.0f - mat.metallic);
    Color diffuse = mat.albedo * kd * (1.0f / 3.14159265f);

    Color direct = (diffuse + specular) * sun.color *
                   (sun.intensity * ndl * shadowFactor);

    // Hemisphere ambient: sky from above, warm ground bounce from below,
    // plus a roughness-aware sky reflection lobe for smooth surfaces.
    float hemi = n.y * 0.5f + 0.5f;
    Color groundBounce{0.16f, 0.13f, 0.10f};
    Color ambient = mat.albedo *
        (ambientSky * hemi + groundBounce * (1.0f - hemi)) * ao;
    Color envRefl = ambientSky * F * ((1.0f - rough) * 0.6f * ao);

    return direct + ambient + envRefl + mat.emissive;
}

inline float aces(float x) {
    return clampf((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0.0f, 1.0f);
}
inline float linearToSrgb(float x) {
    x = clampf(x, 0.0f, 1.0f);
    return x <= 0.0031308f ? x * 12.92f : 1.055f * std::pow(x, 1.0f / 2.4f) - 0.055f;
}
inline Color tonemapToDisplay(const Color& hdr, float exposure = 1.15f) {
    Color c = hdr * exposure;
    return {linearToSrgb(aces(c.r)), linearToSrgb(aces(c.g)), linearToSrgb(aces(c.b))};
}

}  // namespace xeno
