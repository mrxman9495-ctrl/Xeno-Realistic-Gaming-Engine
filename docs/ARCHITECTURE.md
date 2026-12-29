# Architecture - XENO Realistic Gaming Engine

Two languages, by design:

- **C++ = engine core.** Everything that must be fast and run on the
  phone: rendering, physics, input, scene, math. This is what ships
  inside a game.
- **Java = tools/editor.** The editor, asset tools and build helpers run
  on a PC. Java is easier and safer for UI/tools, and editor speed does
  not affect game speed. The editor talks to the C++ core first by
  launching it as a process (`EngineBridge`), later possibly JNI or a
  socket for live preview.

## Layout

```
include/xeno/   C++ core headers (Math, Entity, Input, Physics, Lighting, Renderer, Engine)
src/main.cpp    C++ v0.1 demo
CMakeLists.txt  builds the C++ core demo
editor-java/    Java editor/tools (SceneModel, EngineBridge, Main)
docs/           plans (this file, REALISTIC-LIGHTING-PLAN.md)
```

## Honest status (v0.2)

Prototype only. .xscene scene format shared by editor+core; CPU
software PBR renderer (shadows, reflections, AA) drawing spheres to
a PPM file; GPU backend interface + shaders are stubs; gravity+ground
physics stub, input/window stubs, console Java editor that reads
scenes. No real GPU, window, Android build, textures, sound, or
playable game. Not photorealistic.

## Roadmap order (realistic, step by step)

1. ~~Scene file format~~ done in v0.2 (.xscene).
2. Real window + GPU renderer (Vulkan on Android, OpenGL ES fallback):
   meshes, textures, PBR shaders.
3. Shadow maps, HDR sky, post-processing (tonemap already in core).
4. Rigid-body physics, character controller, vehicles.
5. Animation, audio, asset pipeline in the Java editor.
6. Android export; only then think about a CUMILLA CITY-scale game.

A GTA-level engine is years of work for a full team. This project grows
slowly; current games stay on existing engines (Unity) meanwhile.
