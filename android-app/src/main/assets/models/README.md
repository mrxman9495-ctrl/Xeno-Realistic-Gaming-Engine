# Android sample mesh assets

These small OBJ files are starter placeholder geometry and are loaded by the Android GLES2 scene when present. They are **not** photorealistic assets or rigged characters.

- `car.obj`: simple body/cabin mesh.
- `girl_a.obj`, `girl_b.obj`: separate unrigged block-form humanoid sample meshes.
- Optional textures expected by current renderer: `car_albedo.png`, `car_normal.png`. They are not included yet, so the material shader uses a flat fallback color.
- Replace these meshes with properly licensed, UV-unwrapped detailed OBJ/GLB assets. OBJ has no skeleton, skin weights, or animation; use glTF 2.0 for rigged characters and PBR workflows.
