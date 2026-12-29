// XENO Realistic Gaming Engine v0.3 demo (C++ core).
// Loads a .xscene scene file (default scenes/demo.xscene), simulates
// 2 seconds of physics at 60 Hz, renders one frame (soft shadows + GGX PBR +
// procedural textures + reflections + anti-aliasing) to a PPM and prints entity state.
// Usage: xeno_engine_demo [scene.xscene] [output.ppm]
// Prototype, NOT photorealistic, NOT a playable game. See README.md.
#include <cstdio>
#include <string>
#include "xeno/Engine.h"
#include "xeno/SceneLoader.h"

int main(int argc, char** argv) {
    std::string scenePath = argc > 1 ? argv[1] : "scenes/demo.xscene";
    std::string outPath = argc > 2 ? argv[2] : "xeno_v03_frame.ppm";

    xeno::Engine engine;
    if (!engine.init()) return 1;

    std::string sceneName = "Untitled";
    if (!xeno::loadSceneFile(scenePath, engine.scene, engine.renderer, sceneName)) {
        std::printf("[XENO] falling back to built-in demo scene\n");
        auto& red = engine.scene.add("RedBall", {-1.4f, 3.2f, 0}, {0.75f, 0.12f, 0.10f}, 0.55f);
        red.useGravity = true; red.material.roughness = 0.35f;
        auto& gold = engine.scene.add("GoldBall", {0.0f, 4.2f, -0.4f}, {0.85f, 0.62f, 0.18f}, 0.7f);
        gold.useGravity = true; gold.material.roughness = 0.18f; gold.material.metallic = 1.0f;
    }

    const float dt = 1.0f / 60.0f;
    for (int frame = 0; frame < 120; ++frame) engine.step(dt);

    for (const auto& e : engine.scene.entities()) {
        std::printf("[XENO] %s pos=(%.2f, %.2f, %.2f) vel_y=%.2f\n",
                    e.name.c_str(), e.transform.position.x, e.transform.position.y,
                    e.transform.position.z, e.velocity.y);
    }

    xeno::Framebuffer fb;
    fb.resize(960, 540);
    engine.renderer.render(engine.scene, fb);
    if (fb.writePPM(outPath))
        std::printf("[XENO] frame written: %s (960x540)\n", outPath.c_str());
    else
        std::printf("[XENO] WARNING: could not write frame file\n");

    engine.shutdown();
    std::printf("[XENO] v0.3 demo done, scene '%s', %.2fs simulated.\n",
                sceneName.c_str(), engine.timeSeconds);
    return 0;
}
