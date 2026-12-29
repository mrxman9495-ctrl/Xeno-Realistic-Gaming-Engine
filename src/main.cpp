// XENO Realistic Gaming Engine v0.1 demo (C++ core).
// Builds a tiny scene, simulates 2 seconds of physics at 60 Hz,
// renders one frame to xeno_v01_frame.ppm and prints entity state.
// This proves the core loop runs. It is a prototype, NOT photorealistic
// and NOT a playable game. See README.md / docs/.
#include <cstdio>
#include "xeno/Engine.h"

int main() {
    xeno::Engine engine;
    if (!engine.init()) return 1;

    auto& red = engine.scene.add("RedBall", {-1.4f, 3.2f, 0}, {0.75f, 0.12f, 0.10f}, 0.55f);
    red.useGravity = true; red.material.roughness = 0.35f;
    auto& gold = engine.scene.add("GoldBall", {0.0f, 4.2f, -0.4f}, {0.85f, 0.62f, 0.18f}, 0.7f);
    gold.useGravity = true; gold.material.roughness = 0.22f; gold.material.metallic = 1.0f;
    auto& blue = engine.scene.add("BlueBall", {1.5f, 2.6f, 0.2f}, {0.12f, 0.30f, 0.80f}, 0.5f);
    blue.useGravity = true; blue.material.roughness = 0.55f;

    const float dt = 1.0f / 60.0f;
    for (int frame = 0; frame < 120; ++frame) engine.step(dt);  // 2 seconds

    for (const auto& e : engine.scene.entities()) {
        std::printf("[XENO] %s pos=(%.2f, %.2f, %.2f) vel_y=%.2f\n",
                    e.name.c_str(), e.transform.position.x, e.transform.position.y,
                    e.transform.position.z, e.velocity.y);
    }

    xeno::Framebuffer fb;
    fb.resize(640, 360);
    engine.renderer.render(engine.scene, fb);
    if (fb.writePPM("xeno_v01_frame.ppm"))
        std::printf("[XENO] frame written: xeno_v01_frame.ppm (640x360)\n");
    else
        std::printf("[XENO] WARNING: could not write frame file\n");

    engine.shutdown();
    std::printf("[XENO] v0.1 demo done in %.2fs simulated time.\n", engine.timeSeconds);
    return 0;
}
