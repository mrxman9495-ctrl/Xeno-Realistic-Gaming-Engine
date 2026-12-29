#version 300 es
// XENO Engine PBR vertex shader (OpenGL ES 3.0 / Vulkan GLSL base).
// Written in v0.2 against the CPU lighting model; compiled once the
// GPU backend lands. Not yet run on a GPU.
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUv;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUv;

void main() {
    vec4 world = uModel * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(uModel) * aNormal;
    vUv = aUv;
    gl_Position = uProjection * uView * world;
}
