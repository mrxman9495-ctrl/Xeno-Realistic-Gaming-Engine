package com.xeno.realisticengine;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.FrameLayout;
import android.widget.TextView;

/** XENO Engine entry screen powered by Filament's real-time PBR renderer. */
public final class MainActivity extends Activity {
    private FilamentEngineView engineView;
    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().getDecorView().setSystemUiVisibility(5894 | 1024 | 512);
        FrameLayout root = new FrameLayout(this);
        engineView = new FilamentEngineView(this);
        root.addView(engineView, new FrameLayout.LayoutParams(-1, -1));
        TextView hud = new TextView(this);
        hud.setText("XENO REALISTIC ENGINE  |  FILAMENT PBR\nGLB • PHYSICALLY BASED MATERIALS • SUN LIGHT • SHADOW READY");
        hud.setTextColor(Color.rgb(70, 220, 255)); hud.setTextSize(12);
        hud.setPadding(22, 16, 22, 16); hud.setBackgroundColor(0xAA061018);
        root.addView(hud, new FrameLayout.LayoutParams(-2, -2, Gravity.TOP | Gravity.LEFT));
        setContentView(root);
    }
    @Override protected void onPause() { if (engineView != null) engineView.pauseRendering(); super.onPause(); }
    @Override protected void onResume() { super.onResume(); if (engineView != null) engineView.resumeRendering(); }
    @Override protected void onDestroy() { if (engineView != null) engineView.shutdown(); super.onDestroy(); }
}
