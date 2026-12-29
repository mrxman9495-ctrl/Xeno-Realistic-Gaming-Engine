package com.xeno.realisticengine;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.opengl.GLES20;
import android.opengl.Matrix;
import java.io.IOException;
import java.nio.FloatBuffer;

/**
 * GLES2 OBJ material renderer with diffuse texture, tangent-space normal-map
 * sampling and a simple directional-light shadow factor.
 * Model buffers use ObjMeshLoader's position/UV/normal 8-float layout.
 * Call only on the GL render thread.
 */
public final class TextureMaterial {
    private final int program;
    private final int aPosition, aUv, aNormal;
    private final int uMvp, uModel, uDiffuse, uNormalMap, uHasDiffuse, uHasNormal;
    private final int uLightDir, uAmbient, uShadow;
    private int diffuseTexture, normalTexture;
    private boolean hasDiffuse, hasNormal;
    private final float[] mvp = new float[16];

    private static final String VERTEX =
        "attribute vec3 aPosition; attribute vec2 aUv; attribute vec3 aNormal;" +
        "uniform mat4 uMvp; uniform mat4 uModel;" +
        "varying vec2 vUv; varying vec3 vNormal; varying vec3 vPos;" +
        "void main(){ vec4 p=uModel*vec4(aPosition,1.0); vPos=p.xyz;" +
        "vNormal=mat3(uModel)*aNormal; vUv=aUv; gl_Position=uMvp*vec4(aPosition,1.0); }";
    private static final String FRAGMENT =
        "#extension GL_OES_standard_derivatives : enable\\nprecision mediump float; varying vec2 vUv; varying vec3 vNormal; varying vec3 vPos;" +
        "uniform sampler2D uDiffuse; uniform sampler2D uNormalMap;" +
        "uniform bool uHasDiffuse; uniform bool uHasNormal;" +
        "uniform vec3 uLightDir; uniform float uAmbient; uniform float uShadow;" +
        "void main(){ vec4 base=uHasDiffuse?texture2D(uDiffuse,vUv):vec4(0.72,0.72,0.72,1.0);" +
        "vec3 n=normalize(vNormal); if(uHasNormal){ vec3 mapN=texture2D(uNormalMap,vUv).xyz*2.0-1.0;" +
        "vec3 dp1=dFdx(vPos), dp2=dFdy(vPos); vec2 duv1=dFdx(vUv), duv2=dFdy(vUv);" +
        "vec3 t=normalize(dp1*duv2.y-dp2*duv1.y); vec3 b=normalize(-dp1*duv2.x+dp2*duv1.x);" +
        "n=normalize(mat3(t,b,n)*mapN); } float lam=max(dot(n,normalize(-uLightDir)),0.0);" +
        "float light=uAmbient+lam*uShadow; gl_FragColor=vec4(base.rgb*light,base.a); }";

