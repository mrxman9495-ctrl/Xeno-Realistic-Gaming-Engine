# XENO Realistic Gaming Engine

**XENO Technology** | experimental custom engine project

Long-term goal: original 3D games such as CUMILLA CITY. This repository contains the original C++ engine prototype and a new Android GPU-rendering milestone. It is not yet a photorealistic AAA engine.

## Current milestones

- **v0.2 desktop prototype:** JSON `.xscene` scene loading, CPU software PBR demo renderer, basic gravity, shadows/reflections/AA and Java console editor. See `docs/ARCHITECTURE.md`.
- **v0.3 Android renderer foundation:** Android landscape app using OpenGL ES 2.0, GLSL shader, perspective camera, touch orbit controls and HUD. Scene includes procedural terrain/city, placeholder car and two female character proxies. Added OBJ mesh import and starter car/girl OBJ assets, plus a GLES2 diffuse/normal-map material shader foundation. These are low-poly unrigged placeholders—not photorealistic production assets. See `android-app/src/main/assets/models/README.md` and `docs/REALISTIC-ASSET-RENDERING-ROADMAP.md`.
- **Android CI:** GitHub Actions builds a debug APK and uploads it as `XENO-Engine-Android-Debug` artifact. Open Actions → Android Engine APK → Run workflow, then download the artifact from the completed run.
- **Realistic engine foundation:** O3DE fork https://github.com/mrxman9495-ctrl/o3de . O3DE is a separate upstream engine, not original XENO code; preserve upstream Apache-2.0 notices. Its full editor requires a PC and does not run on a phone.

## Build desktop prototype

```sh
cmake -B build
cmake --build build
./build/xeno_engine_demo scenes/demo.xscene
```

## Honest roadmap

The Android renderer is a playable procedural 3D showcase, not photorealistic graphics yet. Current models are simple primitive placeholders; true imported meshes, PBR texture maps, shadow mapping, physics, rigged animation and vehicle dynamics remain future systems. Next: integrate full glTF 2.0 loading, complete metallic-roughness PBR, real shadow-map rendering, rigged character animation, vehicle physics, skybox/tonemapping, terrain streaming, audio, native C++/NDK integration and editor tools. A GTA-scale engine is a multi-year team effort; build and test each subsystem before claiming it works.
