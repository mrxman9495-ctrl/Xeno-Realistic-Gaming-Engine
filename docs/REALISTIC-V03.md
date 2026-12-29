# XENO Engine v0.3 — Realistic 3D update

User direction: engine more powerful, realistic 3D, not photo-type.

## Added
- **Cook-Torrance GGX PBR** (`include/xeno/Lighting.h`): GGX distribution,
  Smith geometry, Schlick Fresnel, energy-conserving diffuse, hemisphere
  sky/ground ambient, environment reflection lobe, ACES + sRGB.
- **Procedural textures** (`include/xeno/ProceduralTextures.h`): brick,
  facade with window grid + glass, asphalt, road with lane markings,
  concrete, plaster, grass — value-noise FBM, bump-perturbed normals,
  zero image assets.
- **Renderer** (`include/xeno/Renderer.h`): box shapes (buildings),
  ray-traced **soft shadows** (sun-disc sampling), contact ambient
  occlusion, roughness-blurred reflections, procedural cloud sky,
  exponential fog, street cross-section ground (road/footpath/grass).
- **Scene format**: `shape:"box"`, `halfExtents`, `texture:"brick|facade|..."`
  in `.xscene`; demo scene is now a Cumilla-style street.
- **WebGL demo** mirrors the same PBR/soft-shadow/texture scene and is
  rotatable on a phone.

## Honest state
Realistic 3D prototype — not GTA photorealism. Still missing: photo/
scanned textures, detailed character/car meshes, GPU frame loop on
Android at this quality, true GI/shadow maps, animation. Those are the
next steps, in that order.