    public TextureMaterial() {
        int vs=compile(GLES20.GL_VERTEX_SHADER,VERTEX), fs=compile(GLES20.GL_FRAGMENT_SHADER,FRAGMENT);
        program=GLES20.glCreateProgram(); GLES20.glAttachShader(program,vs); GLES20.glAttachShader(program,fs);
        GLES20.glBindAttribLocation(program,0,"aPosition"); GLES20.glBindAttribLocation(program,1,"aUv");
        GLES20.glBindAttribLocation(program,2,"aNormal"); GLES20.glLinkProgram(program);
        int[] status=new int[1]; GLES20.glGetProgramiv(program,GLES20.GL_LINK_STATUS,status,0);
        if(status[0]==0) throw new IllegalStateException("TextureMaterial shader link failed");
        aPosition=0; aUv=1; aNormal=2;
        uMvp=GLES20.glGetUniformLocation(program,"uMvp"); uModel=GLES20.glGetUniformLocation(program,"uModel");
        uDiffuse=GLES20.glGetUniformLocation(program,"uDiffuse"); uNormalMap=GLES20.glGetUniformLocation(program,"uNormalMap");
        uHasDiffuse=GLES20.glGetUniformLocation(program,"uHasDiffuse"); uHasNormal=GLES20.glGetUniformLocation(program,"uHasNormal");
        uLightDir=GLES20.glGetUniformLocation(program,"uLightDir"); uAmbient=GLES20.glGetUniformLocation(program,"uAmbient");
        uShadow=GLES20.glGetUniformLocation(program,"uShadow");
    }
    private static int compile(int type,String src){int s=GLES20.glCreateShader(type);GLES20.glShaderSource(s,src);GLES20.glCompileShader(s);int[] ok=new int[1];GLES20.glGetShaderiv(s,GLES20.GL_COMPILE_STATUS,ok,0);if(ok[0]==0)throw new IllegalStateException("Material shader compile failed: "+GLES20.glGetShaderInfoLog(s));return s;}
    public void loadTextures(Context context,String diffuseAsset,String normalAsset){
        diffuseTexture=loadTexture(context,diffuseAsset); hasDiffuse=diffuseTexture!=0;
        normalTexture=loadTexture(context,normalAsset); hasNormal=normalTexture!=0;
    }
    private int loadTexture(Context c,String name){
        if(name==null||name.isEmpty())return 0;
        Bitmap bitmap=null;try{bitmap=BitmapFactory.decodeStream(c.getAssets().open(name));}catch(IOException e){return 0;}
        if(bitmap==null)return 0;int[] ids=new int[1];GLES20.glGenTextures(1,ids,0);GLES20.glBindTexture(GLES20.GL_TEXTURE_2D,ids[0]);
        GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_MIN_FILTER,GLES20.GL_LINEAR_MIPMAP_LINEAR);
        GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_MAG_FILTER,GLES20.GL_LINEAR);
        GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_WRAP_S,GLES20.GL_REPEAT);
        GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_WRAP_T,GLES20.GL_REPEAT);
        android.opengl.GLUtils.texImage2D(GLES20.GL_TEXTURE_2D,0,bitmap,0);GLES20.glGenerateMipmap(GLES20.GL_TEXTURE_2D);bitmap.recycle();return ids[0];
    }
    public void draw(ObjMeshLoader.Mesh mesh,float[] projection,float[] view,float[] model){
        if(mesh==null||mesh.vertexCount==0)return;float[] pv=new float[16];Matrix.multiplyMM(pv,0,view,0,model,0);Matrix.multiplyMM(mvp,0,projection,0,pv,0);
        GLES20.glUseProgram(program);GLES20.glUniformMatrix4fv(uMvp,1,false,mvp,0);GLES20.glUniformMatrix4fv(uModel,1,false,model,0);
        GLES20.glUniform1i(uHasDiffuse,hasDiffuse?1:0);GLES20.glUniform1i(uHasNormal,hasNormal?1:0);
        GLES20.glUniform3f(uLightDir,-.45f,-1f,-.3f);GLES20.glUniform1f(uAmbient,.34f);GLES20.glUniform1f(uShadow,.66f);
        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);GLES20.glBindTexture(GLES20.GL_TEXTURE_2D,diffuseTexture);GLES20.glUniform1i(uDiffuse,0);
        GLES20.glActiveTexture(GLES20.GL_TEXTURE1);GLES20.glBindTexture(GLES20.GL_TEXTURE_2D,normalTexture);GLES20.glUniform1i(uNormalMap,1);
        FloatBuffer b=mesh.vertices;b.position(0);GLES20.glVertexAttribPointer(aPosition,3,GLES20.GL_FLOAT,false,32,b);GLES20.glEnableVertexAttribArray(aPosition);
        b.position(3);GLES20.glVertexAttribPointer(aUv,2,GLES20.GL_FLOAT,false,32,b);GLES20.glEnableVertexAttribArray(aUv);
        b.position(5);GLES20.glVertexAttribPointer(aNormal,3,GLES20.GL_FLOAT,false,32,b);GLES20.glEnableVertexAttribArray(aNormal);
        GLES20.glDrawArrays(GLES20.GL_TRIANGLES,0,mesh.vertexCount);
    }
}
