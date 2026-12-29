#pragma once
// Realistic-lighting foundation (C++), v0.2.
// What is real here: physically-based-ish terms - Lambert diffuse,
// Blinn-Phong specular shaped by roughness, Fresnel, ACES filmic
// tonemapping and sRGB output. That is the correct *shape* of a
// realistic pipeline.
// What is NOT here yet (see docs/REALISTIC-LIGHTING-PLAN.md): GPU
// shaders, shadow maps, global illumination, reflections, HDR sky,
// normal/roughness textures. Without those it will not look GTA-level.
#include <cmath>
#include "xeno/Math.h"
#include "xeno/Entity.h"

namespace xeno {

struct DirectionalLight {          // the sun
    Vec3 direction{-0.45f, -0.8f, -0.35f};  // direction light travels
    Color color{1.0f, 0.95f, 0.88f};
    float intensity = 3.0f;
};

inline Color shade(const Material& mat, const Vec3& normal, const Vec3& viewDir,
                   const DirectionalLight& sun, const Color& ambientSky,
                   float shadowFactor = 1.0f) {  // 1 = lit, 0 = in shadow (v0.2)
    Vec3 n = normal.normalized();
    Vec3 l = (sun.direction * -1.0f).normalized();  // toward the sun
    Vec3 v = viewDir.normalized();
    float ndl = clampf(n.dot(l), 0.0f, 1.0f);

    // Diffuse (Lambert), metals tint/kill diffuse in PBR.
    Color diffuse = mat.albedo * (ndl * (1.0f - mat.metallic));

    // Specular (Blinn-Phong); shininess derived from roughness.
    Vec3 h = (l + v).normalized();
    float shininess = lerpf(256.0f, 4.0f, mat.roughness);
    float spec = std::pow(clampf(n.dot(h), 0.0f, 1.0f), shininess) * ndl;
    float f0 = lerpf(0.04f, 1.0f, mat.metallic);  // Fresnel base reflectance
    float fresnel = f0 + (1.0f - f0) * std::pow(1.0f - clampf(n.dot(v), 0.0f, 1.0f), 5.0f);
    Color specular = mat.albedo * (spec * fresnel) + Color{spec, spec, spec} * (fresnel * (1.0f - mat.metallic));

    Color direct = (diffuse + specular) * sun.color * (sun.intensity * shadowFactor);
    Color ambient = mat.albedo * ambientSky;  // cheap sky ambient until real GI exists
    return direct + ambient + mat.emissive;
}

// ACES filmic tonemap: HDR linear -> display range, film-like highlight rolloff.
inline float aces(float x) {
    return clampf((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0.0f, 1.0f);
}
inline float linearToSrgb(float x) {
    x = clampf(x, 0.0f, 1.0f);
    return x <= 0.0031308f ? x * 12.92f : 1.055f * std::pow(x, 1.0f / 2.4f) - 0.055f;
}
inline Color tonemapToDisplay(const Color& hdr, float exposure = 1.0f) {
    Color c = hdr * exposure;
    return {linearToSrgb(aces(c.r)), linearToSrgb(aces(c.g)), linearToSrgb(aces(c.b))};
}

}  // namespace xeno
