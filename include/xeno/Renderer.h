#pragma once
// Renderer (C++), v0.1: tiny CPU software renderer.
// There is no window/GPU yet. It ray-casts spheres + a ground plane and
// writes a PPM image, purely to prove the loop + lighting math runs.
// The real renderer will be Vulkan (Android) / OpenGL ES; see
// docs/REALISTIC-LIGHTING-PLAN.md. This output is NOT photorealistic.
#include <cstdio>
#include <string>
#include <vector>
#include "xeno/Lighting.h"

namespace xeno {

struct Framebuffer {
    int width = 0, height = 0;
    std::vector<Color> pixels;  // display-ready (tonemapped) colors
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

    void render(const Scene& scene, Framebuffer& fb) const {
        float aspect = static_cast<float>(fb.width) / fb.height;
        for (int y = 0; y < fb.height; ++y) {
            for (int x = 0; x < fb.width; ++x) {
                float tanHalfFov = 0.62f;
                float u = (2.0f * (x + 0.5f) / fb.width - 1.0f) * aspect * tanHalfFov;
                float v = (1.0f - 2.0f * (y + 0.5f) / fb.height) * tanHalfFov;
                Vec3 dir = Vec3{u, v, -1.0f}.normalized();
                fb.pixels[y * fb.width + x] = tonemapToDisplay(trace(scene, dir));
            }
        }
    }

private:
    Color trace(const Scene& scene, const Vec3& dir) const {
        float bestT = 1e30f;
        const Entity* hit = nullptr;
        Vec3 hitNormal{0, 1, 0};
        bool hitGround = false;

        for (const Entity& e : scene.entities()) {
            Vec3 oc = cameraPos - e.transform.position;
            float b = oc.dot(dir);
            float c = oc.dot(oc) - e.radius * e.radius;
            float disc = b * b - c;
            if (disc < 0) continue;
            float t = -b - std::sqrt(disc);
            if (t > 0.01f && t < bestT) {
                bestT = t; hit = &e; hitGround = false;
                hitNormal = (cameraPos + dir * t - e.transform.position).normalized();
            }
        }
        if (dir.y < -0.001f) {  // ground plane y = 0
            float t = -cameraPos.y / dir.y;
            if (t > 0.01f && t < bestT) { bestT = t; hit = nullptr; hitGround = true; hitNormal = {0, 1, 0}; }
        }

        if (!hit && !hitGround) {  // sky gradient
            float t = clampf(dir.y * 0.5f + 0.5f, 0.0f, 1.0f);
            return {lerpf(skyHorizon.r, skyZenith.r, t),
                    lerpf(skyHorizon.g, skyZenith.g, t),
                    lerpf(skyHorizon.b, skyZenith.b, t)};
        }
        Material mat;
        if (hit) mat = hit->material;
        else { mat.albedo = {0.35f, 0.38f, 0.34f}; mat.roughness = 0.95f; }
        Vec3 viewDir = dir * -1.0f;
        Color col = shade(mat, hitNormal, viewDir, sun, ambientSky);
        float fog = clampf(bestT / 90.0f, 0.0f, 0.65f);  // distance fog
        return col * (1.0f - fog) + skyHorizon * fog;
    }
};

}  // namespace xeno
