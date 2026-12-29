# XENO Realistic Gaming Engine

By **XENO Technology**.

A game engine built step by step, with a long-term goal of powering
original games such as CUMILLA CITY.

- **Engine core: C++** (rendering, physics, input, scene, math) - ships in games.
- **Tools/editor: Java** (`editor-java/`) - runs on PC, launches/talks to the C++ core.

## Status: v0.2 prototype

Scene file format (`.xscene` JSON, `scenes/demo.xscene`) shared by the
Java editor and C++ core; CPU software PBR renderer now with hard
shadows, one-bounce reflections, checker ground, emissive materials,
sun disc and 2x2 anti-aliasing; GPU renderer backend interface + PBR
GLSL shaders (`shaders/`) as an honest stub - `create()` reports not
implemented and falls back to CPU. Java editor reads the scene file
and launches the engine on it.

**Honest note:** this is a prototype, not photorealistic, not a
playable game, no real GPU/window/Android build yet (GPU backend is a stub). A GTA-level engine
takes years. Current games continue on existing engines while this
grows slowly. See `docs/ARCHITECTURE.md` and
`docs/REALISTIC-LIGHTING-PLAN.md`.

## Build the C++ demo

```sh
cmake -B build
cmake --build build
./build/xeno_engine_demo scenes/demo.xscene   # writes xeno_v02_frame.ppm
```

Or without CMake: `g++ -std=c++17 -O2 -Iinclude src/main.cpp -o xeno_engine_demo`

## Run the Java editor stub

```sh
javac -d editor-java/out $(find editor-java/src -name "*.java")
java -cp editor-java/out com.xeno.editor.Main scenes/demo.xscene ./build/xeno_engine_demo
```

## Areas still to build over time

- GPU rendering (Vulkan/OpenGL ES), textures, shadows, GI
- Real rigid-body physics, animation, sound
- Java editor GUI, asset tools, Android export

## Realistic base: O3DE (2026-12-29)

XENO Engine's realistic path is now built **on Open 3D Engine
(O3DE)** by the Open 3D Foundation — not original XENO code — used
under **Apache License 2.0** (MIT also offered upstream). Fork with
all upstream notices intact:
https://github.com/mrxman9495-ctrl/o3de

See `docs/O3DE-BASE.md`, `NOTICE`, `THIRD_PARTY_NOTICES.md`, and
`scripts/setup-o3de.ps1` / `scripts/setup-o3de.sh`. Honest limit:
O3DE editor/build needs a PC (16 GB RAM, DX12/Vulkan GPU, 40–100+ GB
disk); it does not run on a phone. The v0.1/v0.2 prototype above is
kept for reference only.
