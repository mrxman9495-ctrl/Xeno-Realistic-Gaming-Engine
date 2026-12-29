# Realistic Character, Vehicle & Rendering Asset Plan

## Current Android showcase
The Android GLES2 demo now places two distinct female character proxies beside the sports-car showcase. They have separate outfit/hair colors and simple block-built body parts. This is a visible scene placeholder, not a realistic scanned or sculpted human mesh.

The car is still procedural box geometry. The current GLES2 shader uses vertex colors and basic directional brightness; it does not yet load image textures, tangent-space normal maps, PBR material maps, or a real-time shadow map.

## Target asset formats
- Characters: rigged glTF 2.0 / GLB, skinned mesh, skeleton, idle/walk animation, base-color + normal + roughness textures.
- Car: glTF 2.0 / GLB with separate body, glass, wheel and interior meshes; metallic-roughness material; normal map; rotating wheels.
- Environment: tiled terrain textures, heightmap terrain, road markings, city modular meshes, sky environment.
- Lighting: GLES3 shadow-map framebuffer, directional sun, cascaded or stabilized shadows if device performance permits.

## Next implementation stages
1. Move Android renderer from GLES2 color-only demo to GLES3 material renderer.
2. Implement GLB/glTF loading, vertex normals, UVs, tangents, texture loading and skinning.
3. Implement metallic-roughness PBR and normal mapping.
4. Add shadow-map rendering and character/car shadow receivers.
5. Replace proxies with legally sourced or original rigged character/car assets and add animation/vehicle physics.

## Performance note
Samsung Galaxy A07 is a mobile low/mid-range target. Keep a mobile quality profile with lower texture resolution, reduced shadow map size, limited draw distance and LODs. High-end desktop-quality visuals need a separate higher-quality profile and may not run at full fidelity on this device.
