#pragma once
// Scene file format (.xscene, JSON) shared by the Java editor and the
// C++ core - v0.3 (shape/texture). Dependency-free mini JSON parser (objects, arrays,
// strings, numbers, booleans, null) so the core stays self-contained.
// Format spec: docs/SCENE-FORMAT.md
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "xeno/Entity.h"
#include "xeno/Renderer.h"

namespace xeno {

struct Json {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    bool boolean = false;
    double number = 0;
    std::string str;
    std::vector<Json> array;
    std::map<std::string, Json> object;
    const Json* find(const char* key) const {
        if (type != Object) return nullptr;
        auto it = object.find(key);
        return it == object.end() ? nullptr : &it->second;
    }
    double num(double fallback) const { return type == Number ? number : fallback; }
    bool flag(bool fallback) const { return type == Bool ? boolean : fallback; }
};

class JsonParser {
public:
    explicit JsonParser(const std::string& text) : s_(text) {}
    bool parse(Json& out) {
        skipWs();
        if (!value(out)) return false;
        skipWs();
        return pos_ == s_.size();
    }
private:
    const std::string& s_;
    size_t pos_ = 0;
    void skipWs() { while (pos_ < s_.size() && (s_[pos_] == ' ' || s_[pos_] == '\n' ||
                                                s_[pos_] == '\r' || s_[pos_] == '\t')) ++pos_; }
    bool consume(char c) { skipWs(); if (pos_ < s_.size() && s_[pos_] == c) { ++pos_; return true; } return false; }
    bool value(Json& out) {
        skipWs();
        if (pos_ >= s_.size()) return false;
        char c = s_[pos_];
        if (c == '{') {
            out.type = Json::Object; ++pos_;
            if (consume('}')) return true;
            while (true) {
                Json key;
                if (!value(key) || key.type != Json::String) return false;
                if (!consume(':')) return false;
                Json v;
                if (!value(v)) return false;
                out.object[key.str] = v;
                if (consume('}')) return true;
                if (!consume(',')) return false;
            }
        }
        if (c == '[') {
            out.type = Json::Array; ++pos_;
            if (consume(']')) return true;
            while (true) {
                Json v;
                if (!value(v)) return false;
                out.array.push_back(v);
                if (consume(']')) return true;
                if (!consume(',')) return false;
            }
        }
        if (c == '"') {
            out.type = Json::String; ++pos_;
            while (pos_ < s_.size() && s_[pos_] != '"') {
                if (s_[pos_] == '\\' && pos_ + 1 < s_.size()) ++pos_;
                out.str += s_[pos_++];
            }
            if (pos_ >= s_.size()) return false;
            ++pos_;
            return true;
        }
        if (s_.compare(pos_, 4, "true") == 0) { out.type = Json::Bool; out.boolean = true; pos_ += 4; return true; }
        if (s_.compare(pos_, 5, "false") == 0) { out.type = Json::Bool; out.boolean = false; pos_ += 5; return true; }
        if (s_.compare(pos_, 4, "null") == 0) { out.type = Json::Null; pos_ += 4; return true; }
        char* end = nullptr;
        out.number = std::strtod(s_.c_str() + pos_, &end);
        if (end == s_.c_str() + pos_) return false;
        out.type = Json::Number;
        pos_ = static_cast<size_t>(end - s_.c_str());
        return true;
    }
};

inline Vec3 jsonVec3(const Json* j, const Vec3& fallback) {
    if (!j || j->type != Json::Array || j->array.size() < 3) return fallback;
    return {static_cast<float>(j->array[0].num(fallback.x)),
            static_cast<float>(j->array[1].num(fallback.y)),
            static_cast<float>(j->array[2].num(fallback.z))};
}
inline Color jsonColor(const Json* j, const Color& fallback) {
    Vec3 v = jsonVec3(j, {fallback.r, fallback.g, fallback.b});
    return {v.x, v.y, v.z};
}

// Loads a .xscene file into scene + renderer settings. Returns false
// (and prints why) on missing file, bad JSON, or wrong format tag.
inline bool loadSceneFile(const std::string& path, Scene& scene, Renderer& renderer,
                          std::string& sceneName) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { std::printf("[XENO] scene file not found: %s\n", path.c_str()); return false; }
    std::string text;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) text.append(buf, n);
    std::fclose(f);

    Json root;
    if (!JsonParser(text).parse(root)) {
        std::printf("[XENO] scene file is not valid JSON: %s\n", path.c_str());
        return false;
    }
    const Json* format = root.find("format");
    if (!format || format->str != "xeno-scene") {
        std::printf("[XENO] not a xeno-scene file: %s\n", path.c_str());
        return false;
    }
    if (const Json* name = root.find("name")) sceneName = name->str;

    if (const Json* cam = root.find("camera")) {
        renderer.cameraPos = jsonVec3(cam->find("position"), renderer.cameraPos);
        if (const Json* fov = cam->find("fovDegrees"))
            renderer.fovDegrees = static_cast<float>(fov->num(renderer.fovDegrees));
    }
    if (const Json* sun = root.find("sun")) {
        renderer.sun.direction = jsonVec3(sun->find("direction"), renderer.sun.direction);
        renderer.sun.color = jsonColor(sun->find("color"), renderer.sun.color);
        if (const Json* i = sun->find("intensity"))
            renderer.sun.intensity = static_cast<float>(i->num(renderer.sun.intensity));
    }
    if (const Json* sky = root.find("sky")) {
        renderer.skyHorizon = jsonColor(sky->find("horizon"), renderer.skyHorizon);
        renderer.skyZenith = jsonColor(sky->find("zenith"), renderer.skyZenith);
        renderer.ambientSky = jsonColor(sky->find("ambient"), renderer.ambientSky);
    }
    const Json* entities = root.find("entities");
    if (!entities || entities->type != Json::Array) {
        std::printf("[XENO] scene has no entities array: %s\n", path.c_str());
        return false;
    }
    for (const Json& ej : entities->array) {
        std::string name = "Entity";
        if (const Json* nm = ej.find("name")) name = nm->str;
        Vec3 pos = jsonVec3(ej.find("position"), {0, 0, 0});
        Color albedo = jsonColor(ej.find("albedo"), {0.8f, 0.8f, 0.8f});
        float radius = 0.5f;
        if (const Json* r = ej.find("radius")) radius = static_cast<float>(r->num(radius));
        Entity& e = scene.add(name, pos, albedo, radius);
        if (const Json* v = ej.find("roughness")) e.material.roughness = static_cast<float>(v->num(e.material.roughness));
        if (const Json* v = ej.find("metallic")) e.material.metallic = static_cast<float>(v->num(e.material.metallic));
        e.material.emissive = jsonColor(ej.find("emissive"), {0, 0, 0});
        if (const Json* v = ej.find("gravity")) e.useGravity = v->flag(false);
        if (const Json* v = ej.find("static")) e.isStatic = v->flag(false);
        e.velocity = jsonVec3(ej.find("velocity"), {0, 0, 0});
        if (const Json* v = ej.find("shape"))
            if (v->str == "box") e.shape = Shape::Box;
        e.halfExtents = jsonVec3(ej.find("halfExtents"), e.halfExtents);
        if (const Json* v = ej.find("texture")) {
            if (v->str == "brick") e.material.texture = TEX_BRICK;
            else if (v->str == "asphalt") e.material.texture = TEX_ASPHALT;
            else if (v->str == "concrete") e.material.texture = TEX_CONCRETE;
            else if (v->str == "grass") e.material.texture = TEX_GRASS;
            else if (v->str == "plaster") e.material.texture = TEX_PLASTER;
            else if (v->str == "road") e.material.texture = TEX_ROAD;
            else if (v->str == "facade") e.material.texture = TEX_FACADE;
        }
    }
    std::printf("[XENO] loaded scene '%s' (%zu entities) from %s\n",
                sceneName.c_str(), scene.entities().size(), path.c_str());
    return true;
}

}  // namespace xeno
