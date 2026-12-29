package com.xeno.realisticengine;

import android.content.Context;
import android.opengl.Filament;
import android.view.Choreographer;
import android.view.Surface;
import android.view.SurfaceView;

import com.google.android.filament.Camera;
import com.google.android.filament.Engine;
import com.google.android.filament.Renderer;
import com.google.android.filament.Scene;
import com.google.android.filament.Skybox;
import com.google.android.filament.SwapChain;
import com.google.android.filament.View;
import com.google.android.filament.Viewport;
import com.google.android.filament.android.UiHelper;
import com.google.android.filament.gltfio.AssetLoader;
import com.google.android.filament.gltfio.FilamentAsset;
import com.google.android.filament.gltfio.MaterialProvider;
import com.google.android.filament.gltfio.ResourceLoader;
import com.google.android.filament.gltfio.UbershaderProvider;
import com.google.android.filament.LightManager;
import com.google.android.filament.EntityManager;

import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;

/**
 * Filament-based PBR renderer surface for XENO Engine.
 * Loads packed GLB assets from Android assets/models/*.glb.
 * All Filament resources are created and destroyed on the UI/render callback thread.
 */
public final class FilamentEngineView extends SurfaceView implements UiHelper.RendererCallback, Choreographer.FrameCallback {
    private final UiHelper uiHelper;
    private Engine engine;
    private Renderer renderer;
    private Scene scene;
    private View filamentView;
    private Camera camera;
    private SwapChain swapChain;
    private Skybox skybox;
    private MaterialProvider materialProvider;
    private AssetLoader assetLoader;
    private ResourceLoader resourceLoader;
    private FilamentAsset loadedAsset;
    private long startNanos;
    private boolean ready;

    public FilamentEngineView(Context context) {
        super(context);
        Filament.init();
        setFocusable(true);
        uiHelper = new UiHelper(UiHelper.ContextErrorPolicy.DONT_CHECK);
        uiHelper.setRenderCallback(this);
        uiHelper.attachTo(this);
        setupEngine();
    }

    private void setupEngine() {
        engine = Engine.create();
        renderer = engine.createRenderer();
        scene = engine.createScene();
        filamentView = engine.createView();
        filamentView.setScene(scene);
        camera = engine.createCamera(EntityManager.get().create());
        filamentView.setCamera(camera);
        skybox = new Skybox.Builder().color(0.28f, 0.42f, 0.58f, 1.0f).build(engine);
        scene.setSkybox(skybox);

        int sun = EntityManager.get().create();
        new LightManager.Builder(LightManager.Type.SUN)
                .color(1.0f, 0.96f, 0.88f)
                .intensity(100000.0f)
                .direction(0.4f, -1.0f, -0.35f)
                .castShadows(true)
                .build(engine, sun);
        scene.addEntity(sun);

        materialProvider = new UbershaderProvider(engine);
        assetLoader = new AssetLoader(engine, materialProvider, EntityManager.get());
        resourceLoader = new ResourceLoader(engine, true);
        loadPackedGlb("models/city_demo.glb");
        startNanos = System.nanoTime();
        ready = true;
        Choreographer.getInstance().postFrameCallback(this);
    }

    /** Load a single self-contained GLB (embedded textures/materials). */
    public void loadPackedGlb(String assetPath) {
        try {
            ByteBuffer data;
            try (java.io.InputStream in = getContext().getAssets().open(assetPath)) {
                byte[] bytes = new byte[in.available()];
                int offset = 0, count;
                while (offset < bytes.length && (count = in.read(bytes, offset, bytes.length - offset)) > 0) offset += count;
                data = ByteBuffer.allocateDirect(offset).order(ByteOrder.nativeOrder());
                data.put(bytes, 0, offset).flip();
            }
            FilamentAsset next = assetLoader.createAsset(data);
            if (next == null) return;
            resourceLoader.loadResources(next);
            next.releaseSourceData();
            if (loadedAsset != null) {
                scene.removeEntities(loadedAsset.getEntities());
                assetLoader.destroyAsset(loadedAsset);
            }
            loadedAsset = next;
            scene.addEntities(next.getEntities());
        } catch (IOException | RuntimeException ignored) {
            // Keep the renderer running with a clear sky until the optional GLB is supplied.
        }
    }

    @Override public void onNativeWindowChanged(Surface surface) {
        if (swapChain != null) engine.destroySwapChain(swapChain);
        swapChain = engine.createSwapChain(surface);
    }

    @Override public void onDetachedFromSurface() {
        if (swapChain != null) {
            engine.destroySwapChain(swapChain);
            engine.flushAndWait();
            swapChain = null;
        }
    }

    @Override public void onResized(int width, int height) {
        if (height <= 0 || width <= 0) return;
        filamentView.setViewport(new Viewport(0, 0, width, height));
        camera.setProjection(45.0, (double) width / height, 0.1, 500.0, Camera.Fov.VERTICAL);
        camera.lookAt(18.0, 14.0, 24.0, 0.0, 2.0, 0.0);
    }

    @Override public void doFrame(long frameTimeNanos) {
        if (ready && swapChain != null && renderer.beginFrame(swapChain, frameTimeNanos)) {
            renderer.render(filamentView);
            renderer.endFrame();
        }
        Choreographer.getInstance().postFrameCallback(this);
    }

    public void pauseRendering() {\n        Choreographer.getInstance().removeFrameCallback(this);\n    }\n\n    public void resumeRendering() {\n        if (ready) Choreographer.getInstance().postFrameCallback(this);\n    }\n\n    public void shutdown() {
        ready = false;
        Choreographer.getInstance().removeFrameCallback(this);
        uiHelper.detach();
        if (loadedAsset != null) assetLoader.destroyAsset(loadedAsset);
        if (resourceLoader != null) resourceLoader.evictResourceData();
        if (assetLoader != null) assetLoader.destroy();
        if (materialProvider != null) materialProvider.destroyMaterials();
        if (engine != null) {
            engine.destroyRenderer(renderer);
            engine.destroyView(filamentView);
            engine.destroyScene(scene);
            engine.destroyCameraComponent(camera.getEntity());
            engine.destroySkybox(skybox);
            engine.destroy();
        }
    }
}
