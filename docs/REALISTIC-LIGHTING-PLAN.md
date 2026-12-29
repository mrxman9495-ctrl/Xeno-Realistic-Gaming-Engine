# Realistic Lighting Plan

"Realistic" is not one feature; it is a stack. v0.1 has only the math
shape of the first layer, on CPU, with spheres.

## Already in v0.1 (core math)

- Linear HDR color, ACES filmic tonemapping, sRGB output.
- Lambert diffuse + roughness-shaped specular + Fresnel (PBR terms).
- Directional sun light, sky-gradient ambient, distance fog.

## Needed for genuinely realistic graphics (in order)

1. **GPU PBR renderer** (Vulkan/OpenGL ES): Cook-Torrance BRDF,
   albedo/normal/roughness/metallic/AO textures, mipmaps, anisotropy.
2. **Shadows:** cascaded shadow maps for the sun, PCF/PCSS soft edges.
3. **Image-based lighting:** HDR sky/environment maps for reflections
   and ambient, instead of the flat ambient term.
4. **Global illumination:** baked lightmaps first; real-time GI later.
5. **Post-processing:** bloom, exposure adaptation, depth of field,
   motion blur, TAA/FSR-style upscaling for phone performance.
6. **Atmosphere:** physical sky/sun, volumetric fog and clouds.
7. **Assets:** high-quality models/textures matter as much as code.
   Photorealism needs scanned/photogrammetry-grade art, which no
   engine code alone can create.

## Reality check

Unreal/Unity took large teams many years to reach their look. This
engine reaching GTA-level visuals is a multi-year goal, not a version
or two. Each step above is shippable progress on its own; do not claim
"photorealistic" until screenshots actually show it.
