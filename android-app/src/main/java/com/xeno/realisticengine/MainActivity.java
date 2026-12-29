package com.xeno.realisticengine;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.os.SystemClock;
import android.view.MotionEvent;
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

/** XENO Android 3D scene showcase: procedural low-poly terrain, city blocks,
 * a stylized vehicle and humanoid, GLES2 depth testing, perspective and orbit touch. */
public final class MainActivity extends Activity {
  private EngineView view;
  @Override public void onCreate(Bundle b) {
    super.onCreate(b); getWindow().getDecorView().setSystemUiVisibility(5894|1024|512);
    FrameLayout root=new FrameLayout(this); view=new EngineView(this); root.addView(view);
    TextView hud=new TextView(this); hud.setText("XENO REALISTIC ENGINE  |  ANDROID GPU DEMO\n3D TERRAIN • CITY • CAR • CHARACTER • DRAG TO ORBIT");
    hud.setTextColor(Color.rgb(70,220,255)); hud.setTextSize(13); hud.setPadding(24,18,24,18); hud.setBackgroundColor(0xAA061018);
    root.addView(hud,new FrameLayout.LayoutParams(-2,-2,Gravity.TOP|Gravity.LEFT)); setContentView(root);
  }
  @Override protected void onPause(){super.onPause();view.onPause();}
  @Override protected void onResume(){super.onResume();view.onResume();}
  static class EngineView extends GLSurfaceView {
    DemoRenderer renderer; float dx,dy;
    EngineView(Activity a){super(a);setEGLContextClientVersion(2);renderer=new DemoRenderer(a);setRenderer(renderer);setRenderMode(RENDERMODE_CONTINUOUSLY);}
    public boolean onTouchEvent(MotionEvent e){if(e.getAction()==0){dx=e.getX();dy=e.getY();return true;}if(e.getAction()==2){renderer.yaw+=(e.getX()-dx)*.45f;renderer.pitch+=(e.getY()-dy)*.3f;renderer.pitch=Math.max(-65,Math.min(65,renderer.pitch));dx=e.getX();dy=e.getY();return true;}return true;}
  }
  static class DemoRenderer implements Renderer {
    final android.content.Context context;
    DemoRenderer(android.content.Context context){this.context=context;}
    float yaw=28,pitch=18; int program,pos,color,uMvp,uTint; FloatBuffer cube,sphere; TextureMaterial material; ObjMeshLoader.Mesh carMesh,girlMeshA,girlMeshB;
    float[] projection=new float[16],camera=new float[16],world=new float[16],model=new float[16],tmp=new float[16],mvp=new float[16];
    final String vs="attribute vec3 aPos; attribute vec3 aColor; uniform mat4 uMVP; uniform vec3 uTint; varying vec3 vColor; varying float vLight; void main(){gl_Position=uMVP*vec4(aPos,1.0);vColor=aColor*uTint;vLight=0.42+0.58*max(0.0,normalize(aPos+vec3(0.2,1.0,0.2)).y);}";
    final String fs="precision mediump float; varying vec3 vColor; varying float vLight; void main(){gl_FragColor=vec4(vColor*vLight,1.0);}";
    public void onSurfaceCreated(GL10 g,EGLConfig c){GLES20.glClearColor(.48f,.68f,.83f,1);GLES20.glEnable(GLES20.GL_DEPTH_TEST);GLES20.glEnable(GLES20.GL_CULL_FACE);GLES20.glCullFace(GLES20.GL_BACK);program=link(vs,fs);pos=GLES20.glGetAttribLocation(program,"aPos");color=GLES20.glGetAttribLocation(program,"aColor");uMvp=GLES20.glGetUniformLocation(program,"uMVP");uTint=GLES20.glGetUniformLocation(program,"uTint");cube=makeCube();sphere=makeSphere(16,12);material=new TextureMaterial();material.loadTextures(context,"models/car_albedo.png","models/car_normal.png");try{carMesh=ObjMeshLoader.load(context.getAssets().open("models/car.obj"));}catch(java.io.IOException ignored){}try{girlMeshA=ObjMeshLoader.load(getContext().getAssets().open("models/girl_a.obj"));}catch(java.io.IOException ignored){}try{girlMeshB=ObjMeshLoader.load(getContext().getAssets().open("models/girl_b.obj"));}catch(java.io.IOException ignored){}}
    FloatBuffer makeCube(){float[][] p={{-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1},{1,-1,-1},{-1,-1,-1},{-1,1,-1},{1,1,-1}};int[][] faces={{0,1,2,3},{4,5,6,7},{5,0,3,6},{1,4,7,2},{3,2,7,6},{5,4,1,0}};float[][] shade={{1,.98f,.96f},{.72f,.74f,.78f},{.82f,.84f,.86f},{.66f,.69f,.73f},{.9f,.92f,.95f},{.58f,.6f,.64f}};float[] out=new float[36*6];int k=0;for(int f=0;f<6;f++){int[] q=faces[f];int[] tri={q[0],q[1],q[2],q[0],q[2],q[3]};for(int id:tri){for(int j=0;j<3;j++)out[k++]=p[id][j];for(int j=0;j<3;j++)out[k++]=shade[f][j];}}FloatBuffer b=ByteBuffer.allocateDirect(out.length*4).order(ByteOrder.nativeOrder()).asFloatBuffer();b.put(out).position(0);return b;}
    FloatBuffer makeSphere(int slices,int stacks){java.util.ArrayList<Float> a=new java.util.ArrayList<>();for(int y=0;y<stacks;y++){float v0=(float)Math.PI*y/stacks,v1=(float)Math.PI*(y+1)/stacks;for(int x=0;x<slices;x++){float u0=(float)(2*Math.PI*x/slices),u1=(float)(2*Math.PI*(x+1)/slices);float[][] p={{(float)(Math.sin(v0)*Math.cos(u0)),(float)Math.cos(v0),(float)(Math.sin(v0)*Math.sin(u0))},{(float)(Math.sin(v1)*Math.cos(u0)),(float)Math.cos(v1),(float)(Math.sin(v1)*Math.sin(u0))},{(float)(Math.sin(v1)*Math.cos(u1)),(float)Math.cos(v1),(float)(Math.sin(v1)*Math.sin(u1))},{(float)(Math.sin(v0)*Math.cos(u1)),(float)Math.cos(v0),(float)(Math.sin(v0)*Math.sin(u1))}};int[] t={0,1,2,0,2,3};for(int id:t){for(int k=0;k<3;k++)a.add(p[id][k]);a.add(1f);a.add(1f);a.add(1f);}}}float[] out=new float[a.size()];for(int i=0;i<out.length;i++)out[i]=a.get(i);FloatBuffer b=ByteBuffer.allocateDirect(out.length*4).order(ByteOrder.nativeOrder()).asFloatBuffer();b.put(out).position(0);return b;}
    int link(String v,String f){int a=GLES20.glCreateShader(GLES20.GL_VERTEX_SHADER);GLES20.glShaderSource(a,v);GLES20.glCompileShader(a);int b=GLES20.glCreateShader(GLES20.GL_FRAGMENT_SHADER);GLES20.glShaderSource(b,f);GLES20.glCompileShader(b);int p=GLES20.glCreateProgram();GLES20.glAttachShader(p,a);GLES20.glAttachShader(p,b);GLES20.glBindAttribLocation(p,0,"aPos");GLES20.glBindAttribLocation(p,1,"aColor");GLES20.glLinkProgram(p);return p;}
    public void onSurfaceChanged(GL10 g,int w,int h){GLES20.glViewport(0,0,w,h);android.opengl.Matrix.perspectiveM(projection,0,55,(float)w/Math.max(1,h),.1f,180);}
    void box(float x,float y,float z,float sx,float sy,float sz,float r,float gr,float b){android.opengl.Matrix.setIdentityM(model,0);android.opengl.Matrix.translateM(model,0,x,y,z);android.opengl.Matrix.scaleM(model,0,sx,sy,sz);android.opengl.Matrix.multiplyMM(tmp,0,world,0,model,0);android.opengl.Matrix.multiplyMM(mvp,0,camera,0,tmp,0);android.opengl.Matrix.multiplyMM(tmp,0,projection,0,mvp,0);GLES20.glUniformMatrix4fv(uMvp,1,false,tmp,0);GLES20.glUniform3f(uTint,r,gr,b);cube.position(0);GLES20.glVertexAttribPointer(pos,3,GLES20.GL_FLOAT,false,24,cube);GLES20.glEnableVertexAttribArray(pos);cube.position(3);GLES20.glVertexAttribPointer(color,3,GLES20.GL_FLOAT,false,24,cube);GLES20.glEnableVertexAttribArray(color);GLES20.glDrawArrays(GLES20.GL_TRIANGLES,0,36);}
    void ellipsoid(float x,float y,float z,float sx,float sy,float sz,float r,float gr,float b){android.opengl.Matrix.setIdentityM(model,0);android.opengl.Matrix.translateM(model,0,x,y,z);android.opengl.Matrix.scaleM(model,0,sx,sy,sz);android.opengl.Matrix.multiplyMM(tmp,0,world,0,model,0);android.opengl.Matrix.multiplyMM(mvp,0,camera,0,tmp,0);android.opengl.Matrix.multiplyMM(tmp,0,projection,0,mvp,0);GLES20.glUniformMatrix4fv(uMvp,1,false,tmp,0);GLES20.glUniform3f(uTint,r,gr,b);sphere.position(0);GLES20.glVertexAttribPointer(pos,3,GLES20.GL_FLOAT,false,24,sphere);GLES20.glEnableVertexAttribArray(pos);sphere.position(3);GLES20.glVertexAttribPointer(color,3,GLES20.GL_FLOAT,false,24,sphere);GLES20.glEnableVertexAttribArray(color);GLES20.glDrawArrays(GLES20.GL_TRIANGLES,0,sphere.limit()/6);}
    void car(float x,float z){box(x,.42f,z,1.25f,.32f,.58f,.08f,.22f,.82f);box(x,.82f,z-.08f,.67f,.34f,.48f,.12f,.62f,.94f);box(x,.88f,z-.08f,.52f,.23f,.4f,.45f,.78f,.94f);for(int s=-1;s<=1;s+=2){box(x-1.02f,.24f,z+s*.43f,.2f,.25f,.2f,.06f,.06f,.08f);box(x+1.02f,.24f,z+s*.43f,.2f,.25f,.2f,.06f,.06f,.08f);}}
    void femaleCharacter(float x,float z,float outfitR,float outfitG,float outfitB,float hairR,float hairG,float hairB,float phase){
      // Animated stylized proxy: subtle idle sway and alternating step pose.
      float sway=(float)Math.sin(phase)*.045f, step=(float)Math.sin(phase*1.7f)*.07f;
      float cx=x+sway;
      ellipsoid(cx,.98f,z,.24f,.46f,.19f,outfitR,outfitG,outfitB);
      ellipsoid(cx,1.62f,z,.19f,.22f,.18f,.78f,.60f,.43f);
      ellipsoid(cx,1.79f,z-.02f,.23f,.16f,.22f,hairR,hairG,hairB);
      box(cx,.58f,z,.30f,.24f,.24f,outfitR,outfitG,outfitB);
      box(cx-.32f,1.02f,z+step,.10f,.40f,.11f,.78f,.60f,.43f); box(cx+.32f,1.02f,z-step,.10f,.40f,.11f,.78f,.60f,.43f);
      box(cx-.12f,.25f,z+step,.10f,.30f,.12f,.18f,.16f,.20f); box(cx+.12f,.25f,z-step,.10f,.30f,.12f,.18f,.16f,.20f);
      box(cx-.12f,.06f,z+step+.04f,.14f,.06f,.20f,.08f,.08f,.10f); box(cx+.12f,.06f,z-step+.04f,.14f,.06f,.20f,.08f,.08f,.10f);
      ellipsoid(cx-.20f,1.58f,z-.02f,.08f,.22f,.20f,hairR,hairG,hairB); ellipsoid(cx+.20f,1.58f,z-.02f,.08f,.22f,.20f,hairR,hairG,hairB);
    }
    void drawImportedMeshes(){android.opengl.Matrix.setIdentityM(model,0);if(carMesh!=null){android.opengl.Matrix.translateM(model,0,-.2f,.15f,3.5f);android.opengl.Matrix.scaleM(model,0,1.2f,1.2f,1.2f);material.draw(carMesh,projection,camera,model);}android.opengl.Matrix.setIdentityM(model,0);if(girlMeshA!=null){android.opengl.Matrix.translateM(model,0,3.8f,0,2.6f);material.draw(girlMeshA,projection,camera,model);}android.opengl.Matrix.setIdentityM(model,0);if(girlMeshB!=null){android.opengl.Matrix.translateM(model,0,4.8f,0,2.6f);material.draw(girlMeshB,projection,camera,model);}}
    public void onDrawFrame(GL10 g){GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT|GLES20.GL_DEPTH_BUFFER_BIT);android.opengl.Matrix.setLookAtM(camera,0,0,5.5f,13,0,0,0,0,1,0);android.opengl.Matrix.setIdentityM(world,0);android.opengl.Matrix.rotateM(world,0,yaw,0,1,0);android.opengl.Matrix.rotateM(world,0,pitch,1,0,0);GLES20.glUseProgram(program);
      // terrain base, road, sidewalks and road markings
      box(0,-.18f,0,18,.18f,18,.22f,.42f,.2f);box(0,.015f,0,2.4f,.025f,18,.16f,.17f,.19f);box(-2.65f,.04f,0,.18f,.035f,18,.68f,.68f,.62f);box(2.65f,.04f,0,.18f,.035f,18,.68f,.68f,.62f);
      for(int z=-15;z<=15;z+=4)box(0,.07f,z,.055f,.025f,1.1f,.92f,.82f,.35f);
      // city buildings with colored facades
      for(int i=0;i<6;i++){float z=-13+i*5;box(-5.4f,1.4f,z,1.8f,1.4f,1.8f,.58f,.62f,.68f);box(5.4f,2.0f,z,1.7f,2.0f,1.8f,.72f,.66f,.55f);for(int w=-1;w<=1;w++)for(int h=0;h<2;h++){box(-5.4f+w*.85f,1.3f+h*1.1f,z+1.82f,.25f,.32f,.04f,.22f,.62f,.78f);box(5.4f+w*.8f,1.6f+h*1.2f,z+1.82f,.25f,.35f,.04f,.22f,.62f,.78f);}}
      // park trees
      for(int z=-10;z<=10;z+=5){box(-9,.65f,z,.18f,.65f,.18f,.34f,.2f,.1f);box(-9,1.55f,z,.8f,.85f,.8f,.12f,.48f,.2f);box(9,.65f,z,.18f,.65f,.18f,.34f,.2f,.1f);box(9,1.55f,z,.8f,.85f,.8f,.12f,.48f,.2f);}
      // stylized sports car and standing player character
      if(carMesh==null)car(-.2f,3.5f);drawImportedMeshes();float anim=(float)(SystemClock.uptimeMillis()*.0012);if(girlMeshA==null)femaleCharacter(3.8f,2.6f,.85f,.25f,.45f,.12f,.08f,.06f,anim);if(girlMeshB==null)femaleCharacter(4.8f,2.6f,.20f,.55f,.85f,.30f,.18f,.10f,anim+1.4f);
    }
  }
}
