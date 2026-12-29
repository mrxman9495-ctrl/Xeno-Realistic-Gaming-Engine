package com.xeno.editor;

import java.util.ArrayList;
import java.util.List;

/**
 * Editor-side scene model (Java tools/editor layer).
 * Mirrors the C++ core's Entity/Scene for editing only; the game itself
 * always runs in the C++ engine. Saving/loading a scene file format is
 * the next step so editor and engine share one format.
 */
public class SceneModel {

    public static class Entity {
        public int id;
        public String name;
        public double x, y, z;
        public double radius = 0.5;
        public double roughness = 0.6;
        public double metallic = 0.0;

        public Entity(int id, String name, double x, double y, double z) {
            this.id = id;
            this.name = name;
            this.x = x;
            this.y = y;
            this.z = z;
        }

        @Override
        public String toString() {
            return "#" + id + " " + name + " pos=(" + x + ", " + y + ", " + z + ")"
                    + " radius=" + radius + " roughness=" + roughness
                    + " metallic=" + metallic;
        }
    }

    private final List<Entity> entities = new ArrayList<>();
    private int nextId = 1;

    public Entity add(String name, double x, double y, double z) {
        Entity e = new Entity(nextId++, name, x, y, z);
        entities.add(e);
        return e;
    }

    public List<Entity> entities() {
        return entities;
    }
}
