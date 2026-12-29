package com.xeno.editor;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Reads .xscene scene files (JSON) - the same format the C++ core loads
 * (docs/SCENE-FORMAT.md). v0.2: small dependency-free reader for the
 * fields the editor shows; a full JSON library can replace it later
 * without changing the format.
 */
public class SceneLoader {

    public static class LoadedScene {
        public String name = "Untitled";
        public double[] cameraPosition;
        public double fovDegrees = 55.0;
        public final List<SceneModel.Entity> entities = new ArrayList<>();
    }

    private static final Pattern NAME = Pattern.compile("\"name\"\\s*:\\s*\"([^\"]*)\"");
    private static final Pattern NUMBER = Pattern.compile("-?\\d+(?:\\.\\d+)?(?:[eE][-+]?\\d+)?");

    public static LoadedScene load(Path path) throws IOException {
        String text = Files.readString(path);
        if (!text.contains("\"xeno-scene\"")) {
            throw new IOException("not a xeno-scene file: " + path);
        }
        LoadedScene scene = new LoadedScene();
        Matcher sceneName = NAME.matcher(text);
        if (sceneName.find()) scene.name = sceneName.group(1);

        scene.cameraPosition = vec3After(text, "\"camera\"");
        Double fov = numberAfter(text, "\"fovDegrees\"");
        if (fov != null) scene.fovDegrees = fov;

        int entitiesAt = text.indexOf("\"entities\"");
        if (entitiesAt < 0) throw new IOException("scene has no entities: " + path);
        String tail = text.substring(entitiesAt);
        // Each entity object starts at its "name" key in this format.
        Matcher names = NAME.matcher(tail);
        List<Integer> starts = new ArrayList<>();
        List<String> entityNames = new ArrayList<>();
        while (names.find()) {
            starts.add(names.start());
            entityNames.add(names.group(1));
        }
        int id = 1;
        for (int i = 0; i < starts.size(); i++) {
            int end = i + 1 < starts.size() ? starts.get(i + 1) : tail.length();
            String obj = tail.substring(starts.get(i), end);
            double[] pos = vec3After(obj, "\"position\"");
            SceneModel.Entity e = new SceneModel.Entity(id++, entityNames.get(i),
                    pos != null ? pos[0] : 0, pos != null ? pos[1] : 0, pos != null ? pos[2] : 0);
            Double radius = numberAfter(obj, "\"radius\"");
            if (radius != null) e.radius = radius;
            Double roughness = numberAfter(obj, "\"roughness\"");
            if (roughness != null) e.roughness = roughness;
            Double metallic = numberAfter(obj, "\"metallic\"");
            if (metallic != null) e.metallic = metallic;
            e.albedo = vec3After(obj, "\"albedo\"");
            e.gravity = obj.contains("\"gravity\": true") || obj.contains("\"gravity\":true");
            scene.entities.add(e);
        }
        return scene;
    }

    private static double[] vec3After(String text, String key) {
        int at = text.indexOf(key);
        if (at < 0) return null;
        int open = text.indexOf('[', at);
        int close = text.indexOf(']', at);
        if (open < 0 || close < open) return null;
        Matcher m = NUMBER.matcher(text.substring(open, close));
        double[] out = new double[3];
        int i = 0;
        while (m.find() && i < 3) out[i++] = Double.parseDouble(m.group());
        return i == 3 ? out : null;
    }

    private static Double numberAfter(String text, String key) {
        int at = text.indexOf(key);
        if (at < 0) return null;
        Matcher m = NUMBER.matcher(text.substring(at + key.length()));
        return m.find() ? Double.parseDouble(m.group()) : null;
    }
}
