#pragma once
// Procedural textures (C++), v0.3. No image files: brick, asphalt,
// concrete, grass, plaster and road markings are generated from
// value-noise FBM in code, so the engine ships zero texture assets
// and every surface still gets detail, roughness variation and a
// bump-perturbed normal. This is the same trick the GPU shader will
// use until real photo textures / glTF materials land.
// Honest limit: procedural detail reads as "textured 3D", not as a
// photograph. Photorealism needs scanned/photo textures + models.
#include <cmath>
#include "xeno/Math.h"
#include "xeno/Entity.h"

namespace xeno {

inline float hash2(float x, float y) {
    float s = std::sin(x * 127.1f + y * 311.7f) * 43758.5453f;
    return s - std::floor(s);
}
inline float valueNoise(float x, float y) {
    float xi = std::floor(x), yi = std::floor(y);
    float xf = x - xi, yf = y - yi;
    float u = xf * xf * (3 - 2 * xf), v = yf * yf * (3 - 2 * yf);
    return lerpf(lerpf(hash2(xi, yi), hash2(xi + 1, yi), u),
                 lerpf(hash2(xi, yi + 1), hash2(xi + 1, yi + 1), u), v);
}
inline float fbm(float x, float y, int octaves = 4) {
    float sum = 0, amp = 0.5f, freq = 1.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += amp * valueNoise(x * freq, y * freq);
        freq *= 2.03f; amp *= 0.5f;
    }
    return sum;  // ~0..1
}

struct TexSample {
    Color albedo{1, 1, 1};   // multiplier over material albedo
    float roughnessMul = 1.0f;
    float bump = 0.0f;       // height for normal perturbation
};

// uv in metres (world-space triplanar-ish: caller picks the two axes
// facing the normal), so texel density is consistent on every wall.
inline TexSample sampleProcedural(int texture, float u, float v) {
    TexSample out;
    switch (texture) {
    case TEX_BRICK: {
        float rowH = 0.22f, brickW = 0.55f;
        float row = std::floor(v / rowH);
        float uu = u + (static_cast<int>(row) & 1 ? brickW * 0.5f : 0.0f);
        float fx = std::fmod(uu, brickW) / brickW;
        float fy = std::fmod(v, rowH) / rowH;
        if (fx < 0) fx += 1;
        if (fy < 0) fy += 1;
        float mortar = (fx < 0.06f || fx > 0.97f || fy < 0.14f) ? 1.0f : 0.0f;
        float grain = fbm(u * 14, v * 14);
        float tone = 0.75f + 0.45f * hash2(std::floor(uu / brickW), row);
        Color brick{0.42f * tone, 0.16f * tone, 0.11f * tone};
        Color mort{0.45f, 0.43f, 0.40f};
        out.albedo = mortar ? mort : brick * (0.8f + 0.4f * grain);
        out.bump = mortar ? 0.0f : 0.6f + 0.4f * grain;
        out.roughnessMul = 1.0f;
        break;
    }
    case TEX_ASPHALT: {
        float g = fbm(u * 22, v * 22, 3);
        float speckle = hash2(std::floor(u * 90), std::floor(v * 90));
        float base = 0.055f + 0.05f * g + (speckle > 0.92f ? 0.10f : 0.0f);
        out.albedo = {base, base, base * 1.08f};
        out.bump = g; out.roughnessMul = 0.95f;
        break;
    }
    case TEX_ROAD: {  // asphalt + centre dashes + edge lines (u across)
        TexSample a = sampleProcedural(TEX_ASPHALT, u, v);
        out = a;
        float dash = (std::fmod(v, 3.0f) < 1.6f && std::fabs(u) < 0.09f) ? 1.0f : 0.0f;
        float edge = (std::fabs(std::fabs(u) - 2.9f) < 0.07f) ? 1.0f : 0.0f;
        float paint = std::max(dash, edge) * (0.55f + 0.45f * fbm(u * 30, v * 30, 2));
        out.albedo = out.albedo * (1 - paint) + Color{0.75f, 0.72f, 0.62f} * paint;
        break;
    }
    case TEX_CONCRETE: {
        float g = fbm(u * 6, v * 6);
        float stain = fbm(u * 1.4f + 9, v * 0.8f);
        float base = (0.34f + 0.18f * g) * (0.75f + 0.35f * stain);
        out.albedo = {base, base * 0.99f, base * 0.95f};
        out.bump = g; out.roughnessMul = 0.9f;
        break;
    }
    case TEX_PLASTER: {  // painted Bangladeshi apartment wall + grime
        float g = fbm(u * 8, v * 8, 3);
        float grime = fbm(u * 0.9f + 4, v * 2.2f);
        float base = (0.82f + 0.18f * g) * (0.72f + 0.38f * grime);
        out.albedo = {base, base, base};
        out.bump = g * 0.5f; out.roughnessMul = 0.85f;
        break;
    }
    case TEX_GRASS: {
        float g = fbm(u * 18, v * 18, 3);
        float blade = hash2(std::floor(u * 140), std::floor(v * 140));
        out.albedo = {0.05f + 0.05f * g, 0.16f + 0.16f * g + 0.05f * blade,
                      0.04f + 0.04f * g};
        out.bump = g; out.roughnessMul = 1.0f;
        break;
    }
    case TEX_FACADE: {  // plaster wall + window grid with glass
        TexSample wall = sampleProcedural(TEX_PLASTER, u, v);
        out = wall;
        float colW = 1.35f, rowH = 1.65f;
        float fx = std::fmod(u, colW) / colW; if (fx < 0) fx += 1;
        float fy = std::fmod(v, rowH) / rowH; if (fy < 0) fy += 1;
        bool inWin = fx > 0.28f && fx < 0.78f && fy > 0.30f && fy < 0.82f && v > 0.9f;
        bool frame = fx > 0.24f && fx < 0.82f && fy > 0.26f && fy < 0.86f && v > 0.9f;
        if (frame) { out.albedo = {0.55f,0.55f,0.53f}; out.bump = 0.2f; }
        if (inWin) {
            float lit = hash2(std::floor(u/colW), std::floor(v/rowH));
            float streak = fbm(u*20, v*3, 2);
            out.albedo = lit > 0.82f ? Color{0.55f,0.38f,0.16f}
                                     : Color{0.10f+0.10f*streak, 0.16f+0.12f*streak, 0.22f+0.14f*streak};
            out.roughnessMul = 0.12f;  // glass: smooth, reflective
            out.bump = 0.05f;
            if (fx > 0.50f && fx < 0.54f) out.albedo = {0.5f,0.5f,0.48f}; // mullion
        }
        break;
    }
    default:
        break;
    }
    return out;
}

// Perturb a normal by the texture height gradient (cheap normal map).
inline Vec3 bumpNormal(int texture, float u, float v, const Vec3& n,
                       const Vec3& tangent, const Vec3& bitangent,
                       float strength = 0.35f) {
    if (texture == TEX_NONE) return n;
    const float e = 0.03f;
    float h  = sampleProcedural(texture, u, v).bump;
    float hx = sampleProcedural(texture, u + e, v).bump;
    float hy = sampleProcedural(texture, u, v + e).bump;
    Vec3 p = n - tangent * ((hx - h) / e * strength * 0.03f)
               - bitangent * ((hy - h) / e * strength * 0.03f);
    return p.normalized();
}

}  // namespace xeno
