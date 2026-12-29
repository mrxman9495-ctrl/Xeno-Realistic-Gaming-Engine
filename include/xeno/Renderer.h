#pragma once
// Renderer (C++), v0.3: CPU ray-traced PBR renderer.
// New: box shapes (buildings/walls), procedural textures with bump
// normals (brick/asphalt/concrete/plaster/grass/road), Cook-Torrance
// GGX shading, SOFT shadows (sun-disc sampling), contact ambient
// occlusion, roughness-blurred reflections, procedural cloud sky,
// exponential fog, 2x2 supersampling. Output PPM.
// Still CPU + prototype: no GPU window/Android frame loop here (that
// is GpuRenderer + the Android OpenGL ES app), no photo textures or
// scanned models, so NOT GTA photorealism yet.
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "xeno/Lighting.h"
#include "xeno/ProceduralTextures.h"

namespace xeno {

struct Framebuffer {
    int width = 0, height = 0;
    std::vector<Color> pixels;
    void resize(int w, int h) { width = w; height = h; pixels.assign(w * h, {}); }
    bool writePPM(const std::string& path) const {
        FILE* f = std::fopen(path.c_str(), "wb");
        if (!f) return false;
        std::fprintf(f, "P6\n%d %d\n255\n", width, height);
        for (const Color& c : pixels) {
            unsigned char rgb[3] = {
                static_cast<unsigned char>(clampf(c.r, 0, 1) * 255),
                static_cast<unsigned char>(clampf(c.g, 0, 1) * 255),
                static_cast<unsigned char>(clampf(c.b, 0, 1) * 255)};
            std::fwrite(rgb, 1, 3, f);
        }
        std::fclose(f);
        return true;
    }
};

class Renderer {
public:
    DirectionalLight sun;
    Color skyHorizon{0.62f, 0.72f, 0.86f};
    Color skyZenith{0.16f, 0.36f, 0.72f};
    Color ambientSky{0.22f, 0.28f, 0.38f};
    Vec3 cameraPos{0, 1.7f, 8.5f};
    float fovDegrees = 55.0f;
    int samplesPerAxis = 2;
    int shadowSamples = 9;      // sun-disc taps -> soft shadow edge
    float fogDensity = 0.007f;

    void render(const Scene& scene, Framebuffer& fb) const {
        float aspect = static_cast<float>(fb.width) / fb.height;
        float tanHalfFov = std::tan(radians(fovDegrees) * 0.5f);
        int spp = samplesPerAxis > 0 ? samplesPerAxis : 1;
        for (int y = 0; y < fb.height; ++y)
            for (int x = 0; x < fb.width; ++x) {
                Color sum{0, 0, 0};
                for (int sy = 0; sy < spp; ++sy)
                    for (int sx = 0; sx < spp; ++sx) {
                        float px = x + (sx + 0.5f) / spp;
                        float py = y + (sy + 0.5f) / spp;
                        float u = (2.0f * px / fb.width - 1.0f) * aspect * tanHalfFov;
                        float v = (1.0f - 2.0f * py / fb.height) * tanHalfFov;
                        sum = sum + trace(scene, cameraPos,
                                          Vec3{u, v, -1.0f}.normalized(), 0);
                    }
                fb.pixels[y * fb.width + x] =
                    tonemapToDisplay(sum * (1.0f / (spp * spp)));
            }
    }

private:
    struct Hit {
        float t = 1e30f;
        const Entity* entity = nullptr;
        bool ground = false;
        Vec3 point, normal{0, 1, 0};
    };

    static bool hitBox(const Entity& e, const Vec3& o, const Vec3& d,
                       float& tOut, Vec3& nOut) {
        Vec3 lo = e.transform.position - e.halfExtents;
        Vec3 hi = e.transform.position + e.halfExtents;
        float tmin = 0.001f, tmax = 1e30f;
        int axis = -1; float sign = 0;
        const float ov[3] = {o.x, o.y, o.z}, dv[3] = {d.x, d.y, d.z};
        const float lov[3] = {lo.x, lo.y, lo.z}, hiv[3] = {hi.x, hi.y, hi.z};
        for (int i = 0; i < 3; ++i) {
            if (std::fabs(dv[i]) < 1e-8f) {
                if (ov[i] < lov[i] || ov[i] > hiv[i]) return false;
                continue;
            }
            float inv = 1.0f / dv[i];
            float t0 = (lov[i] - ov[i]) * inv, t1 = (hiv[i] - ov[i]) * inv;
            float s = -1.0f;
            if (inv < 0) { std::swap(t0, t1); s = 1.0f; }
            if (t0 > tmin) { tmin = t0; axis = i; sign = s; }
            tmax = std::min(tmax, t1);
            if (tmax < tmin) return false;
        }
        if (axis < 0) return false;
        tOut = tmin;
        nOut = axis == 0 ? Vec3{sign, 0, 0} : axis == 1 ? Vec3{0, sign, 0}
                                                         : Vec3{0, 0, sign};
        return true;
    }

