#pragma once
// Renderer (C++), v0.2: CPU software PBR renderer, improved from v0.1.
// New in v0.2: hard shadows (ray toward the sun), one-bounce mirror
// reflections for smooth/metallic surfaces, procedural checker ground,
// emissive materials, camera FOV from the scene file, 2x2 supersampling
// anti-aliasing. Still no window/GPU - that step is the GpuRenderer
// backend (include/xeno/GpuRenderer.h, shaders/). Output is a PPM image
// and is NOT photorealistic; it proves scene + lighting math end to end.
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "xeno/Lighting.h"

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
    Color skyHorizon{0.55f, 0.65f, 0.80f};
    Color skyZenith{0.15f, 0.32f, 0.65f};
    Color ambientSky{0.10f, 0.13f, 0.18f};
    Vec3 cameraPos{0, 1.6f, 6.5f};
    float fovDegrees = 55.0f;
    int samplesPerAxis = 2;

    void render(const Scene& scene, Framebuffer& fb) const {
        float aspect = static_cast<float>(fb.width) / fb.height;
        float tanHalfFov = std::tan(radians(fovDegrees) * 0.5f);
        int spp = samplesPerAxis > 0 ? samplesPerAxis : 1;
        for (int y = 0; y < fb.height; ++y) {
            for (int x = 0; x < fb.width; ++x) {
                Color sum{0, 0, 0};
                for (int sy = 0; sy < spp; ++sy)
                    for (int sx = 0; sx < spp; ++sx) {
                        float px = x + (sx + 0.5f) / spp;
                        float py = y + (sy + 0.5f) / spp;
                        float u = (2.0f * px / fb.width - 1.0f) * aspect * tanHalfFov;
                        float v = (1.0f - 2.0f * py / fb.height) * tanHalfFov;
                        Vec3 dir = Vec3{u, v, -1.0f}.normalized();
                        sum = sum + trace(scene, cameraPos, dir, 0);
                    }
                fb.pixels[y * fb.width + x] = tonemapToDisplay(sum * (1.0f / (spp * spp)));
            }
        }
    }

private:
    struct Hit {
        float t = 1e30f;
        const Entity* entity = nullptr;
        bool ground = false;
        Vec3 point, normal{0, 1, 0};
    };

    Hit intersect(const Scene& scene, const Vec3& origin, const Vec3& dir) const {
        Hit hit;
        for (const Entity& e : scene.entities()) {
            Vec3 oc = origin - e.transform.position;
            float b = oc.dot(dir);
            float c = oc.dot(oc) - e.radius * e.radius;
            float disc = b * b - c;
            if (disc < 0) continue;
            float t = -b - std::sqrt(disc);
            if (t > 0.001f && t < hit.t) {
                hit.t = t; hit.entity = &e; hit.ground = false;
                hit.point = origin + dir * t;
                hit.normal = (hit.point - e.transform.position).normalized();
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

    float shadowFactor(const Scene& scene, const Vec3& point, const Vec3& normal) const {
        Vec3 toSun = (sun.direction * -1.0f).normalized();
        Vec3 origin = point + normal * 0.01f;
        Hit blocker = intersect(scene, origin, toSun);
        return (blocker.entity && blocker.t < 100.0f) ? 0.0f : 1.0f;
    }

    Color skyColor(const Vec3& dir) const {
        float t = clampf(dir.y * 0.5f + 0.5f, 0.0f, 1.0f);
        Color sky{lerpf(skyHorizon.r, skyZenith.r, t),
                  lerpf(skyHorizon.g, skyZenith.g, t),
                  lerpf(skyHorizon.b, skyZenith.b, t)};
        float sunAmount = clampf(dir.dot((sun.direction * -1.0f).normalized()), 0.0f, 1.0f);
        float glow = std::pow(sunAmount, 350.0f) * 3.0f + std::pow(sunAmount, 8.0f) * 0.25f;
        return sky + sun.color * glow;
    }

    Color trace(const Scene& scene, const Vec3& origin, const Vec3& dir, int depth) const {
        Hit hit = intersect(scene, origin, dir);
        if (!hit.entity && !hit.ground) return skyColor(dir);

        Material mat;
        if (hit.entity) {
            mat = hit.entity->material;
        } else {
            int cx = static_cast<int>(std::floor(hit.point.x));
            int cz = static_cast<int>(std::floor(hit.point.z));
            bool light = ((cx + cz) & 1) == 0;
            mat.albedo = light ? Color{0.30f, 0.32f, 0.28f} : Color{0.17f, 0.19f, 0.16f};
            mat.roughness = 0.92f;
        }
        Vec3 viewDir = dir * -1.0f;
        float shadow = shadowFactor(scene, hit.point, hit.normal);
        Color col = shade(mat, hit.normal, viewDir, sun, ambientSky, shadow);

        float reflectivity = clampf(1.0f - mat.roughness, 0.0f, 1.0f);
        reflectivity *= lerpf(0.08f, 1.0f, mat.metallic);
        if (depth < 2 && reflectivity > 0.03f) {
            Vec3 reflDir = (dir - hit.normal * (2.0f * dir.dot(hit.normal))).normalized();
            Color reflected = trace(scene, hit.point + hit.normal * 0.01f, reflDir, depth + 1);
            Color tint = mat.metallic > 0.5f ? mat.albedo : Color{1, 1, 1};
            col = col * (1.0f - reflectivity * 0.75f) + reflected * tint * (reflectivity * 0.75f);
        }
        if (depth == 0) {
            float fog = clampf(hit.t / 90.0f, 0.0f, 0.65f);
            col = col * (1.0f - fog) + skyHorizon * fog;
        }
        return col;
    }
};

}  // namespace xeno
