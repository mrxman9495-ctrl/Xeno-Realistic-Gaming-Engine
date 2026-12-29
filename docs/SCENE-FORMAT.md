# Scene format (.xscene)

JSON, shared by the Java editor and the C++ core since v0.2.
Example: `scenes/demo.xscene`.

```json
{
  "format": "xeno-scene",
  "version": 1,
  "name": "DemoScene",
  "camera": { "position": [0, 1.7, 7.2], "fovDegrees": 55 },
  "sun": { "direction": [-0.45, -0.8, -0.35], "color": [1, 0.95, 0.88], "intensity": 3 },
  "sky": { "horizon": [0.55, 0.65, 0.8], "zenith": [0.15, 0.32, 0.65], "ambient": [0.1, 0.13, 0.18] },
  "entities": [
    { "name": "GoldBall", "position": [0, 4.2, -0.4], "radius": 0.7,
      "albedo": [0.85, 0.62, 0.18], "roughness": 0.18, "metallic": 1.0,
      "gravity": true }
  ]
}
```

Entity fields: `name`, `position` [x,y,z], `radius`, `albedo` (linear
RGB), `roughness` 0-1, `metallic` 0-1, `emissive` [r,g,b], `gravity`
bool, `static` bool, `velocity` [x,y,z]. Missing fields use defaults.
Entities are spheres until mesh loading exists; the format will gain
`mesh`/`texture` fields then, without breaking version 1 files.
