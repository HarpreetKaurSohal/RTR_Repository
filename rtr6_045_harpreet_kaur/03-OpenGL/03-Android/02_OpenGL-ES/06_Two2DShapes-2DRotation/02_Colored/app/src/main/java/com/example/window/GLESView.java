package com.example.window;

import android.content.Context;
//opengl es related packages
import android.opengl.GLSurfaceView;
import javax.microedition.khronos.opengles.GL10;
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

public class GLESView extends GLSurfaceView implements GLSurfaceView.Renderer, OnGestureListener, OnDoubleTapListener {
    private Context context;
    // shader related variables
    private int shaderProgramObject = 0;
    private int vao_triangle[] = new int[1];
    private int vao_rectangle[] = new int[1];
    private int vbo_position_triangle[] = new int[1];
    private int vbo_position_rectangle[] = new int[1];
    private int vbo_color_triangle[] = new int[1];
    private int vbo_color_rectangle[] = new int[1];
    private int mvpMatrixUniform = 0;
    private float perspectiveProjectionMatrix[] = new float[16];

    private float angleTriangle = 0.0f;
    private float angleRectangle = 0.0f;

    private GestureDetector gestureDetector;

    public GLESView(Context _context) {
        super(_context);
        context = _context; // convention/recommended, is not used anywhere
        // initialization of opengl es
        setEGLContextClientVersion(3);
        setRenderer(this);
        setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);

