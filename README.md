# XENO Realistic Gaming Engine

**XENO Technology** | experimental custom engine project

Long-term goal: original 3D games such as CUMILLA CITY. This repository contains the original C++ engine prototype and a new Android GPU-rendering milestone. It is not yet a photorealistic AAA engine.

## Current milestones

- **v0.2 desktop prototype:** JSON `.xscene` scene loading, CPU software PBR demo renderer, basic gravity, shadows/reflections/AA and Java console editor. See `docs/ARCHITECTURE.md`.
- **v0.3 Android renderer foundation:** Android landscape app using OpenGL ES 2.0, GLSL shader, perspective camera, depth-tested 3D cube, touch orbit controls and HUD. See `docs/ANDROID-RENDERER.md`.
- **Android CI:** GitHub Actions builds a debug APK and uploads it as `XENO-Engine-Android-Debug` artifact. Open Actions → Android Engine APK → Run workflow, then download the artifact from the completed run.
- **Realistic engine foundation:** O3DE fork https://github.com/mrxman9495-ctrl/o3de . O3DE is a separate upstream engine, not original XENO code; preserve upstream Apache-2.0 notices. Its full editor requires a PC and does not run on a phone.

## Build desktop prototype

```sh
cmake -B build
cmake --build build
./build/xeno_engine_demo scenes/demo.xscene
```

## Honest roadmap

The Android renderer is a first playable GPU demo, not full realistic graphics. Next: mesh/OBJ/glTF loading, `.xscene` runtime integration, textures and PBR materials, lighting/shadow maps, skybox/tonemapping, terrain/world streaming, physics, character/vehicle controllers, animation/audio, native C++/NDK integration and editor tools. A GTA-scale engine is a multi-year team effort; build and test each subsystem before claiming it works.
