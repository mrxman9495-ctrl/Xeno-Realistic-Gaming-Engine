# Android 3D Scene Showcase (v0.4)

The Android GLES2 demo now draws a complete procedural showcase scene instead of a lone cube:

- Large green terrain base and paved road with dashed center marks / sidewalks
- Low-poly city buildings with blue window panels
- Stylized trees / park
- Procedural sports car body, cabin, windows and four wheels
- Simple low-poly standing humanoid with head, torso, arms and legs
- Sky background, perspective camera, depth test and basic vertex-color shading
- Touch drag orbit camera, landscape HUD

Scene/material/environment configuration is described in `assets/demo-world.json`.

## Limitations (honest)

These are primitive-based prototype models, not imported detailed character/car meshes. The current renderer does **not** yet implement PBR texture maps, normal maps, real shadow mapping, reflections, dynamic lighting, skeletal animation, terrain heightmaps, vehicle physics, collision system, NPC behavior, or a production editor. The JSON is a scene/material design manifest and is not yet loaded by the runtime.

## Next production-quality systems

1. OBJ/glTF mesh + texture import and runtime asset loader
2. Normal/tangent attributes, PBR metallic-roughness shader, albedo/normal/roughness maps
3. Directional/point lights, shadow maps, environment cubemap, tone mapping and fog
4. Heightmap terrain, vegetation/instancing and world chunk streaming
5. Physics integration (Bullet or a carefully scoped custom system), collisions, rigid bodies and vehicle suspension
6. Character rig, animation, third-person controller, camera collision
7. Audio, game input, UI, save/load, scene editor and optimized Android NDK/C++ engine core

This is a more complete visual demo scene, not a claim of photorealistic or GTA-scale engine readiness.
