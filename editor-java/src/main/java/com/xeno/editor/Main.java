package com.xeno.editor;

import java.nio.file.Path;

/**
 * XENO Editor v0.1 (Java). Console stub for now: lists a demo scene and
 * can launch the C++ engine demo. A real GUI (JavaFX/Swing viewport,
 * hierarchy panel, inspector) comes after the scene file format exists.
 *
 * Run:  javac -d editor-java/out $(find editor-java/src -name "*.java")
 *       java -cp editor-java/out com.xeno.editor.Main [path-to-xeno_engine_demo]
 */
public class Main {

    public static void main(String[] args) {
        System.out.println("XENO Editor v0.1 (Java tools layer) - prototype");

        SceneModel scene = new SceneModel();
        scene.add("RedBall", -1.4, 3.2, 0);
        scene.add("GoldBall", 0.0, 4.2, -0.4);
        scene.add("BlueBall", 1.5, 2.6, 0.2);

        System.out.println("Scene entities:");
        for (SceneModel.Entity e : scene.entities()) {
            System.out.println("  " + e);
        }

        if (args.length > 0) {
            int code = new EngineBridge(Path.of(args[0])).runDemo();
            System.out.println("[Editor] engine exited with code " + code);
        } else {
            System.out.println("[Editor] no engine binary given; pass its path to run the C++ demo.");
        }
    }
}
