package com.xeno.realisticengine;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.TextView;
import android.graphics.Color;
import android.view.Gravity;
import android.opengl.GLES20;
import android.opengl.GLSurfaceView.Renderer;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public final class MainActivity extends Activity {
  private EngineView view;
  @Override public void onCreate(Bundle b) { super.onCreate(b); getWindow().getDecorView().setSystemUiVisibility(5894|1024|512); FrameLayout root=new FrameLayout(this); view=new EngineView(this); root.addView(view); TextView hud=new TextView(this); hud.setText("XENO REALISTIC ENGINE  |  GLES 2.0\nDRAG TO ROTATE  •  ANDROID PLAYABLE DEMO"); hud.setTextColor(Color.rgb(70,220,255)); hud.setTextSize(13); hud.setPadding(24,18,24,18); hud.setBackgroundColor(0x99061018); FrameLayout.LayoutParams p=new FrameLayout.LayoutParams(-2,-2,Gravity.TOP|Gravity.LEFT); root.addView(hud,p); setContentView(root); }
  @Override protected void onPause(){super.onPause();view.onPause();} @Override protected void onResume(){super.onResume();view.onResume();}
  static class EngineView extends GLSurfaceView { DemoRenderer renderer; float downX,downY; EngineView(Activity a){super(a);setEGLContextClientVersion(2);renderer=new DemoRenderer();setRenderer(renderer);setRenderMode(RENDERMODE_CONTINUOUSLY);} public boolean onTouchEvent(MotionEvent e){if(e.getAction()==0){downX=e.getX();downY=e.getY();return true;}if(e.getAction()==2){renderer.yaw+=(e.getX()-downX)*.5f;renderer.pitch+=(e.getY()-downY)*.35f;renderer.pitch=Math.max(-75,Math.min(75,renderer.pitch));downX=e.getX();downY=e.getY();return true;}return true;}}
  static class DemoRenderer implements Renderer {
    float yaw=25,pitch=15; int program; FloatBuffer vertices; int pos,color; float[] projection=new float[16],view=new float[16],model=new float[16],mvp=new float[16];
    final String vs="attribute vec3 aPos; attribute vec3 aColor; uniform mat4 uMVP; varying vec3 vColor; void main(){gl_Position=uMVP*vec4(aPos,1.0);vColor=aColor;}";
    final String fs="precision mediump float; varying vec3 vColor; void main(){float l=0.35+0.65*max(0.0,dot(normalize(vec3(0.4,0.8,0.6)),vec3(0.0,0.0,1.0)));gl_FragColor=vec4(vColor*l,1.0);}";
    public void onSurfaceCreated(GL10 g,EGLConfig c){GLES20.glClearColor(.025f,.045f,.075f,1);GLES20.glEnable(GLES20.GL_DEPTH_TEST);program=link(vs,fs);pos=GLES20.glGetAttribLocation(program,"aPos");color=GLES20.glGetAttribLocation(program,"aColor");float[] v={-1,-1,-1, .1,.5,.9, 1,-1,-1,.1,.5,.9, 1,1,-1,.1,.5,.9, -1,1,-1,.1,.5,.9, -1,-1,1,.2,.9,.8, 1,-1,1,.2,.9,.8, 1,1,1,.2,.9,.8, -1,1,1,.2,.9,.8};vertices=ByteBuffer.allocateDirect(v.length*4).order(ByteOrder.nativeOrder()).asFloatBuffer();vertices.put(v).position(0);}
    int link(String v,String f){int a=GLES20.glCreateShader(35633);GLES20.glShaderSource(a,v);GLES20.glCompileShader(a);int b=GLES20.glCreateShader(35632);GLES20.glShaderSource(b,f);GLES20.glCompileShader(b);int p=GLES20.glCreateProgram();GLES20.glAttachShader(p,a);GLES20.glAttachShader(p,b);GLES20.glBindAttribLocation(p,0,"aPos");GLES20.glBindAttribLocation(p,1,"aColor");GLES20.glLinkProgram(p);return p;}
    public void onSurfaceChanged(GL10 g,int w,int h){GLES20.glViewport(0,0,w,h);float r=(float)w/h;android.opengl.Matrix.perspectiveM(projection,0,60,r,.1f,100);}
    public void onDrawFrame(GL10 g){GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT|GLES20.GL_DEPTH_BUFFER_BIT);android.opengl.Matrix.setLookAtM(view,0,0,1.8f,5,0,0,0,0,1,0);android.opengl.Matrix.setIdentityM(model,0);android.opengl.Matrix.rotateM(model,0,yaw,0,1,0);android.opengl.Matrix.rotateM(model,0,pitch,1,0,0);android.opengl.Matrix.multiplyMM(mvp,0,view,0,model,0);float[] finalM=new float[16];android.opengl.Matrix.multiplyMM(finalM,0,projection,0,mvp,0);GLES20.glUseProgram(program);GLES20.glUniformMatrix4fv(GLES20.glGetUniformLocation(program,"uMVP"),1,false,finalM,0);vertices.position(0);GLES20.glVertexAttribPointer(pos,3,GLES20.GL_FLOAT,false,24,vertices);GLES20.glEnableVertexAttribArray(pos);vertices.position(3);GLES20.glVertexAttribPointer(color,3,GLES20.GL_FLOAT,false,24,vertices);GLES20.glEnableVertexAttribArray(color);int[] idx={0,1,2,0,2,3,4,6,5,4,7,6,0,4,5,0,5,1,3,2,6,3,6,7,1,5,6,1,6,2,0,3,7,0,7,4};ByteBuffer ib=ByteBuffer.allocateDirect(idx.length*2).order(ByteOrder.nativeOrder());java.nio.ShortBuffer sb=ib.asShortBuffer();for(int i:idx)sb.put((short)i);sb.position(0);GLES20.glDrawElements(GLES20.GL_TRIANGLES,idx.length,GLES20.GL_UNSIGNED_SHORT,sb);}
  }
}
