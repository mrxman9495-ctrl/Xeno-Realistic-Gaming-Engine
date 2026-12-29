package com.xeno.realisticengine;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
import java.util.ArrayList;
import java.util.List;

/**
 * Minimal OBJ mesh importer for mobile prototype assets.
 * Supports v/vt/vn and polygon faces, triangulates fan faces, handles negative indices.
 * Output layout: position(3), uv(2), normal(3) = 8 floats per vertex.
 * This loader is an asset foundation; current showcase still draws procedural meshes.
 */
public final class ObjMeshLoader {
    private ObjMeshLoader() {}

    public static final class Mesh {
        public final FloatBuffer vertices;
        public final int vertexCount;
        public final boolean hasUv;
        public final boolean hasNormals;

        Mesh(float[] data, int count, boolean uv, boolean normals) {
            ByteBuffer bytes = ByteBuffer.allocateDirect(data.length * 4).order(ByteOrder.nativeOrder());
            vertices = bytes.asFloatBuffer();
            vertices.put(data).position(0);
            vertexCount = count;
            hasUv = uv;
            hasNormals = normals;
        }
    }

    public static Mesh load(InputStream input) throws IOException {
        List<float[]> positions = new ArrayList<>();
        List<float[]> uvs = new ArrayList<>();
        List<float[]> normals = new ArrayList<>();
        List<Float> out = new ArrayList<>();
        boolean hasUv = false, hasNormals = false;
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(input))) {
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] t = line.split("\\s+");
                if ("v".equals(t[0]) && t.length >= 4) {
                    positions.add(new float[]{parse(t[1]), parse(t[2]), parse(t[3])});
                } else if ("vt".equals(t[0]) && t.length >= 3) {
                    uvs.add(new float[]{parse(t[1]), parse(t[2])});
                } else if ("vn".equals(t[0]) && t.length >= 4) {
                    normals.add(new float[]{parse(t[1]), parse(t[2]), parse(t[3])});
                } else if ("f".equals(t[0]) && t.length >= 4) {
                    // Fan triangulation: polygon 0,1,2 then 0,2,3 etc.
                    for (int i = 1; i < t.length - 2; i++) {
                        hasUv |= hasUvIndex(t[1]); hasNormals |= hasNormalIndex(t[1]);\n                        appendVertex(t[1], positions, uvs, normals, out);
                        hasUv |= hasUvIndex(t[i + 1]); hasNormals |= hasNormalIndex(t[i + 1]);\n                        appendVertex(t[i + 1], positions, uvs, normals, out);
                        hasUv |= hasUvIndex(t[i + 2]); hasNormals |= hasNormalIndex(t[i + 2]);\n                        appendVertex(t[i + 2], positions, uvs, normals, out);
                    }
                }
            }
        }
        float[] data = new float[out.size()];
        for (int i = 0; i < data.length; i++) data[i] = out.get(i);
        return new Mesh(data, data.length / 8, hasUv, hasNormals);
    }

    private static void appendVertex(String token, List<float[]> p, List<float[]> uv,
                                     List<float[]> n, List<Float> out) throws IOException {
        String[] ids = token.split("/", -1);
        float[] pos = p.get(index(ids[0], p.size()));
        float[] tex = ids.length > 1 && !ids[1].isEmpty() ? uv.get(index(ids[1], uv.size())) : new float[]{0, 0};
        float[] norm = ids.length > 2 && !ids[2].isEmpty() ? n.get(index(ids[2], n.size())) : new float[]{0, 1, 0};
        for (float v : pos) out.add(v);
        out.add(tex[0]); out.add(1f - tex[1]);
        for (float v : norm) out.add(v);
    }

    private static boolean hasUvIndex(String token) { String[] ids=token.split("/",-1); return ids.length>1 && !ids[1].isEmpty(); }\n    private static boolean hasNormalIndex(String token) { String[] ids=token.split("/",-1); return ids.length>2 && !ids[2].isEmpty(); }\n\n    private static int index(String raw, int size) throws IOException {
        try {
            int i = Integer.parseInt(raw);
            int resolved = i > 0 ? i - 1 : size + i;
            if (resolved < 0 || resolved >= size) throw new IOException("OBJ index out of range: " + raw);
            return resolved;
        } catch (NumberFormatException e) {
            throw new IOException("Invalid OBJ index: " + raw, e);
        }
    }

    private static float parse(String s) throws IOException {
        try { return Float.parseFloat(s); }
        catch (NumberFormatException e) { throw new IOException("Invalid OBJ float: " + s, e); }
    }
}