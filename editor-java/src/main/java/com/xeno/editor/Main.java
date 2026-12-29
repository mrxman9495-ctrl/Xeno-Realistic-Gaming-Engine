package com.xeno.editor;

import java.nio.file.Path;

/**
 * XENO Editor v0.2 (Java). Console stub: reads a .xscene scene file
 * (same format as the C++ core), lists its entities, and can launch
 * the C++ engine demo on that scene. GUI comes later.
 *
 * Run:  javac -d editor-java/out $(find editor-java/src -name "*.java")
 *       java -cp editor-java/out com.xeno.editor.Main [scene.xscene] [xeno_engine_demo]
 */
public class Main {

    public static void main(String[] args) {
        System.out.println("XENO Editor v0.2 (Java tools layer) - prototype");
        Path scenePath = args.length > 0 ? Path.of(args[0]) : Path.of("scenes/demo.xscene");

        try {
            SceneLoader.LoadedScene scene = SceneLoader.load(scenePath);
            System.out.println("Scene '" + scene.name + "' from " + scenePath
                    + " (fov=" + scene.fovDegrees + ")");
            for (SceneModel.Entity e : scene.entities) {
                System.out.println("  " + e);
            }
        } catch (Exception e) {
            System.out.println("[Editor] could not read scene: " + e.getMessage());
        }

        if (args.length > 1) {
            int code = new EngineBridge(Path.of(args[1])).runDemo(scenePath);
            System.out.println("[Editor] engine exited with code " + code);
        } else {
            System.out.println("[Editor] pass the engine binary path as 2nd arg to run the C++ demo.");
        }
    }
}
