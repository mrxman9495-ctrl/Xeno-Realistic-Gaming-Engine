# Realistic Renderer Asset Pipeline — Current Implementation

## Added to Android source
- Optional scene loading for `models/car.obj`, `models/girl_a.obj`, and `models/girl_b.obj`.
- Existing procedural car and two character proxies remain visible as fallback when model assets are absent.
- OBJ importer output (position, UV, normal) is now consumed by a dedicated GLES2 material renderer.
- Diffuse/albedo texture loading from Android assets, mipmaps, linear filtering and repeat wrapping.
- Normal-map sampling with screen-space derivative tangent reconstruction (requires GLES2 `GL_OES_standard_derivatives` extension).
- Directional Lambert lighting and ambient contribution in the imported-mesh shader.

## Optional asset paths
Put source models and textures in:
- `android-app/src/main/assets/models/car.obj`
- `android-app/src/main/assets/models/girl_a.obj`
- `android-app/src/main/assets/models/girl_b.obj`
- `android-app/src/main/assets/models/car_albedo.png`
- `android-app/src/main/assets/models/car_normal.png`

OBJ files should be triangulatable and include UVs/normals. Model scale/orientation may need adjustment. Missing texture files fall back to neutral gray material. Imported meshes render in addition to the procedural demo; they do not replace the fallback scene.

## Still not complete
- No real high-quality human/car model files are bundled in this repository yet.
- The shader is a mobile basic material, not full physically based metallic-roughness PBR.
- `uShadow` is a light intensity factor, not a shadow map. Real dynamic shadow-map rendering still requires a depth texture/framebuffer shadow pass and comparison shader.
- No skeleton/skin weights or glTF animation playback; the two procedural proxies have simple idle/step motion.
- Renderer remains GLES2. This implementation is intended as an incremental phone-compatible source foundation, not a finished AAA engine.

## Validation
Source commits were made through GitHub. An Android APK build and on-device rendering test have not yet been confirmed. Check the GitHub Actions build logs before treating this as build-ready.
