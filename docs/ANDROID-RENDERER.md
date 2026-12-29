# XENO Android Renderer — v0.3 foundation

This module is the first live Android rendering target for XENO: a landscape Android app using OpenGL ES 2.0, a GLSL vertex/fragment shader, depth-tested 3D geometry, perspective projection, and touch-controlled orbit rotation. It is intentionally a minimal playable renderer milestone, not a photorealistic engine yet.

## Build on GitHub

Use Actions → Android Engine APK → Run workflow, or push to `main`. Download the `XENO-Engine-Android-Debug` artifact from the completed run. Install the APK on Android (debug build).

## Current scope

- Android Activity + GLSurfaceView
- GLES 2.0 shader/program setup
- 3D colored cube, depth buffer, perspective camera
- Drag touch input for yaw/pitch
- Landscape full-screen HUD
- CI APK artifact

## Next engine systems

1. Replace demo cube mesh with indexed mesh/asset loader (OBJ/glTF).
2. Camera, transform, scene/entity components shared with `.xscene`.
3. Textures + normal maps + PBR material pipeline.
4. Directional light, shadow mapping, skybox and HDR/tonemapping.
5. Terrain/world streaming, physics, character controller, vehicles, audio and animation.
6. Native C++ core via NDK/JNI and editor/asset tools.

Do not describe this milestone as photorealistic or a GTA-scale engine. It is the first real Android GPU renderer and playable graphics test.
