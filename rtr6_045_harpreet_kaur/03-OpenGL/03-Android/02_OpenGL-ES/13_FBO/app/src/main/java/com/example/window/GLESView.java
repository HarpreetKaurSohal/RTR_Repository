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
import java.nio.ShortBuffer;
//package for matrix manipulation
import android.opengl.Matrix;

public class GLESView extends GLSurfaceView implements GLSurfaceView.Renderer, OnGestureListener, OnDoubleTapListener
{
    private class Light
    {
        float ambient[] = new float[3];
        float diffused[] = new float[3];
        float specular[] = new float[3];
        float position[] = new float[4];
    }

    private class Material
    {
        float ambient[] = new float[3];
        float diffused[] = new float[3];
        float specular[] = new float[3];
        float shininess = 128.0f;
    }

    private Context context;

    //shader related variables
    private int shaderProgramObject_sphere = 0;
    private int shaderProgramObject_cube = 0;

    private int vao_cube[] = new int[1];
    private int vbo_position_cube[] = new int[1];
    private int vbo_texcoord_cube[] = new int[1];

    private int vao_sphere[] = new int[1];
    private int vbo_position_sphere[] = new int[1];
    private int vbo_normal_sphere[] = new int[1];
    private int vbo_element_sphere[] = new int[1];

    private int mvpMatrixUniform_cube = 0;

    private int modelMatrixUniform_sphere = 0;
    private int viewMatrixUniform_sphere = 0;
    private int projectionMatrixUniform_sphere = 0;

    private int numElements = 0;
    private int numVertices = 0;

    private float perspectiveProjectionMatrix[] = new float[16];
    private float perspectiveProjectionMatrix_sphere[] = new float[16];

    private float angleCube = 0.0f;
    private int textureSamplerUniform = 0;

    //fbo related global variables
    int winWidth;
    int winHeight;

    private int fbo[] = new int[1];
    private int rbo[] = new int[1];
    private int fbo_texture[] = new int[1];
    int fboResult = -1;

    //light variables
    private int laUniform_sphere = 0;
    private int ldUniform_sphere = 0;
    private int lsUniform_sphere = 0;
    private int kaUniform_sphere = 0;
    private int kdUniform_sphere = 0;
    private int ksUniform_sphere = 0;
    private int materialShininessUniform_sphere = 0;
    private int lightPositionUniform_sphere = 0;
    private int LKeyPressedUniform_sphere = 0;
    boolean bLight_sphere = false;

    private Light light[] = new Light[1];
    private Material material[] = new Material[1];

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
        bLight_sphere = !bLight_sphere;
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

