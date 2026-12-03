package com.example.window;

import android.content.Context;
//opengl es related packages
import android.opengl.GLSurfaceView;
import javax.microedition.khronos.opengles.GL10;

import com.example.window.MyAttributes;

import javax.microedition.khronos.egl.EGLConfig;
import android.opengl.GLES32;
//events related packages
import android.view.MotionEvent; 
import android.view.GestureDetector;
import android.view.GestureDetector.OnGestureListener;
import android.view.GestureDetector.OnDoubleTapListener;
//packages for java native IO
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
//package for matrix manipulation
import android.opengl.Matrix;
//image texture
import android.graphics.BitmapFactory;
import android.graphics.Bitmap;
import android.opengl.GLUtils;
  
public class GLESView extends GLSurfaceView implements GLSurfaceView.Renderer, OnGestureListener, OnDoubleTapListener
{
    private Context context;
    //shader related variables
    private int shaderProgramObject = 0;
    private int vao_pyramid[] = new int[1];
    private int vbo_pyramid_position[] = new int[1];
    private int vbo_pyramid_texcoord[] = new int[1];
    private int vao_cube[] = new int[1];
    private int vbo_cube_position[] = new int[1];
    private int vbo_cube_texcoord[] = new int[1];
    private int mvpMatrixUniform = 0;
    private float perspectiveProjectionMatrix[] = new float[16];

    private float angleCube = 0.0f;
    private float anglePyramid = 0.0f;

    //Texture variable
    private int textureStone[] = new int[1];
    private int textureKundali[] = new int[1];
    private int textureSamplerUniform = 0;

    private GestureDetector gestureDetector;
    public GLESView(Context _context) {
        super(_context);
        context = _context; //convention/recommended, is not used anywhere
        //initialization of opengl es
        setEGLContextClientVersion(3); 
        setRenderer(this);
        setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);

