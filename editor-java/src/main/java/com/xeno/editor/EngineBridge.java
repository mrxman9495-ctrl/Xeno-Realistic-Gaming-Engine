package com.xeno.editor;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.nio.file.Path;

/**
 * Bridge from the Java editor to the C++ engine core.
 * v0.2: launches the compiled C++ demo as a separate process and streams
 * its log into the editor. Later options: JNI for direct calls, or a
 * socket protocol for live preview. Process launch is simplest and keeps
 * editor crashes separate from engine crashes.
 */
public class EngineBridge {

    private final Path engineBinary;

    public EngineBridge(Path engineBinary) {
        this.engineBinary = engineBinary;
    }

    /** Runs the engine demo; returns its exit code, or -1 if it could not start. */
    public int runDemo() { return runDemo(null); }

    public int runDemo(java.nio.file.Path sceneFile) {
        System.out.println("[Editor] launching C++ engine: " + engineBinary);
        try {
            ProcessBuilder builder = sceneFile != null
                    ? new ProcessBuilder(engineBinary.toString(), sceneFile.toString())
                    : new ProcessBuilder(engineBinary.toString());
            Process process = builder
                    .redirectErrorStream(true)
                    .start();
            try (BufferedReader reader = new BufferedReader(
                    new InputStreamReader(process.getInputStream()))) {
                String line;
                while ((line = reader.readLine()) != null) {
                    System.out.println("[Engine] " + line);
                }
            }
            return process.waitFor();
        } catch (Exception e) {
            System.out.println("[Editor] could not launch engine: " + e.getMessage());
            System.out.println("[Editor] build it first: cmake -B build && cmake --build build");
            return -1;
        }
    }
}
