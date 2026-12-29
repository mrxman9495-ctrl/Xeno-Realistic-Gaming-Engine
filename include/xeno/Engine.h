#pragma once
// Engine core (C++), v0.2: fixed-timestep loop tying scene, physics,
// input and renderer together. Window creation is a stub until the
// platform layer (Android Vulkan / desktop) is written.
#include <cstdio>
#include "xeno/Entity.h"
#include "xeno/Input.h"
#include "xeno/Physics.h"
#include "xeno/Renderer.h"
#include "xeno/GpuRenderer.h"

namespace xeno {

struct WindowStub {
    int width = 1280, height = 720;
    bool open = false;
    bool create(const char* title) {
        std::printf("[XENO] window stub: '%s' %dx%d (no real window in v0.2)\n", title, width, height);
        open = true;
        return true;
    }
    void close() { open = false; }
};

class Engine {
public:
    Scene scene;
    PhysicsWorld physics;
    InputState input;
    Renderer renderer;
    GpuRenderer gpu;  // v0.2 stub; CPU renderer is the working path
    WindowStub window;
    double timeSeconds = 0;

    bool init() {
        std::printf("[XENO] Xeno Realistic Gaming Engine v0.2 (prototype)\n");
        gpu.create(GpuBackend::Vulkan);  // honest stub: falls back to CPU
        return window.create("XENO Engine");
    }
    // One fixed step: input -> physics -> (render is called separately).
    void step(float dt) {
        if (input.isDown(Key::W)) renderer.cameraPos.z -= 3.0f * dt;
        if (input.isDown(Key::S)) renderer.cameraPos.z += 3.0f * dt;
        if (input.isDown(Key::A)) renderer.cameraPos.x -= 3.0f * dt;
        if (input.isDown(Key::D)) renderer.cameraPos.x += 3.0f * dt;
        physics.step(scene, dt);
        timeSeconds += dt;
    }
    void shutdown() { gpu.shutdown(); window.close(); }
};

}  // namespace xeno