    Hit intersect(const Scene& scene, const Vec3& origin, const Vec3& dir) const {
        Hit hit;
        for (const Entity& e : scene.entities()) {
            float t; Vec3 n;
            if (e.shape == Shape::Box) {
                if (!hitBox(e, origin, dir, t, n)) continue;
            } else {
                Vec3 oc = origin - e.transform.position;
                float b = oc.dot(dir);
                float c = oc.dot(oc) - e.radius * e.radius;
                float disc = b * b - c;
                if (disc < 0) continue;
                t = -b - std::sqrt(disc);
                if (t <= 0.001f) continue;
                n = (origin + dir * t - e.transform.position).normalized();
            }
            if (t < hit.t) {
                hit.t = t; hit.entity = &e; hit.ground = false;
                hit.point = origin + dir * t; hit.normal = n;
            }
        }
        if (dir.y < -0.0001f) {
            float t = -origin.y / dir.y;
            if (t > 0.001f && t < hit.t) {
                hit.t = t; hit.entity = nullptr; hit.ground = true;
                hit.point = origin + dir * t; hit.normal = {0, 1, 0};
            }
        }
        return hit;
    }

    // Soft shadow: sample points across the sun disc; the penumbra
    // widens naturally where a blocker only covers part of the disc.
    float shadowFactor(const Scene& scene, const Vec3& point,
                       const Vec3& normal) const {
        Vec3 toSun = (sun.direction * -1.0f).normalized();
        Vec3 tangent = std::fabs(toSun.y) < 0.9f
            ? Vec3{0, 1, 0}.cross(toSun).normalized()
            : Vec3{1, 0, 0}.cross(toSun).normalized();
        Vec3 bitangent = toSun.cross(tangent);
        Vec3 origin = point + normal * 0.02f;
        int lit = 0, taps = shadowSamples;
        for (int i = 0; i < taps; ++i) {
            float a = i * 2.399963f;                    // golden angle
            float r = sun.angularRadius * std::sqrt((i + 0.5f) / taps);
            Vec3 dir = (toSun + tangent * (std::cos(a) * r) +
                        bitangent * (std::sin(a) * r)).normalized();
            Hit blocker = intersect(scene, origin, dir);
            if (!blocker.entity || blocker.t > 120.0f) ++lit;
        }
        return static_cast<float>(lit) / taps;
    }

    // Contact AO: nearby geometry above the point darkens ambient.
    float ambientOcclusion(const Scene& scene, const Hit& hit) const {
        float occ = 0.0f;
        for (const Entity& e : scene.entities()) {
            if (&e == hit.entity) continue;
            Vec3 toE = e.transform.position - hit.point;
            float dist = toE.length();
            float size = e.shape == Shape::Box
                ? std::max(e.halfExtents.x, e.halfExtents.z) : e.radius;
            if (dist < size * 3.0f + 1.0f) {
                float facing = clampf(hit.normal.dot(toE.normalized()), 0, 1);
                occ += facing * size / (dist + size) * 0.55f;
            }
        }
        if (hit.point.y < 0.6f && !hit.ground) occ += (0.6f - hit.point.y) * 0.25f;
        return clampf(1.0f - occ, 0.25f, 1.0f);
    }