        //get gesture detector
        gestureDetector = new GestureDetector(_context, this, null, false);
        //set this class as double tap listener
        gestureDetector.setOnDoubleTapListener(this);
    }

    //3 implemented methods of GLSurfaceView
    @Override
    public void onSurfaceCreated(GL10 gl, EGLConfig config) { 
        //same like initialize() in Windows
        //code
        int iResult = initialize(gl);
        if(iResult !=0) {
            System.out.println("AMC: initialize() failed!");
            System.exit(0);
        }
    }

    @Override
    public void onSurfaceChanged(GL10 gl, int width, int height) { 
        //same like resize() in windows
        //code
        resize(width, height);
    }

    @Override
    public void onDrawFrame(GL10 gl) { 
        //same like display() and update()
        //code
        display();
        update();
    }

    //implement one method from view
    @Override
    public boolean onTouchEvent(MotionEvent e) {
        //code
        if(!gestureDetector.onTouchEvent(e)) 
            super.onTouchEvent(e);
        return true;
    }
    
    //3 methods from on double tap listener
    @Override
    public boolean onDoubleTap(MotionEvent e) {
        //code
        return true;
    }
     @Override
    public boolean onDoubleTapEvent(MotionEvent e) {
        //code
        return true;
    }
     @Override
     public boolean onSingleTapConfirmed(MotionEvent e) {
        //code
        return true;
    }

    //6 methods from onGestureListener
     @Override
    public boolean onDown(MotionEvent e) {
        //code
        return true;
    }
     @Override
    public boolean onFling(MotionEvent e1, MotionEvent e2, float velocityX, float velocityY) {
        //code
        return true;
    }
     @Override
    public void onLongPress(MotionEvent e) {
        //code
    }
     @Override
    public boolean onScroll(MotionEvent e1, MotionEvent e2, float distanceX, float distanceY) {
        //code
        uninitialize();
        System.exit(0);
        return true;
    }
    @Override
    public void onShowPress(MotionEvent e) {
        //code
    }
    @Override
    public boolean onSingleTapUp(MotionEvent e) {
        //code
        return true;
    }

    //our custom opengl es methods
    private int initialize(GL10 gl) {
        //code
        printGLESInfo(gl);

        //VERTEX SHADER
        // *******************************************
        //320 because mobile supports 3.2 version and above
        final String vertexShaderSourceCode = String.format(
            "#version 320 es\n"+
            "in vec4 aPosition;\n"+
            "uniform mat4 uMVPMatrix;\n"+
            "in vec2 aTexCoord;\n" +
            "out vec2 out_texcoord;\n" +
            "void main(void)\n"+
            "{\n"+
            "gl_Position = uMVPMatrix*aPosition;\n"+
            "out_texcoord = aTexCoord;\n"+
            "}\n"
        );

        int vertexShaderObject = GLES32.glCreateShader(GLES32.GL_VERTEX_SHADER);

        GLES32.glShaderSource(vertexShaderObject, vertexShaderSourceCode);

        GLES32.glCompileShader(vertexShaderObject);

        //using these three variables for error checking
        int status[] = new int[1];
        int infoLogLength[] = new int[1];
        String szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(vertexShaderObject, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(vertexShaderObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(vertexShaderObject);
                System.out.println("AMC: Vertex shader compilation log = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************

        //FRAGMENT SHADER
        // *******************************************
        final String fragmentShaderSourceCode = String.format(
            "#version 320 es\n"+
            "precision highp float;\n"+
            "in vec2 out_texcoord;\n" +
            "uniform sampler2D uTextureSampler;\n"+
            "out vec4 FragColor;\n"+
            "void main(void) \n"+
            "{\n"+
            "FragColor = texture(uTextureSampler, out_texcoord);\n"+
            "}\n"
        );

        int fragmentShaderObject = GLES32.glCreateShader(GLES32.GL_FRAGMENT_SHADER);

        GLES32.glShaderSource(fragmentShaderObject, fragmentShaderSourceCode);

        GLES32.glCompileShader(fragmentShaderObject);

        //using these three variables for error checking
        status[0] = 0;
        infoLogLength[0] = 0;
        szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(fragmentShaderObject, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(fragmentShaderObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(fragmentShaderObject);
                System.out.println("AMC: Fragment shader compilation log = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************
        //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
        // *******************************************

        shaderProgramObject = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject, vertexShaderObject);
        GLES32.glAttachShader(shaderProgramObject, fragmentShaderObject);

        //bind shader attribute at a certain index in shader to same index in host program
        GLES32.glBindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
        GLES32.glLinkProgram(shaderProgramObject);
        int linkStatus[] = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject);
                System.out.println("AMC: shader program link log = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        //get the required uniform location from the shader
        mvpMatrixUniform = GLES32.glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
        textureSamplerUniform = GLES32.glGetUniformLocation(shaderProgramObject, "uTextureSampler");
        //provide vertex position, color, normal, texcoord...
        final float pyramid_position[] = new float[]{
            // front
            0.0f,  1.0f,  0.0f, // front-top
            -1.0f, -1.0f,  1.0f, // front-left
            1.0f, -1.0f,  1.0f, // front-right

            // right
            0.0f,  1.0f,  0.0f, // right-top
            1.0f, -1.0f,  1.0f, // right-left
            1.0f, -1.0f, -1.0f, // right-right

            // back
            0.0f,  1.0f,  0.0f, // back-top
            1.0f, -1.0f, -1.0f, // back-left
            -1.0f, -1.0f, -1.0f, // back-right

            // left
            0.0f,  1.0f,  0.0f, // left-top
            -1.0f, -1.0f, -1.0f, // left-left
            -1.0f, -1.0f,  1.0f, // left-right
        };
        final float pyramid_texcoord[] = new float[]{
            // front
            0.5f, 1.0f, // front-top
            0.0f, 0.0f, // front-left
            1.0f, 0.0f, // front-right

            // right
            0.5f, 1.0f, // right-top
            1.0f, 0.0f, // right-left
            0.0f, 0.0f, // right-right

            // back
            0.5f, 1.0f, // back-top
            0.0f, 0.0f, // back-left
            1.0f, 0.0f, // back-right

            // left
            0.5f, 1.0f, // left-top
            1.0f, 0.0f, // left-left
            0.0f, 0.0f, // left-right
        };
        final float cube_position[] = new float[]{
            // front
            1.0f,  1.0f,  1.0f, // top-right of front
            -1.0f,  1.0f,  1.0f, // top-left of front
            -1.0f, -1.0f,  1.0f, // bottom-left of front
            1.0f, -1.0f,  1.0f, // bottom-right of front

            // right
            1.0f,  1.0f, -1.0f, // top-right of right
            1.0f,  1.0f,  1.0f, // top-left of right
            1.0f, -1.0f,  1.0f, // bottom-left of right
            1.0f, -1.0f, -1.0f, // bottom-right of right

            // back
            1.0f,  1.0f, -1.0f, // top-right of back
            -1.0f,  1.0f, -1.0f, // top-left of back
            -1.0f, -1.0f, -1.0f, // bottom-left of back
            1.0f, -1.0f, -1.0f, // bottom-right of back

            // left
            -1.0f,  1.0f,  1.0f, // top-right of left
            -1.0f,  1.0f, -1.0f, // top-left of left
            -1.0f, -1.0f, -1.0f, // bottom-left of left
            -1.0f, -1.0f,  1.0f, // bottom-right of left

            // top
                1.0f,  1.0f, -1.0f, // top-right of top
            -1.0f,  1.0f, -1.0f, // top-left of top
            -1.0f,  1.0f,  1.0f, // bottom-left of top
                1.0f,  1.0f,  1.0f, // bottom-right of top

                // bottom
                1.0f, -1.0f,  1.0f, // top-right of bottom
                -1.0f, -1.0f,  1.0f, // top-left of bottom
                -1.0f, -1.0f, -1.0f, // bottom-left of bottom
                1.0f, -1.0f, -1.0f, // bottom-right of bottom
        };
        final float cube_texcoord[] = new float[]{
            // front
            1.0f, 1.0f, // top-right of front
            0.0f, 1.0f, // top-left of front
            0.0f, 0.0f, // bottom-left of front
            1.0f, 0.0f, // bottom-right of front

            // right
            1.0f, 1.0f, // top-right of right
            0.0f, 1.0f, // top-left of right
            0.0f, 0.0f, // bottom-left of right
            1.0f, 0.0f, // bottom-right of right

            // back
            1.0f, 1.0f, // top-right of back
            0.0f, 1.0f, // top-left of back
            0.0f, 0.0f, // bottom-left of back
            1.0f, 0.0f, // bottom-right of back

            // left
            1.0f, 1.0f, // top-right of left
            0.0f, 1.0f, // top-left of left
            0.0f, 0.0f, // bottom-left of left
            1.0f, 0.0f, // bottom-right of left

            // top
            1.0f, 1.0f, // top-right of top
            0.0f, 1.0f, // top-left of top
            0.0f, 0.0f, // bottom-left of top
            1.0f, 0.0f, // bottom-right of top

            // bottom
            1.0f, 1.0f, // top-right of bottom
            0.0f, 1.0f, // top-left of bottom
            0.0f, 0.0f, // bottom-left of bottom
            1.0f, 0.0f, // bottom-right of bottom
        };
        //pyramid
        //vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_pyramid, 0);
        GLES32.glBindVertexArray(vao_pyramid[0]);
        //position
        GLES32.glGenBuffers(1, vbo_pyramid_position, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_pyramid_position[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        java.nio.ByteBuffer byteBuffer = java.nio.ByteBuffer.allocateDirect(pyramid_position.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer pyramidPositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        pyramidPositionBuffer.put(pyramid_position);
        pyramidPositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, pyramid_position.length * 4, pyramidPositionBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        //texcoord
        GLES32.glGenBuffers(1, vbo_pyramid_texcoord, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_pyramid_texcoord[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        byteBuffer = java.nio.ByteBuffer.allocateDirect(pyramid_texcoord.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer pyramidTexCoordBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        pyramidTexCoordBuffer.put(pyramid_texcoord);
        pyramidTexCoordBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, pyramid_texcoord.length * 4, pyramidTexCoordBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_TEXCOORD);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);
        GLES32.glBindVertexArray(0);

        //cube 
        //vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_cube, 0);
        GLES32.glBindVertexArray(vao_cube[0]);
        //position
        GLES32.glGenBuffers(1, vbo_cube_position, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_cube_position[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        byteBuffer = java.nio.ByteBuffer.allocateDirect(cube_position.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer cubePositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        cubePositionBuffer.put(cube_position);
        cubePositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, cube_position.length * 4, cubePositionBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        //texcoord
        GLES32.glGenBuffers(1, vbo_cube_texcoord, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_cube_texcoord[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        byteBuffer = java.nio.ByteBuffer.allocateDirect(cube_texcoord.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer cubeTexCoordBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        cubeTexCoordBuffer.put(cube_texcoord);
        cubeTexCoordBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, cube_texcoord.length * 4, cubeTexCoordBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_TEXCOORD);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);
        GLES32.glBindVertexArray(0);
        // *******************************************

        //depth initialization
        GLES32.glClearDepthf(1.0f);
        GLES32.glEnable(GLES32.GL_DEPTH_TEST);
        GLES32.glDepthFunc(GLES32.GL_LEQUAL);

        //set the clear color
        GLES32.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        //load textures
        textureStone[0] = loadGLTexture(R.raw.stone);
        textureKundali[0] = loadGLTexture(R.raw.kundali);

        //enable culling
        GLES32.glEnable(GLES32.GL_CULL_FACE);

        Matrix.setIdentityM(perspectiveProjectionMatrix, 0);
        return 0;
    }

    private void printGLESInfo(GL10 gl) {
        //code
        String gles_vendor = gl.glGetString(GL10.GL_VENDOR);
        String gles_renderer = gl.glGetString(GL10.GL_RENDERER);
        String gles_version = gl.glGetString(GL10.GL_VERSION);

        System.out.println("AMC: "+ gles_vendor);
        System.out.println("AMC: "+ gles_renderer);
        System.out.println("AMC: "+ gles_version);
    }

    private int loadGLTexture (int imageFileResId) {
        //decide whether android should automatically scale your image or not
        BitmapFactory.Options options = new BitmapFactory.Options();
        options.inScaled = false;
        //create the bitmap of our image android compatible
        Bitmap bitmap = BitmapFactory.decodeResource(context.getResources(), imageFileResId, options);
        int tex[] = new int[1];
        GLES32.glGenTextures(1,tex,0);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, tex[0]);
        GLES32.glPixelStorei(GLES32.GL_UNPACK_ALIGNMENT, 1);
        //mipmapping functions
		GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D, GLES32.GL_TEXTURE_MAG_FILTER, GLES32.GL_LINEAR);
		GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D, GLES32.GL_TEXTURE_MIN_FILTER, GLES32.GL_LINEAR_MIPMAP_LINEAR);
		GLUtils.texImage2D(GLES32.GL_TEXTURE_2D, 0, bitmap, 0);
		GLES32.glGenerateMipmap(GLES32.GL_TEXTURE_2D);

		GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, 0);

        return tex[0];
    }

    private void resize(int width, int height) {
        //code
        if(height<=0) {
            height = 1;
        }
        GLES32.glViewport(0, 0, width, height);

        //perspective projection, glMatrixMode
        Matrix.perspectiveM(perspectiveProjectionMatrix, 0, 45.0f, (float)width / (float)height, 0.1f, 100.0f);
    }

    private void display() {
        //code
        GLES32.glClear(GLES32.GL_COLOR_BUFFER_BIT | GLES32.GL_DEPTH_BUFFER_BIT);

        //use shader program object
        GLES32.glUseProgram(shaderProgramObject);

        //cube
        //transformations
        //analogous to glLoadIdentity() in display for model view matrix
        float modelViewMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewMatrix, 0);
        float translationMatrix[] = new float[16];
        Matrix.setIdentityM(translationMatrix, 0);
        float rotationMatrix1[] = new float[16];
        Matrix.setIdentityM(rotationMatrix1, 0);
        float rotationMatrix2[] = new float[16];
        Matrix.setIdentityM(rotationMatrix2, 0);
        float rotationMatrix3[] = new float[16];
        Matrix.setIdentityM(rotationMatrix3, 0);

        Matrix.translateM(translationMatrix, 0, -1.5f, 0.0f, -6.0f);
        Matrix.setRotateM(rotationMatrix1, 0, angleCube, 1.0f, 0.0f, 0.0f);
        Matrix.setRotateM(rotationMatrix2, 0, angleCube, 0.0f, 1.0f, 0.0f);
        Matrix.setRotateM(rotationMatrix3, 0, angleCube, 0.0f, 0.0f, 1.0f);
        Matrix.multiplyMM(modelViewMatrix, 0, translationMatrix, 0, rotationMatrix1, 0);
        Matrix.multiplyMM(modelViewMatrix, 0, modelViewMatrix, 0, rotationMatrix2, 0);
        Matrix.multiplyMM(modelViewMatrix, 0, modelViewMatrix, 0, rotationMatrix3, 0);
        float modelViewProjectionMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);

        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        //send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform, 1, false, modelViewProjectionMatrix, 0);
        // bind the texture
        GLES32.glActiveTexture(GLES32.GL_TEXTURE0);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, textureKundali[0]);
        GLES32.glUniform1i(textureSamplerUniform, 0);
        //bind with vao_cube
        GLES32.glBindVertexArray(vao_cube[0]);
        //draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 0, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 4, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 8, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 12, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 16, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 20, 4);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, 0);
        //unbind with vao_pyramid
        GLES32.glBindVertexArray(0);

        //pyramid
        Matrix.setIdentityM(translationMatrix, 0);
        Matrix.translateM(translationMatrix, 0, 1.5f, 0.0f, -6.0f);
        Matrix.setIdentityM(rotationMatrix1, 0);
        Matrix.setRotateM(rotationMatrix1, 0, anglePyramid, 0.0f, 1.0f, 0.0f);
        Matrix.multiplyMM(modelViewMatrix, 0, translationMatrix, 0, rotationMatrix1, 0);
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);

        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        //send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform, 1, false, modelViewProjectionMatrix, 0);
        // bind the texture
        GLES32.glActiveTexture(GLES32.GL_TEXTURE1);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, textureStone[0]);
        GLES32.glUniform1i(textureSamplerUniform, 1);
        //bind with vao_cube
        GLES32.glBindVertexArray(vao_pyramid[0]);
        //draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLES, 0, 12);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, 0);
        //unbind with vao_pyramid
        GLES32.glBindVertexArray(0);
        //un-use shader program object
        GLES32.glUseProgram(0);

        requestRender(); //same as swapbuffer
    }

    private void update() {
        //code
        angleCube += 1.0f;
        if (angleCube >= 360.0f)
        {
            angleCube -= 360.0f;
        }
        anglePyramid += 1.0f;
        if (anglePyramid >= 360.0f)
        {
            anglePyramid -= 360.0f;
        }
    }

    private void uninitialize() {
        //code
        //texture cleanup
        if (textureStone[0] > 0) {
            GLES32.glDeleteTextures(1, textureStone, 0);
            textureStone[0] = 0;
        }
        //texture cleanup
        if (textureKundali[0] > 0) {
            GLES32.glDeleteTextures(1, textureKundali, 0);
            textureKundali[0] = 0;
        }
        // free vbo of texcoord
        if (vbo_cube_texcoord[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_cube_texcoord, 0);
            vbo_cube_texcoord[0] = 0;
        }
        //free vbo of position
        if (vbo_cube_position[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_cube_position, 0);
            vbo_cube_position[0] = 0;
        }
        //free vao_cube
        if (vao_cube[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_cube, 0);
            vao_cube[0] = 0;
        }
        // free vbo of texcoord
        if (vbo_pyramid_texcoord[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_pyramid_texcoord, 0);
            vbo_pyramid_texcoord[0] = 0;
        }
        //free vbo of position
        if (vbo_pyramid_position[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_pyramid_position, 0);
            vbo_pyramid_position[0] = 0;
        }
        //free vao_pyramid
        if (vao_pyramid[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_pyramid, 0);
            vao_pyramid[0] = 0;
        }

        // delete/detach shader objects and delete shader program object
        if (shaderProgramObject > 0) {
            int shaderCount[] = new int[1];
			int shaderNumber[] = new int[1];
			GLES32.glUseProgram(shaderProgramObject);
			//get the number of attached shaders
			GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
			for(int i = 0; i < shaderCount[0]; i++){
				shaderNumber[0] = 0;
				//get the shader at index 'i'
				GLES32.glGetAttachedShaders(shaderProgramObject, shaderCount[0], null, 0, shaderNumber, 0);
				//detach the shader
				GLES32.glDetachShader(shaderProgramObject, shaderNumber[0]);
				//delete the shader
				GLES32.glDeleteShader(shaderNumber[0]);
				shaderNumber[0] = 0;
			}
			GLES32.glUseProgram(0);
			//delete the program object
			GLES32.glDeleteProgram(shaderProgramObject);
			shaderProgramObject = 0;

            // GLES32.glUseProgram(shaderProgramObject);
            // int retVal[] = new int[1];
            // GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_ATTACHED_SHADERS, retVal, 0);
            // int numShaders = retVal[0];
            // if (numShaders > 0) {
            //     int shaderObjects[] = new int[numShaders];
            //     GLES32.glGetAttachedShaders(shaderProgramObject, numShaders, null, 0, shaderObjects, 0);
            //      for (int i = 0; i < numShaders; i++) {
            //         GLES32.glDetachShader(shaderProgramObject, shaderObjects[i]);
            //         GLES32.glDeleteShader(shaderObjects[i]);
            //         shaderObjects[i] = 0;
            //     }
            // }
            // GLES32.glUseProgram(0);
            // GLES32.glDeleteProgram(shaderProgramObject);
            // shaderProgramObject = 0;
        }
    }
}