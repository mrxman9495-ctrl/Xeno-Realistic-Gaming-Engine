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

## Honest status (v0.1)

Prototype only. CPU software renderer drawing spheres to a PPM file,
gravity+ground physics stub, input state stub, window stub, console
Java editor stub. No GPU, no window, no Android build, no textures,
no sound, no playable game. Not photorealistic.

## Roadmap order (realistic, step by step)

1. Scene file format shared by Java editor and C++ core.
2. Real window + GPU renderer (Vulkan on Android, OpenGL ES fallback):
   meshes, textures, PBR shaders.
3. Shadow maps, HDR sky, post-processing (tonemap already in core).
4. Rigid-body physics, character controller, vehicles.
5. Animation, audio, asset pipeline in the Java editor.
6. Android export; only then think about a CUMILLA CITY-scale game.

A GTA-level engine is years of work for a full team. This project grows
slowly; current games stay on existing engines (Unity) meanwhile.
