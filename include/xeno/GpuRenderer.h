#pragma once
// GPU renderer backend step (C++), v0.2: interface + honest stubs.
// The real Vulkan (Android) / OpenGL ES implementation is the next big
// step and needs a platform window + GPU context, which CI and this
// prototype do not have yet. What exists now: the backend interface the
// engine will call, backend selection, and the PBR shader sources in
// shaders/ written against the same lighting model as Lighting.h, so
// the GPU path starts from tested math instead of a blank page.
// create() returns false and says why - it does NOT pretend a GPU
// renderer is running. The CPU Renderer stays the working path.
#include <cstdio>
#include <string>
#include "xeno/Entity.h"

namespace xeno {

enum class GpuBackend { None, OpenGLES, Vulkan };

inline const char* backendName(GpuBackend b) {
    switch (b) {
        case GpuBackend::OpenGLES: return "OpenGL ES 3.0";
        case GpuBackend::Vulkan: return "Vulkan 1.1";
        default: return "none (CPU software renderer)";
    }
}

class GpuRenderer {
public:
    GpuBackend backend = GpuBackend::None;
    bool initialized = false;

    // Planned init order for the real implementation:
    // 1. platform window/surface (Android NativeActivity / desktop)
    // 2. device + swapchain, depth buffer
    // 3. compile shaders/pbr.vert + shaders/pbr.frag
    // 4. mesh/texture upload, per-frame uniform (camera, sun)
    bool create(GpuBackend wanted) {
        std::printf("[XENO] GPU renderer requested: %s\n", backendName(wanted));
        std::printf("[XENO] GPU backend not implemented yet (v0.2 stub); "
                    "falling back to CPU software renderer.\n");
        backend = GpuBackend::None;
        initialized = false;
        return false;
    }
    void drawScene(const Scene& /*scene*/) {
        // No-op until create() can succeed; CPU Renderer draws instead.
    }
    void shutdown() { initialized = false; backend = GpuBackend::None; }
};

}  // namespace xeno
