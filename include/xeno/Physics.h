#pragma once
// Physics stub (C++). Gravity + ground bounce only in v0.1.
// Real rigid-body physics (collision shapes, joints, vehicles) is a
// multi-year system; see docs/ARCHITECTURE.md.
#include "xeno/Entity.h"

namespace xeno {

struct PhysicsWorld {
    Vec3 gravity{0, -9.81f, 0};
    float groundY = 0.0f;
    float restitution = 0.45f;  // bounciness

    void step(Scene& scene, float dt) const {
        for (Entity& e : scene.entities()) {
            if (e.isStatic || !e.useGravity) continue;
            e.velocity += gravity * dt;
            e.transform.position += e.velocity * dt;
            float floorY = groundY + e.radius;
            if (e.transform.position.y < floorY) {
                e.transform.position.y = floorY;
                if (e.velocity.y < 0) e.velocity.y = -e.velocity.y * restitution;
                if (std::abs(e.velocity.y) < 0.25f) e.velocity.y = 0;
            }
        }
    }
};

}  // namespace xeno