    private int initialize(GL10 gl) {
        //code
        printGLESInfo(gl);

        //VERTEX SHADER
        // *******************************************
        //320 because mobile supports 3.2 version and above
        final String vertexShaderSourceCode = String.format(
            "#version 320 es\n"+
            "precision mediump int;\n"+
            "precision highp float;\n"+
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
            "precision mediump int;\n"+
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

        shaderProgramObject_cube = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject_cube, vertexShaderObject);
        GLES32.glAttachShader(shaderProgramObject_cube, fragmentShaderObject);

        //bind shader attribute at a certain index in shader to same index in host program
        GLES32.glBindAttribLocation(shaderProgramObject_cube, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject_cube, MyAttributes.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
        GLES32.glLinkProgram(shaderProgramObject_cube);
        int linkStatus[] = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject_cube, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject_cube, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject_cube);
                System.out.println("AMC: shader program link log = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        //get the required uniform location from the shader
        mvpMatrixUniform_cube = GLES32.glGetUniformLocation(shaderProgramObject_cube, "uMVPMatrix");
        textureSamplerUniform = GLES32.glGetUniformLocation(shaderProgramObject_cube, "uTextureSampler");
        //provide vertex position, color, normal, texcoord...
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
        //vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_cube, 0);
        GLES32.glBindVertexArray(vao_cube[0]);
        //position
        GLES32.glGenBuffers(1, vbo_position_cube, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position_cube[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        java.nio.ByteBuffer byteBuffer = java.nio.ByteBuffer.allocateDirect(cube_position.length * 4);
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
        GLES32.glGenBuffers(1, vbo_texcoord_cube, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_texcoord_cube[0]);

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
        GLES32.glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

        //enable culling
        GLES32.glEnable(GLES32.GL_CULL_FACE);

        Matrix.setIdentityM(perspectiveProjectionMatrix, 0);

        if(createAndPrepareFBOForDrawing(512, 512) == true)
        {
            System.out.println("AMC: FBO creation successfull");
            fboResult = initializeSphere(gl);
            if (fboResult != 0) {
			System.out.println("AMC: Initialize sphere failed!\n");
			System.exit(0);
		}
		else {
			System.out.println("AMC: Initialize sphere successfull!\n");
		}
        } else {
            System.out.println("AMC: FBO creation failed");
        }

        return 0;
    }

    //our custom opengl es methods
    private int initializeSphere(GL10 gl) {
        //code
        printGLESInfo(gl);

        //VERTEX SHADER
        // *******************************************
        //320 because mobile supports 3.2 version and above
        final String vertexShaderSourceCode = String.format(
            "#version 320 es\n"+
            "precision mediump int;\n"+
            "precision highp float;\n"+
            "in vec4 aPosition;\n"+
            "in vec3 aNormal;\n"+
            "uniform mat4 uModelMatrix;\n"+
            "uniform mat4 uViewMatrix;\n"+
            "uniform mat4 uProjectionMatrix;\n"+
            "uniform vec4 uLightPosition;\n"+
            "uniform int uLKeyPress;\n"+
            "out vec3 out_viewerVector;\n"+
            "out vec3 out_transformedNormal;\n"+
            "out vec3 out_lightDirection;\n"+
            "void main(void) {\n"+
            "gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
            "if(uLKeyPress == 1)\n"+
            "{\n"+
            "vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
            "mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
            "out_transformedNormal = normalMatrix*aNormal;\n"+
            "out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"+
            "out_viewerVector = -eyeCoordinates.xyz;\n"+
            "}\n"+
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
                uninitialize_sphere();
                return -1;
            }
        }

        // *******************************************

        //FRAGMENT SHADER
        // *******************************************
        final String fragmentShaderSourceCode = String.format(
            "#version 320 es\n"+
            "precision highp float;\n"+
            "precision mediump int;\n"+
            "vec3 phong_ads_light;\n"+
            "in vec3 out_lightDirection;\n"+
            "in vec3 out_transformedNormal;\n"+
            "in vec3 out_viewerVector;\n"+
            "uniform vec3 uLa;\n"+
            "uniform vec3 uLd;\n"+
            "uniform vec3 uLs;\n"+
            "uniform vec3 uKa;\n"+
            "uniform vec3 uKd;\n"+
            "uniform vec3 uKs;\n"+
            "uniform float uMaterialShininess;\n"+
            "uniform int uLKeyPress;\n"+
            "out vec4 FragColor;\n"+
            "void main(void)\n"+
            "{\n"+
            "if(uLKeyPress == 1)\n"+
            "{\n"+
            "vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"+
            "vec3 normalisedLightDirection = normalize(out_lightDirection);\n"+
            "vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
            "vec3 ambientLight = uLa*uKa;\n"+
            "vec3 diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n"+
            "vec3 reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n"+
            "vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
            "phong_ads_light = ambientLight+diffusedLight+specularLight;\n"+
            "} else {\n"+
            "phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
            "}\n"+
            "FragColor = vec4(phong_ads_light, 1.0f);\n"+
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
                uninitialize_sphere();
                return -1;
            }
        }

        // *******************************************
        //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
        // *******************************************

        shaderProgramObject_sphere = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject_sphere, vertexShaderObject);
        GLES32.glAttachShader(shaderProgramObject_sphere, fragmentShaderObject);

        //bind shader attribute at a certain index in shader to same index in host program
        GLES32.glBindAttribLocation(shaderProgramObject_sphere, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject_sphere, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
        GLES32.glLinkProgram(shaderProgramObject_sphere);
        int linkStatus[] = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject_sphere, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject_sphere, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject_sphere);
                System.out.println("AMC: shader program link log = "+ szInfoLog);
                uninitialize_sphere();
                return -1;
            }
        }

        //get the required uniform location from the shader
        modelMatrixUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uModelMatrix");
        viewMatrixUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uViewMatrix");
        projectionMatrixUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uProjectionMatrix");
        laUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uLa");
        ldUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uLd");
        lsUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uLs");
        kaUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uKa");
        kdUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uKd");
        ksUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uKs");
        lightPositionUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uLightPosition");
        materialShininessUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uMaterialShininess");
        LKeyPressedUniform_sphere = GLES32.glGetUniformLocation(shaderProgramObject_sphere, "uLKeyPress");

        // Generate sphere data
        Sphere sphere = new Sphere();
        float sphere_vertices[]=new float[1146];
        float sphere_normals[]=new float[1146];
        float sphere_textures[]=new float[764];
        short sphere_elements[]=new short[2280];

        sphere.getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
        numVertices = sphere.getNumberOfSphereVertices();
        numElements = sphere.getNumberOfSphereElements();
        
        //vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao_sphere, 0);
        GLES32.glBindVertexArray(vao_sphere[0]);
        //position
        GLES32.glGenBuffers(1, vbo_position_sphere, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position_sphere[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        java.nio.ByteBuffer byteBuffer = java.nio.ByteBuffer.allocateDirect(sphere_vertices.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer spherePositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        spherePositionBuffer.put(sphere_vertices);
        spherePositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, sphere_vertices.length * 4, spherePositionBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);
        
        // normal vbo
        GLES32.glGenBuffers(1,vbo_normal_sphere,0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER,vbo_normal_sphere[0]);
        
        byteBuffer=ByteBuffer.allocateDirect(sphere_normals.length * 4);
        byteBuffer.order(ByteOrder.nativeOrder());
        java.nio.FloatBuffer verticesBuffer=byteBuffer.asFloatBuffer();
        verticesBuffer.put(sphere_normals);
        verticesBuffer.position(0);
        
        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER,
                            sphere_normals.length * 4,
                            verticesBuffer,
                            GLES32.GL_STATIC_DRAW); 
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL,
                                     3,
                                     GLES32.GL_FLOAT,
                                     false,0,0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER,0);
        
        // element vbo
        GLES32.glGenBuffers(1,vbo_element_sphere,0);
        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element_sphere[0]);
        
        byteBuffer=ByteBuffer.allocateDirect(sphere_elements.length * 2);
        byteBuffer.order(ByteOrder.nativeOrder());
        ShortBuffer elementsBuffer=byteBuffer.asShortBuffer();
        elementsBuffer.put(sphere_elements);
        elementsBuffer.position(0);
        
        GLES32.glBufferData(GLES32.GL_ELEMENT_ARRAY_BUFFER,
                            sphere_elements.length * 2,
                            elementsBuffer,
                            GLES32.GL_STATIC_DRAW);        
        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,0);

        GLES32.glBindVertexArray(0);
        // *******************************************

        //light initialize
        light[0] = new Light();
        material[0] = new Material();
        light[0].ambient[0] = light[0].ambient[1] = light[0].ambient[2] = 0.1f;
        light[0].diffused[0] = light[0].diffused[1] = light[0].diffused[2] = 1.0f;
        light[0].specular[0] = light[0].specular[1] = light[0].specular[2] = 1.0f;
        light[0].position[0] = light[0].position[1] = light[0].position[2] = 100.0f;
        light[0].position[3] = 1.0f;
        material[0].ambient[0] = material[0].ambient[1] = material[0].ambient[2] = 0.0f;
        material[0].diffused[0] = 0.5f;
        material[0].diffused[1] = 0.2f;
        material[0].diffused[2] = 0.7f;
        material[0].specular[0] = material[0].specular[1] = material[0].specular[2] = 0.7f;

        //depth initialization
        GLES32.glClearDepthf(1.0f);
        GLES32.glEnable(GLES32.GL_DEPTH_TEST);
        GLES32.glDepthFunc(GLES32.GL_LEQUAL);

        //set the clear color
        GLES32.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        GLES32.glEnable(GLES32.GL_CULL_FACE);

        Matrix.setIdentityM(perspectiveProjectionMatrix_sphere, 0);
        resize_sphere(512, 512);
        return 0;
    }

    private boolean createAndPrepareFBOForDrawing(int width, int height)
    {
        GLES32.glGenFramebuffers(1, fbo, 0);
        GLES32.glBindFramebuffer(GLES32.GL_FRAMEBUFFER, fbo[0]);

        GLES32.glGenTextures(1, fbo_texture, 0);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, fbo_texture[0]);

        GLES32.glTexImage2D(
                GLES32.GL_TEXTURE_2D,
                0,
                GLES32.GL_RGB,
                width,
                height,
                0,
                GLES32.GL_RGB,
                GLES32.GL_UNSIGNED_SHORT_5_6_5,
                null);

        GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D,
                GLES32.GL_TEXTURE_MAG_FILTER,
                GLES32.GL_LINEAR);

        GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D,
                GLES32.GL_TEXTURE_MIN_FILTER,
                GLES32.GL_LINEAR);

        GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D,
            GLES32.GL_TEXTURE_WRAP_S,
            GLES32.GL_CLAMP_TO_EDGE);

        GLES32.glTexParameteri(GLES32.GL_TEXTURE_2D,
            GLES32.GL_TEXTURE_WRAP_T,
            GLES32.GL_CLAMP_TO_EDGE);

        GLES32.glFramebufferTexture2D(
                GLES32.GL_FRAMEBUFFER,
                GLES32.GL_COLOR_ATTACHMENT0,
                GLES32.GL_TEXTURE_2D,
                fbo_texture[0],
                0);

        GLES32.glGenRenderbuffers(1, rbo, 0);
        GLES32.glBindRenderbuffer(GLES32.GL_RENDERBUFFER, rbo[0]);

        GLES32.glRenderbufferStorage(
                GLES32.GL_RENDERBUFFER,
                GLES32.GL_DEPTH_COMPONENT16,
                width,
                height);

        GLES32.glFramebufferRenderbuffer(
                GLES32.GL_FRAMEBUFFER,
                GLES32.GL_DEPTH_ATTACHMENT,
                GLES32.GL_RENDERBUFFER,
                rbo[0]);

        if(GLES32.glCheckFramebufferStatus(GLES32.GL_FRAMEBUFFER)
                != GLES32.GL_FRAMEBUFFER_COMPLETE)
        {
            System.out.println("AMC: FBO creation failed!");
            return false;
        }

        GLES32.glBindFramebuffer(GLES32.GL_FRAMEBUFFER,0);

        return true;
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

    private void resize(int width, int height) {
        //code
        if(height<=0) {
            height = 1;
        }
        winWidth = width;
	    winHeight = height; 
        GLES32.glViewport(0, 0, width, height);

        //perspective projection, glMatrixMode
        Matrix.perspectiveM(perspectiveProjectionMatrix, 0, 45.0f, (float)width / (float)height, 0.1f, 100.0f);
    }

    private void resize_sphere(int width, int height) {
        //code
        if(height<=0) {
            height = 1;
        }
        GLES32.glViewport(0, 0, width, height);

        //perspective projection, glMatrixMode
        Matrix.perspectiveM(perspectiveProjectionMatrix_sphere, 0, 45.0f, (float)width / (float)height, 0.1f, 100.0f);
    }

    private void display() {
        //code
        GLES32.glBindFramebuffer(GLES32.GL_FRAMEBUFFER, fbo[0]);
        resize_sphere(512, 512);
        GLES32.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        GLES32.glClear(GLES32.GL_COLOR_BUFFER_BIT | GLES32.GL_DEPTH_BUFFER_BIT);

        display_sphere();

        GLES32.glBindFramebuffer(GLES32.GL_FRAMEBUFFER,0);

        resize(winWidth, winHeight);
        GLES32.glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        GLES32.glClear(GLES32.GL_COLOR_BUFFER_BIT | GLES32.GL_DEPTH_BUFFER_BIT);

        //use shader program object
        GLES32.glUseProgram(shaderProgramObject_cube);

        //transformations
        //analogous to glLoadIdentity() in display for model view matrix
        float modelMatrix[] = new float[16];
        Matrix.setIdentityM(modelMatrix, 0);
        float modelViewMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewMatrix, 0);
        float scaleMatrix[] = new float[16];
        Matrix.setIdentityM(scaleMatrix, 0);
        float translationMatrix[] = new float[16];
        Matrix.setIdentityM(translationMatrix, 0);
        float rotationMatrix1[] = new float[16];
        Matrix.setIdentityM(rotationMatrix1, 0);
        float rotationMatrix2[] = new float[16];
        Matrix.setIdentityM(rotationMatrix2, 0);
        float rotationMatrix3[] = new float[16];
        Matrix.setIdentityM(rotationMatrix3, 0);

        Matrix.scaleM(scaleMatrix, 0, 0.75f, 0.75f, 0.75f);
        Matrix.translateM(translationMatrix, 0, 0.0f, 0.0f, -6.0f);
        Matrix.setRotateM(rotationMatrix1, 0, angleCube, 1.0f, 0.0f, 0.0f);
        Matrix.setRotateM(rotationMatrix2, 0, angleCube, 0.0f, 1.0f, 0.0f);
        Matrix.setRotateM(rotationMatrix3, 0, angleCube, 0.0f, 0.0f, 1.0f);
        
        Matrix.multiplyMM(modelMatrix, 0, translationMatrix, 0, scaleMatrix, 0);
        Matrix.multiplyMM(modelViewMatrix, 0, modelMatrix, 0, rotationMatrix1, 0);
        Matrix.multiplyMM(modelViewMatrix, 0, modelViewMatrix, 0, rotationMatrix2, 0);
        Matrix.multiplyMM(modelViewMatrix, 0, modelViewMatrix, 0, rotationMatrix3, 0);
        float modelViewProjectionMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);

        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        //send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform_cube, 1, false, modelViewProjectionMatrix, 0);
        // bind the texture
        GLES32.glActiveTexture(GLES32.GL_TEXTURE0);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, fbo_texture[0]);
        GLES32.glUniform1i(textureSamplerUniform, 0);
        //bind with vao
        GLES32.glBindVertexArray(vao_cube[0]);
        //draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 0, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 4, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 8, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 12, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 16, 4);
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 20, 4);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, 0);
        //unbind with vao
        GLES32.glBindVertexArray(0);
        //un-use shader program object
        GLES32.glUseProgram(0);

        requestRender(); //same as swapbuffer
    }

    private void display_sphere()
    {
        GLES32.glUseProgram(shaderProgramObject_sphere);

        float modelMatrix[] = new float[16];
        float viewMatrix[] = new float[16];

        Matrix.setIdentityM(modelMatrix,0);
        Matrix.setIdentityM(viewMatrix,0);

        Matrix.translateM(modelMatrix,0,0.0f,0.0f,-3.0f);

        GLES32.glUniformMatrix4fv(modelMatrixUniform_sphere,1,false,modelMatrix,0);
        GLES32.glUniformMatrix4fv(viewMatrixUniform_sphere,1,false,viewMatrix,0);
        GLES32.glUniformMatrix4fv(projectionMatrixUniform_sphere,1,false,perspectiveProjectionMatrix_sphere,0);

        if (bLight_sphere == true) {
            GLES32.glUniform3fv(laUniform_sphere, 1, light[0].ambient, 0);
            GLES32.glUniform3fv(ldUniform_sphere, 1, light[0].diffused, 0);
            GLES32.glUniform3fv(lsUniform_sphere, 1, light[0].specular, 0);
            GLES32.glUniform3fv(kaUniform_sphere, 1, material[0].ambient, 0);
            GLES32.glUniform3fv(kdUniform_sphere, 1, material[0].diffused, 0);
            GLES32.glUniform3fv(ksUniform_sphere, 1, material[0].specular, 0);
            GLES32.glUniform1f(materialShininessUniform_sphere, material[0].shininess);
            GLES32.glUniform4fv(lightPositionUniform_sphere, 1, light[0].position, 0);
            GLES32.glUniform1i(LKeyPressedUniform_sphere, 1);
        }
        else {
            GLES32.glUniform1i(LKeyPressedUniform_sphere, 0);
        }

        GLES32.glBindVertexArray(vao_sphere[0]);

        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element_sphere[0]);

        GLES32.glDrawElements(GLES32.GL_TRIANGLES,numElements,GLES32.GL_UNSIGNED_SHORT,0);

        GLES32.glBindVertexArray(0);

        GLES32.glUseProgram(0);
    }

    private void update() {
        //code
        angleCube -= 0.5f;
        if (angleCube <= 0.0f)
        {
            angleCube += 360.0f;
        }
    }

    private void uninitialize() {
        //code
        if (fboResult == 0) {
            uninitialize_sphere();
        }

        if (rbo[0] > 0) {
            GLES32.glDeleteRenderbuffers(1, rbo, 0);
            rbo[0] = 0;
        }
        if (fbo[0] > 0) {
            GLES32.glDeleteFramebuffers(1, fbo, 0);
            fbo[0] = 0;
        }

        // free vbo of normal
        if (fbo_texture[0] > 0) {
            GLES32.glDeleteTextures(1, fbo_texture, 0);
            fbo_texture[0] = 0;
        }
        // free vbo of element
        if (vbo_texcoord_cube[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_texcoord_cube, 0);
            vbo_texcoord_cube[0] = 0;
        }
        //free vbo of position
        if (vbo_position_cube[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_position_cube, 0);
            vbo_position_cube[0] = 0;
        }
        //free vao_sphere
        if (vao_cube[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_cube, 0);
            vao_cube[0] = 0;
        }

        // delete/detach shader objects and delete shader program object
        if (shaderProgramObject_cube > 0) {
            int shaderCount[] = new int[1];
			int shaderNumber[] = new int[1];
			GLES32.glUseProgram(shaderProgramObject_cube);
			//get the number of attached shaders
			GLES32.glGetProgramiv(shaderProgramObject_cube, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
			for(int i = 0; i < shaderCount[0]; i++){
				shaderNumber[0] = 0;
				//get the shader at index 'i'
				GLES32.glGetAttachedShaders(shaderProgramObject_cube, shaderCount[0], null, 0, shaderNumber, 0);
				//detach the shader
				GLES32.glDetachShader(shaderProgramObject_cube, shaderNumber[0]);
				//delete the shader
				GLES32.glDeleteShader(shaderNumber[0]);
				shaderNumber[0] = 0;
			}
			GLES32.glUseProgram(0);
			//delete the program object
			GLES32.glDeleteProgram(shaderProgramObject_cube);
			shaderProgramObject_cube = 0;

        }
    }
    
    private void uninitialize_sphere() {
        //code
        // free vbo of normal
        if (vbo_normal_sphere[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_normal_sphere, 0);
            vbo_normal_sphere[0] = 0;
        }
        // free vbo of element
        if (vbo_element_sphere[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_element_sphere, 0);
            vbo_element_sphere[0] = 0;
        }
        //free vbo of position
        if (vbo_position_sphere[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_position_sphere, 0);
            vbo_position_sphere[0] = 0;
        }
        //free vao_sphere
        if (vao_sphere[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao_sphere, 0);
            vao_sphere[0] = 0;
        }

        // delete/detach shader objects and delete shader program object
        if (shaderProgramObject_sphere > 0) {
            int shaderCount[] = new int[1];
			int shaderNumber[] = new int[1];
			GLES32.glUseProgram(shaderProgramObject_sphere);
			//get the number of attached shaders
			GLES32.glGetProgramiv(shaderProgramObject_sphere, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
			for(int i = 0; i < shaderCount[0]; i++){
				shaderNumber[0] = 0;
				//get the shader at index 'i'
				GLES32.glGetAttachedShaders(shaderProgramObject_sphere, shaderCount[0], null, 0, shaderNumber, 0);
				//detach the shader
				GLES32.glDetachShader(shaderProgramObject_sphere, shaderNumber[0]);
				//delete the shader
				GLES32.glDeleteShader(shaderNumber[0]);
				shaderNumber[0] = 0;
			}
			GLES32.glUseProgram(0);
			//delete the program object
			GLES32.glDeleteProgram(shaderProgramObject_sphere);
			shaderProgramObject_sphere = 0;

        }
    }
}