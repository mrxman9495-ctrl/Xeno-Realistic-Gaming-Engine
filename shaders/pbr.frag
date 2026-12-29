#version 300 es
// XENO Engine PBR fragment shader: Cook-Torrance GGX, the GPU version
// of include/xeno/Lighting.h. v0.2: written, not yet compiled/run -
// that happens with the Vulkan/OpenGL ES backend step.
precision highp float;

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUv;

uniform vec3 uCameraPos;
uniform vec3 uSunDirection;   // direction light travels
uniform vec3 uSunColor;
uniform float uSunIntensity;
uniform vec3 uAlbedo;
uniform float uRoughness;
uniform float uMetallic;
uniform vec3 uEmissive;
uniform vec3 uAmbientSky;

out vec4 fragColor;

const float PI = 3.14159265359;

float distributionGGX(vec3 n, vec3 h, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float ndh = max(dot(n, h), 0.0);
    float denom = ndh * ndh * (a2 - 1.0) + 1.0;
    return a2 / (PI * denom * denom);
}
float geometrySchlickGGX(float ndv, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return ndv / (ndv * (1.0 - k) + k);
}
vec3 fresnelSchlick(float cosTheta, vec3 f0) {
    return f0 + (1.0 - f0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}
vec3 aces(vec3 x) {
    return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0);
}

void main() {
    vec3 n = normalize(vNormal);
    vec3 v = normalize(uCameraPos - vWorldPos);
    vec3 l = normalize(-uSunDirection);
    vec3 h = normalize(l + v);
    float ndl = max(dot(n, l), 0.0);
    float ndv = max(dot(n, v), 0.0);

    vec3 f0 = mix(vec3(0.04), uAlbedo, uMetallic);
    float d = distributionGGX(n, h, uRoughness);
    float g = geometrySchlickGGX(ndv, uRoughness) * geometrySchlickGGX(ndl, uRoughness);
    vec3 f = fresnelSchlick(max(dot(h, v), 0.0), f0);
    vec3 specular = (d * g * f) / max(4.0 * ndv * ndl, 0.0001);
    vec3 diffuse = (vec3(1.0) - f) * (1.0 - uMetallic) * uAlbedo / PI;

    vec3 direct = (diffuse + specular) * uSunColor * uSunIntensity * ndl;
    vec3 ambient = uAlbedo * uAmbientSky;
    vec3 hdr = direct + ambient + uEmissive;
    fragColor = vec4(pow(aces(hdr), vec3(1.0 / 2.2)), 1.0);
}
