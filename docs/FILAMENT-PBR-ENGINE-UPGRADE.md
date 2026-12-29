# XENO Realistic Engine — Filament Upgrade Foundation

## Current status
This commit adds Google's open-source Filament Android runtime, glTF loader, and utilities to the Android app dependencies. The existing GLES2 procedural showcase is still the active screen; this commit does **not** yet switch the app to Filament or guarantee a successful APK build.

## Target rendering and asset stack
- **Filament**: real-time physically based rendering (PBR), metallic/roughness materials, normal maps, image-based lighting, physically based camera, anti-aliasing and dynamic resolution.
- **glTF 2.0 / GLB via gltfio**: standard model/material/texture import; future rigged character and animation assets should be delivered as GLB.
- **Blender (free/open source authoring tool)**: create and refine mesh, UVs, texture baking, armatures/weights, animation clips, and export GLB. Blender is a desktop authoring tool, not an Android runtime dependency.
- **Asset maps**: base color/albedo, tangent-space normal, metallic-roughness, ambient occlusion and optional emissive maps.
- **Scene lighting**: HDR environment/IBL, directional sun, local point/spot lights, exposure and tone mapping; runtime shadows need quality/performance tuning.
- **Animation**: GLB skinning/joints, walk/idle/run clips, animation blending, and character controller integration.
- **World assets**: modular city buildings, roads/sidewalks, foliage, sports car and two female characters; use LODs, texture atlases, instancing and culling for mobile performance.

## Next implementation milestones
1. Add a Filament-backed Android view/renderer and lifecycle-safe engine, swapchain, renderer, scene, camera and view setup.
2. Add GLB model loading and asset management; replace placeholder OBJ-only render path for production assets.
3. Add environment lighting, PBR material setup, shadow configuration and camera controls.
4. Import a properly UV-mapped car and two rigged character GLBs with textures and animation clips.
5. Build a sample city scene; add LOD, instancing and memory/performance controls for Galaxy A07 class devices.
6. Run GitHub Actions APK build and fix compile/runtime issues before calling the milestone complete.

## Mobile target
Aim for scalable settings (low/medium/high), not a promise of desktop/GTA-level visuals. High-resolution textures, real-time shadows and complex characters can exceed mobile GPU/thermal/memory limits; profile on device and reduce quality where needed.

## Renderer integration update
The Android launcher now creates a Filament surface and uses Filament Engine/Renderer/Scene/View/Camera, a skybox, directional sun light with shadow casting enabled, and gltfio AssetLoader/ResourceLoader for packed GLB files. The render loop is driven by Choreographer and pauses/resumes with the Activity.

Expected optional model path: `android-app/src/main/assets/models/city_demo.glb`.
That demo GLB is not included yet, so at this stage the renderer displays the skybox/light setup but no city mesh. The old GLES2 procedural renderer is no longer the launcher screen. Existing OBJ placeholders are not automatically converted or loaded by Filament.

**Build status:** GitHub source commits have been made, but no Gradle APK build or on-device validation has yet been run. Treat this as integration-in-progress, not a verified working release.
