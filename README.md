# XENO Realistic Gaming Engine

By **XENO Technology**.

A game engine built step by step, with a long-term goal of powering
original games such as CUMILLA CITY.

- **Engine core: C++** (rendering, physics, input, scene, math) - ships in games.
- **Tools/editor: Java** (`editor-java/`) - runs on PC, launches/talks to the C++ core.

## Status: v0.1 prototype

First code. Small C++ core: math (Vec3/Mat4/Color), entity/scene,
input state stub, physics stub (gravity + ground bounce), PBR-shaped
lighting math (Lambert + specular + Fresnel, ACES tonemap, sRGB), a
CPU software renderer that draws spheres to a PPM image, and a
fixed-timestep engine loop with a window stub. Java editor is a
console stub (scene model + launching the C++ demo).

**Honest note:** this is a prototype, not photorealistic, not a
playable game, no GPU/window/Android build yet. A GTA-level engine
takes years. Current games continue on existing engines while this
grows slowly. See `docs/ARCHITECTURE.md` and
`docs/REALISTIC-LIGHTING-PLAN.md`.

## Build the C++ demo

```sh
cmake -B build
cmake --build build
./build/xeno_engine_demo   # writes xeno_v01_frame.ppm
```

Or without CMake: `g++ -std=c++17 -O2 -Iinclude src/main.cpp -o xeno_engine_demo`

## Run the Java editor stub

```sh
javac -d editor-java/out $(find editor-java/src -name "*.java")
java -cp editor-java/out com.xeno.editor.Main ./build/xeno_engine_demo
```

## Areas still to build over time

- GPU rendering (Vulkan/OpenGL ES), textures, shadows, GI
- Real rigid-body physics, animation, sound
- Scene file format shared by editor and engine
- Java editor GUI, asset tools, Android export