    Color skyColor(const Vec3& dir) const {
        float t = clampf(dir.y * 0.5f + 0.5f, 0.0f, 1.0f);
        Color sky{lerpf(skyHorizon.r, skyZenith.r, std::pow(t, 0.7f)),
                  lerpf(skyHorizon.g, skyZenith.g, std::pow(t, 0.7f)),
                  lerpf(skyHorizon.b, skyZenith.b, std::pow(t, 0.7f))};
        Vec3 toSun = (sun.direction * -1.0f).normalized();
        float sunAmount = clampf(dir.dot(toSun), 0.0f, 1.0f);
        float disc = std::pow(sunAmount, 1200.0f) * 6.0f;
        float glow = std::pow(sunAmount, 24.0f) * 0.35f +
                     std::pow(sunAmount, 4.0f) * 0.10f;
        sky = sky + sun.color * (disc + glow);
        if (dir.y > 0.02f) {  // procedural cloud layer
            float cu = dir.x / (dir.y + 0.25f), cv = dir.z / (dir.y + 0.25f);
            float cloud = fbm(cu * 1.6f + 7.0f, cv * 1.6f, 4);
            float cover = clampf((cloud - 0.52f) * 3.2f, 0.0f, 1.0f) *
                          clampf(dir.y * 3.0f, 0.0f, 1.0f);
            Color cloudCol = Color{1.05f, 1.03f, 1.0f} * (0.55f + 0.5f * cloud) +
                             sun.color * std::pow(sunAmount, 6.0f) * 0.25f;
            sky = sky * (1.0f - cover * 0.85f) + cloudCol * (cover * 0.85f);
        }
        return sky;
    }

    // World-space UV from the dominant normal axis (triplanar-lite).
    static void surfaceUV(const Hit& hit, float& u, float& v,
                          Vec3& tangent, Vec3& bitangent) {
        Vec3 n = hit.normal;
        if (std::fabs(n.y) > 0.7f) {
            u = hit.point.x; v = hit.point.z;
            tangent = {1, 0, 0}; bitangent = {0, 0, 1};
        } else if (std::fabs(n.x) > std::fabs(n.z)) {
            u = hit.point.z; v = hit.point.y;
            tangent = {0, 0, 1}; bitangent = {0, 1, 0};
        } else {
            u = hit.point.x; v = hit.point.y;
            tangent = {1, 0, 0}; bitangent = {0, 1, 0};
        }
    }

    Color trace(const Scene& scene, const Vec3& origin, const Vec3& dir,
                int depth) const {
        Hit hit = intersect(scene, origin, dir);
        if (!hit.entity && !hit.ground) return skyColor(dir);

        Material mat;
        if (hit.entity) {
            mat = hit.entity->material;
        } else {
            // Street layout: road strip |x|<3.2, concrete footpath,
            // grass beyond - like a Cumilla street cross-section.
            float ax = std::fabs(hit.point.x);
            mat.texture = ax < 3.2f ? TEX_ROAD : ax < 4.6f ? TEX_CONCRETE
                                                            : TEX_GRASS;
            mat.albedo = {1, 1, 1};
            mat.roughness = 0.94f;
        }
        float u, v; Vec3 tangent, bitangent;
        surfaceUV(hit, u, v, tangent, bitangent);
        if (mat.texture != TEX_NONE) {
            TexSample tex = sampleProcedural(mat.texture, u, v);
            mat.albedo = mat.albedo * tex.albedo;
            mat.roughness = clampf(mat.roughness * tex.roughnessMul, 0.04f, 1.0f);
            hit.normal = bumpNormal(mat.texture, u, v, hit.normal,
                                    tangent, bitangent);
        }

        Vec3 viewDir = dir * -1.0f;
        float shadow = shadowFactor(scene, hit.point, hit.normal);
        float ao = ambientOcclusion(scene, hit);
        Color col = shade(mat, hit.normal, viewDir, sun, ambientSky, shadow, ao);

        float reflectivity = clampf(1.0f - mat.roughness, 0.0f, 1.0f);
        reflectivity *= lerpf(0.10f, 1.0f, mat.metallic);
        if (depth < 2 && reflectivity > 0.04f) {
            Vec3 refl = (dir - hit.normal * (2.0f * dir.dot(hit.normal)));
            // Rough surfaces blur the reflection with jittered taps.
            Color reflected{0, 0, 0};
            int taps = mat.roughness > 0.25f ? 4 : 1;
            for (int i = 0; i < taps; ++i) {
                float j = mat.roughness * 0.35f;
                Vec3 d = (refl + tangent * (hash2(i, 3) - 0.5f) * j +
                          bitangent * (hash2(i, 7) - 0.5f) * j).normalized();
                reflected = reflected + trace(scene, hit.point + hit.normal * 0.02f,
                                              d, depth + 1);
            }
            reflected = reflected * (1.0f / taps);
            Color tint = mat.metallic > 0.5f ? mat.albedo : Color{1, 1, 1};
            float w = reflectivity * 0.8f;
            col = col * (1.0f - w) + reflected * tint * w;
        }
        if (depth == 0) {  // exponential distance fog into the horizon
            float fog = 1.0f - std::exp(-fogDensity * hit.t);
            col = col * (1.0f - fog) + skyHorizon * fog;
        }
        return col;
    }
};

}  // namespace xeno
