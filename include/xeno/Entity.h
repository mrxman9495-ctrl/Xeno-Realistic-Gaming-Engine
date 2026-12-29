#pragma once
// Entity / scene core (C++), v0.3: sphere + box shapes, procedural
// texture id on materials. Simple list; a real ECS comes later.
#include <string>
#include <vector>
#include "xeno/Math.h"

namespace xeno {

struct Transform {
    Vec3 position{0, 0, 0};
    Vec3 rotationDeg{0, 0, 0};
    Vec3 scale{1, 1, 1};
    Mat4 matrix() const { return Mat4::translation(position) * Mat4::scale(scale); }
};

// Procedural texture ids (see ProceduralTextures.h). 0 = flat albedo.
enum TextureId { TEX_NONE=0, TEX_BRICK=1, TEX_ASPHALT=2, TEX_CONCRETE=3,
                 TEX_GRASS=4, TEX_PLASTER=5, TEX_ROAD=6, TEX_FACADE=7 };

struct Material {
    Color albedo{0.8f, 0.8f, 0.8f};  // base color, linear
    float roughness = 0.6f;           // 0 = mirror smooth, 1 = fully rough (PBR)
    float metallic = 0.0f;            // 0 = dielectric, 1 = metal (PBR)
    Color emissive{0, 0, 0};          // self-glow color, linear HDR
    int texture = TEX_NONE;           // procedural texture, tinted by albedo
};

enum class Shape { Sphere, Box };    // v0.3: boxes = buildings/walls

struct Entity {
    int id = 0;
    std::string name;
    Transform transform;
    Material material;
    float radius = 0.5f;              // sphere radius for the demo renderer
    Shape shape = Shape::Sphere;
    Vec3 halfExtents{0.5f, 0.5f, 0.5f};  // box half-size when shape==Box
    Vec3 velocity{0, 0, 0};
    bool useGravity = false;
    bool isStatic = false;
};

class Scene {
public:
    Entity& add(const std::string& name, const Vec3& pos, const Color& albedo, float radius) {
        Entity e;
        e.id = nextId_++;
        e.name = name;
        e.transform.position = pos;
        e.material.albedo = albedo;
        e.radius = radius;
        entities_.push_back(e);
        return entities_.back();
    }
    std::vector<Entity>& entities() { return entities_; }
    const std::vector<Entity>& entities() const { return entities_; }
private:
    std::vector<Entity> entities_;
    int nextId_ = 1;
};

}  // namespace xeno