        // get gesture detector
        gestureDetector = new GestureDetector(_context, this, null, false);
        // set this class as double tap listener
        gestureDetector.setOnDoubleTapListener(this);
    }

    // 3 implemented methods of GLSurfaceView
    @Override
    public void onSurfaceCreated(GL10 gl, EGLConfig config) {
        // same like initialize() in Windows
        // code
        int iResult = initialize(gl);
        if (iResult != 0) {
            System.out.println("AMC: initialize() failed!");
            System.exit(0);
        }
    }

    @Override
    public void onSurfaceChanged(GL10 gl, int width, int height) {
        // same like resize() in windows
        // code
        resize(width, height);
    }

    @Override
    public void onDrawFrame(GL10 gl) {
        // same like display() and update()
        // code
        display();
        update();
    }

    // implement one method from view
    @Override
    public boolean onTouchEvent(MotionEvent e) {
        // code
        if (!gestureDetector.onTouchEvent(e))
            super.onTouchEvent(e);
        return true;
    }

    // 3 methods from on double tap listener
    @Override
    public boolean onDoubleTap(MotionEvent e) {
        // code
        return true;
    }

    @Override
    public boolean onDoubleTapEvent(MotionEvent e) {
        // code
        return true;
    }

    @Override
    public boolean onSingleTapConfirmed(MotionEvent e) {
        // code
        return true;
    }

    // 6 methods from onGestureListener
    @Override
    public boolean onDown(MotionEvent e) {
        // code
        return true;
    }

    @Override
    public boolean onFling(MotionEvent e1, MotionEvent e2, float velocityX, float velocityY) {
        // code
        return true;
    }

    @Override
    public void onLongPress(MotionEvent e) {
        // code
    }

    @Override
    public boolean onScroll(MotionEvent e1, MotionEvent e2, float distanceX, float distanceY) {
        // code
        uninitialize();
        System.exit(0);
        return true;
    }

    @Override
    public void onShowPress(MotionEvent e) {
        // code
    }

    @Override
    public boolean onSingleTapUp(MotionEvent e) {
        // code
        return true;
    }

    // our custom opengl es methods
    private int initialize(GL10 gl) {
        // code
        printGLESInfo(gl);

        // VERTEX SHADER
        // *******************************************
        // 320 because mobile supports 3.2 version and above
        final String vertexShaderSourceCode = String.format(
                "#version 320 es\n" +
                        "in vec4 aPosition;\n" +
                        "uniform mat4 uMVPMatrix;\n" +
                        "in vec4 aColor;\n" +
                        "out vec4 out_color;\n" +
                        "void main(void) {\n" +
                        "gl_Position = uMVPMatrix*aPosition;\n" +
                        "out_color = aColor;\n" +
                        "}\n");

        int vertexShaderObject = GLES32.glCreateShader(GLES32.GL_VERTEX_SHADER);

        GLES32.glShaderSource(vertexShaderObject, vertexShaderSourceCode);

        GLES32.glCompileShader(vertexShaderObject);

        // using these three variables for error checking
        int status[] = new int[1];
        int infoLogLength[] = new int[1];
        String szInfoLog = null;

        // get compilation status
        GLES32.glGetShaderiv(vertexShaderObject, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(vertexShaderObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(vertexShaderObject);
                System.out.println("AMC: Vertex shader compilation log = " + szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************

        // FRAGMENT SHADER
        // *******************************************
        final String fragmentShaderSourceCode = String.format(
                "#version 320 es\n" +
                        "precision highp float;\n" +
                        "in vec4 out_color;\n" +
                        "out vec4 FragColor;\n" +
                        "void main(void)\n" +
                        "{\n" +
                        "FragColor = out_color;\n" +
                        "}\n");

        int fragmentShaderObject = GLES32.glCreateShader(GLES32.GL_FRAGMENT_SHADER);

        GLES32.glShaderSource(fragmentShaderObject, fragmentShaderSourceCode);

        GLES32.glCompileShader(fragmentShaderObject);

        // using these three variables for error checking
        status[0] = 0;
        infoLogLength[0] = 0;
        szInfoLog = null;

        // get compilation status
        GLES32.glGetShaderiv(fragmentShaderObject, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(fragmentShaderObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(fragmentShaderObject);
                System.out.println("AMC: Fragment shader compilation log = " + szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************
        // CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
        // *******************************************

        shaderProgramObject = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject, vertexShaderObject);
        GLES32.glAttachShader(shaderProgramObject, fragmentShaderObject);

        // bind shader attribute at a certain index in shader to same index in host
        // program
        GLES32.glBindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_COLOR, "aColor");
        GLES32.glLinkProgram(shaderProgramObject);
        int linkStatus[] = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject);
                System.out.println("AMC: shader program link log = " + szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // get the required uniform location from the shader
        mvpMatrixUniform = GLES32.glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
        // provide vertex position, color, normal, texcoord...
        final float triangle_position[] = new float[] {
                0.0f, 1.0f, 0.0f,
                -1.0f, -1.0f, 0.0f,
                1.0f, -1.0f, 0.0f
        };
        final float triangle_color[] = new float[] {
                1.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f,
                0.0f, 0.0f, 1.0f
        };
        final float rectangle_position[] = new float[] {
                -1.0f, 1.0f, 0.0f,
                -1.0f, -1.0f, 0.0f,
                1.0f, -1.0f, 0.0f,
                1.0f, 1.0f, 0.0f,
        };
        final float rectangle_color[] = new float[] {
                0.0f, 0.0f, 1.0f,
                0.0f, 0.0f, 1.0f,
                0.0f, 0.0f, 1.0f,
                0.0f, 0.0f, 1.0f
        };
        // TRIANGLE
        // vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_triangle, 0);
        GLES32.glBindVertexArray(vao_triangle[0]);
        // position
        GLES32.glGenBuffers(1, vbo_position_triangle, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position_triangle[0]);

        // create a native buffer suitable for native io but for java
        // *4 to convert to float byte size
        ByteBuffer byteBuffer = ByteBuffer.allocateDirect(triangle_position.length * 4);
        // to check byte order BigIndian/LittleIndian order
        byteBuffer.order(ByteOrder.nativeOrder());
        // convert byte buffer to float buffer
        FloatBuffer trianglePositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        trianglePositionBuffer.put(triangle_position);
        trianglePositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, triangle_position.length * 4, trianglePositionBuffer,
                GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);
        // color
        GLES32.glGenBuffers(1, vbo_color_triangle, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_color_triangle[0]);
        // create a native buffer suitable for native io but for java
        // *4 to convert to float byte size
        byteBuffer = ByteBuffer.allocateDirect(triangle_color.length * 4);
        // to check byte order BigIndian/LittleIndian order
        byteBuffer.order(ByteOrder.nativeOrder());
        // convert byte buffer to float buffer
        FloatBuffer triangleColorBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        triangleColorBuffer.put(triangle_color);
        triangleColorBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, triangle_color.length * 4, triangleColorBuffer,
                GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_COLOR, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_COLOR);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        GLES32.glBindVertexArray(0);

        // RECTANGLE
        // vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_rectangle, 0);
        GLES32.glBindVertexArray(vao_rectangle[0]);
        // position
        GLES32.glGenBuffers(1, vbo_position_rectangle, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position_rectangle[0]);
        // create a native buffer suitable for native io but for java
        // *4 to convert to float byte size
        byteBuffer = ByteBuffer.allocateDirect(rectangle_position.length * 4);
        // to check byte order BigIndian/LittleIndian order
        byteBuffer.order(ByteOrder.nativeOrder());
        // convert byte buffer to float buffer
        FloatBuffer rectanglePositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        rectanglePositionBuffer.put(rectangle_position);
        rectanglePositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, rectangle_position.length * 4, rectanglePositionBuffer,
                GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);
        // color
        GLES32.glGenBuffers(1, vbo_color_rectangle, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_color_rectangle[0]);
        // create a native buffer suitable for native io but for java
        // *4 to convert to float byte size
        byteBuffer = ByteBuffer.allocateDirect(rectangle_color.length * 4);
        // to check byte order BigIndian/LittleIndian order
        byteBuffer.order(ByteOrder.nativeOrder());
        // convert byte buffer to float buffer
        FloatBuffer rectangleColorBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        rectangleColorBuffer.put(rectangle_color);
        rectangleColorBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, rectangle_color.length * 4, rectangleColorBuffer,
                GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_COLOR, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_COLOR);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        GLES32.glBindVertexArray(0);
        // *******************************************

        // depth initialization
        GLES32.glClearDepthf(1.0f);
        GLES32.glEnable(GLES32.GL_DEPTH_TEST);
        GLES32.glDepthFunc(GLES32.GL_LEQUAL);

        // set the clear color
        GLES32.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        GLES32.glEnable(GLES32.GL_CULL_FACE);

        Matrix.setIdentityM(perspectiveProjectionMatrix, 0);
        return 0;
    }

    private void printGLESInfo(GL10 gl) {
        // code
        String gles_vendor = gl.glGetString(GL10.GL_VENDOR);
        String gles_renderer = gl.glGetString(GL10.GL_RENDERER);
        String gles_version = gl.glGetString(GL10.GL_VERSION);

        System.out.println("AMC: " + gles_vendor);
        System.out.println("AMC: " + gles_renderer);
        System.out.println("AMC: " + gles_version);
    }

    private void resize(int width, int height) {
        // code
        if (height <= 0) {
            height = 1;
        }
        GLES32.glViewport(0, 0, width, height);

        // perspective projection, glMatrixMode
        Matrix.perspectiveM(perspectiveProjectionMatrix, 0, 45.0f, (float) width / (float) height, 0.1f, 100.0f);
    }

    private void display() {
        // code
        GLES32.glClear(GLES32.GL_COLOR_BUFFER_BIT | GLES32.GL_DEPTH_BUFFER_BIT);

        // use shader program object
        GLES32.glUseProgram(shaderProgramObject);

        // transformations
        // analogous to glLoadIdentity() in display for model view matrix
        float modelViewMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewMatrix, 0);
        float translationMatrix[] = new float[16];
        Matrix.setIdentityM(translationMatrix, 0);
        float rotationMatrix[] = new float[16];
        Matrix.setIdentityM(rotationMatrix, 0);

        Matrix.translateM(translationMatrix, 0, -1.5f, 0.0f, -6.0f);
        Matrix.setRotateM(rotationMatrix, 0, angleTriangle, 0.0f, 1.0f, 0.0f);
        Matrix.multiplyMM(modelViewMatrix, 0, translationMatrix, 0, rotationMatrix, 0);
        float modelViewProjectionMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);

        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        // send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform, 1, false, modelViewProjectionMatrix, 0);
        // bind with vao_triangle
        GLES32.glBindVertexArray(vao_triangle[0]);
        // draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 0, 4);
        // unbind with vao_triangle
        GLES32.glBindVertexArray(0);

        // RECTANGLE
        Matrix.setIdentityM(translationMatrix, 0);
        Matrix.translateM(translationMatrix, 0, 1.5f, 0.0f, -6.0f);
        Matrix.setIdentityM(rotationMatrix, 0);

        Matrix.setRotateM(rotationMatrix, 0, angleRectangle, 1.0f, 0.0f, 0.0f);
        Matrix.multiplyMM(modelViewMatrix, 0, translationMatrix, 0, rotationMatrix, 0);
        
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);
        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        // send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform, 1, false, modelViewProjectionMatrix, 0);
        // bind with vao_rectangle
        GLES32.glBindVertexArray(vao_rectangle[0]);
        // draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 0, 4);
        // unbind with vao_rectangle
        GLES32.glBindVertexArray(0);
        // un-use shader program object
        GLES32.glUseProgram(0);

        requestRender(); // same as swapbuffer
    }

    private void update() {
        // code
        angleTriangle += 1.0f;
        if (angleTriangle >= 360.0f)
        {
            angleTriangle -= 360.0f;
        }
        angleRectangle += 1.0f;
        if (angleRectangle >= 360.0f)
        {
            angleRectangle -= 360.0f;
        }
    }

    private void uninitialize() {
        // code
        // free vbo of position
        if (vbo_position_rectangle[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_position_rectangle, 0);
            vbo_position_rectangle[0] = 0;
        }
        // free vao_rectangle
        if (vao_rectangle[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_rectangle, 0);
            vao_rectangle[0] = 0;
        }
        // free vbo of position
        if (vbo_position_triangle[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_position_triangle, 0);
            vbo_position_triangle[0] = 0;
        }
        // free vao_triangle
        if (vao_triangle[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_triangle, 0);
            vao_triangle[0] = 0;
        }

        // delete/detach shader objects and delete shader program object
        if (shaderProgramObject > 0) {
            int shaderCount[] = new int[1];
            int shaderNumber[] = new int[1];
            GLES32.glUseProgram(shaderProgramObject);
            // get the number of attached shaders
            GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
            for (int i = 0; i < shaderCount[0]; i++) {
                shaderNumber[0] = 0;
                // get the shader at index 'i'
                GLES32.glGetAttachedShaders(shaderProgramObject, shaderCount[0], null, 0, shaderNumber, 0);
                // detach the shader
                GLES32.glDetachShader(shaderProgramObject, shaderNumber[0]);
                // delete the shader
                GLES32.glDeleteShader(shaderNumber[0]);
                shaderNumber[0] = 0;
            }
            GLES32.glUseProgram(0);
            // delete the program object
            GLES32.glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;

            // GLES32.glUseProgram(shaderProgramObject);
            // int retVal[] = new int[1];
            // GLES32.glGetProgramiv(shaderProgramObject, GLES32.GL_ATTACHED_SHADERS,
            // retVal, 0);
            // int numShaders = retVal[0];
            // if (numShaders > 0) {
            // int shaderObjects[] = new int[numShaders];
            // GLES32.glGetAttachedShaders(shaderProgramObject, numShaders, null, 0,
            // shaderObjects, 0);
            // for (int i = 0; i < numShaders; i++) {
            // GLES32.glDetachShader(shaderProgramObject, shaderObjects[i]);
            // GLES32.glDeleteShader(shaderObjects[i]);
            // shaderObjects[i] = 0;
            // }
            // }
            // GLES32.glUseProgram(0);
            // GLES32.glDeleteProgram(shaderProgramObject);
            // shaderProgramObject = 0;
        }
    }
}