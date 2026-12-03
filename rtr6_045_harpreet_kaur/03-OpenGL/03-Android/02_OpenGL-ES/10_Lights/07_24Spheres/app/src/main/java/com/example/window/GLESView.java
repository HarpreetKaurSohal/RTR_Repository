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
//sphere
import main.java.com.example.window.Sphere;
  
public class GLESView extends GLSurfaceView implements GLSurfaceView.Renderer, OnGestureListener, OnDoubleTapListener
{
    // MATERIALS
    // Ambient colors
    float[][] materialAmbient = {
        {0.0215f, 0.1745f, 0.0215f, 1.0f},
        {0.135f, 0.2225f, 0.1575f, 1.0f},
        {0.05375f, 0.05f, 0.06625f, 1.0f},
        {0.25f, 0.20725f, 0.20725f, 1.0f},
        {0.1745f, 0.01175f, 0.01175f, 1.0f},
        {0.1f, 0.18725f, 0.1745f, 1.0f},
        {0.329412f, 0.223529f, 0.027451f, 1.0f},
        {0.2125f, 0.1275f, 0.054f, 1.0f},
        {0.25f, 0.25f, 0.25f, 1.0f},
        {0.19125f, 0.0735f, 0.0225f, 1.0f},
        {0.24725f, 0.1995f, 0.0745f, 1.0f},
        {0.19225f, 0.19225f, 0.19225f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.1f, 0.06f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
        {0.02f, 0.02f, 0.02f, 1.0f},
        {0.0f, 0.05f, 0.05f, 1.0f},
        {0.0f, 0.05f, 0.0f, 1.0f},
        {0.05f, 0.0f, 0.0f, 1.0f},
        {0.05f, 0.05f, 0.05f, 1.0f},
        {0.05f, 0.05f, 0.0f, 1.0f}
    };

    // Diffuse colors
    float[][] materialDiffused = {
        {0.07568f, 0.61424f, 0.07568f, 1.0f},
        {0.54f, 0.89f, 0.63f, 1.0f},
        {0.18275f, 0.17f, 0.22525f, 1.0f},
        {1.0f, 0.829f, 0.829f, 1.0f},
        {0.61424f, 0.04136f, 0.04136f, 1.0f},
        {0.396f, 0.74151f, 0.69102f, 1.0f},
        {0.780392f, 0.568627f, 0.113725f, 1.0f},
        {0.714f, 0.4284f, 0.18144f, 1.0f},
        {0.4f, 0.4f, 0.4f, 1.0f},
        {0.7038f, 0.27048f, 0.0828f, 1.0f},
        {0.75164f, 0.60648f, 0.22648f, 1.0f},
        {0.50754f, 0.50754f, 0.50754f, 1.0f},
        {0.01f, 0.01f, 0.01f, 1.0f},
        {0.0f, 0.50980392f, 0.50980392f, 1.0f},
        {0.1f, 0.35f, 0.1f, 1.0f},
        {0.5f, 0.0f, 0.0f, 1.0f},
        {0.55f, 0.55f, 0.55f, 1.0f},
        {0.5f, 0.5f, 0.0f, 1.0f},
        {0.01f, 0.01f, 0.01f, 1.0f},
        {0.4f, 0.5f, 0.5f, 1.0f},
        {0.4f, 0.5f, 0.4f, 1.0f},
        {0.5f, 0.4f, 0.4f, 1.0f},
        {0.5f, 0.5f, 0.5f, 1.0f},
        {0.5f, 0.5f, 0.4f, 1.0f}
    };

    // Specular colors
    float[][] materialSpecular = {
        {0.633f, 0.727811f, 0.633f, 1.0f},
        {0.316228f, 0.316228f, 0.316228f, 1.0f},
        {0.332741f, 0.328634f, 0.346435f, 1.0f},
        {0.296648f, 0.296648f, 0.296648f, 1.0f},
        {0.727811f, 0.626959f, 0.626959f, 1.0f},
        {0.297254f, 0.30829f, 0.306678f, 1.0f},
        {0.992157f, 0.941176f, 0.807843f, 1.0f},
        {0.393548f, 0.271906f, 0.166721f, 1.0f},
        {0.774597f, 0.774597f, 0.774597f, 1.0f},
        {0.256777f, 0.137622f, 0.086014f, 1.0f},
        {0.628281f, 0.555802f, 0.366065f, 1.0f},
        {0.508273f, 0.508273f, 0.508273f, 1.0f},
        {0.50f, 0.50f, 0.50f, 1.0f},
        {0.50196078f, 0.50196078f, 0.50196078f, 1.0f},
        {0.45f, 0.55f, 0.45f, 1.0f},
        {0.7f, 0.6f, 0.6f, 1.0f},
        {0.70f, 0.70f, 0.70f, 1.0f},
        {0.60f, 0.60f, 0.50f, 1.0f},
        {0.4f, 0.4f, 0.4f, 1.0f},
        {0.04f, 0.7f, 0.7f, 1.0f},
        {0.04f, 0.7f, 0.04f, 1.0f},
        {0.7f, 0.04f, 0.04f, 1.0f},
        {0.7f, 0.7f, 0.7f, 1.0f},
        {0.7f, 0.7f, 0.04f, 1.0f}
    };

    // Shininess values
    float[] materialShininess = {
        0.6f * 128, 0.1f * 128, 0.3f * 128, 0.088f * 128,
        0.6f * 128, 0.1f * 128, 0.21794872f * 128, 0.2f * 128,
        0.6f * 128, 0.1f * 128, 0.4f * 128, 0.4f * 128,
        0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128,
        0.25f * 128, 0.25f * 128,
        0.078125f * 128, 0.078125f * 128, 0.078125f * 128,
        0.078125f * 128, 0.078125f * 128, 0.078125f * 128
    };

    // Sphere translations
    float[][] sphereTranslations = {
        {-1.0f, 1.0f, -6.0f}, {-1.0f, 0.6f, -6.0f}, {-1.0f, 0.2f, -6.0f}, {-1.0f, -0.2f, -6.0f},
        {-1.0f, -0.6f, -6.0f}, {-1.0f, -1.0f, -6.0f},

        {-0.33f, 1.0f, -6.0f}, {-0.33f, 0.6f, -6.0f}, {-0.33f, 0.2f, -6.0f}, {-0.33f, -0.2f, -6.0f},
        {-0.33f, -0.6f, -6.0f}, {-0.33f, -1.0f, -6.0f},

        {0.33f, 1.0f, -6.0f}, {0.33f, 0.6f, -6.0f}, {0.33f, 0.2f, -6.0f}, {0.33f, -0.2f, -6.0f},
        {0.33f, -0.6f, -6.0f}, {0.33f, -1.0f, -6.0f},

        {1.0f, 1.0f, -6.0f}, {1.0f, 0.6f, -6.0f}, {1.0f, 0.2f, -6.0f}, {1.0f, -0.2f, -6.0f},
        {1.0f, -0.6f, -6.0f}, {1.0f, -1.0f, -6.0f}
    };

    private class ShaderUniforms {
        int modelMatrix;
        int viewMatrix;
        int projectionMatrix;
        int la;
        int ld;
        int ls;
        int ka;
        int kd;
        int ks;
        int materialShininess;
        int lightPosition;
        int lKeyPressed;
    }

    private class Light
    {
        float ambient[] = new float[3];
        float diffused[] = new float[3];
        float specular[] = new float[3];
        float position[] = new float[4];
    }

    private Context context;

    //shader related variables
    private int shaderProgramObject_pv = 0;
    private int shaderProgramObject_pf = 0;
    private int vao[] = new int[24];
    private int vbo_position[] = new int[24];
    private int vbo_normal[] = new int[24];
    private int vbo_element[] = new int[24];
    private int numElements = 0;
    private int numVertices = 0;
    private float perspectiveProjectionMatrix[] = new float[16];

    boolean bLight = true;
    private int pv_pfToggle = 0;

    private Light light[] = new Light[1];

    private ShaderUniforms pvUniforms = new ShaderUniforms();
    private ShaderUniforms pfUniforms = new ShaderUniforms();

    private float angleForXRotation = 0.0f;
    private float angleForYRotation = 0.0f;
    private float angleForZRotation = 0.0f;
    private int keyPressed = -1;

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
        bLight = !bLight;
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
        if(pv_pfToggle == 0) {
            pv_pfToggle = 1;
        } else pv_pfToggle = 0;
        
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
        if(keyPressed == 3) {
            keyPressed = 1;
            angleForXRotation = 0.0f;
        } else if(keyPressed == 1) {
            keyPressed = 2;
            angleForYRotation = 0.0f;
        } else {
            keyPressed = 3;
            angleForZRotation = 0.0f;
        }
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
        final String vertexShaderSourceCode_pv = String.format(
            "#version 320 es\n"+
            "precision highp float;\n"+
            "precision mediump int;\n"+
            "in vec4 aPosition;\n"+
            "in vec3 aNormal;\n"+
            "uniform mat4 uModelMatrix;\n"+
            "uniform mat4 uViewMatrix;\n"+
            "uniform mat4 uProjectionMatrix;\n"+
            "uniform vec3 uLa;\n"+
            "uniform vec3 uLd;\n"+
            "uniform vec3 uLs;\n"+
            "uniform vec3 uKa;\n"+
            "uniform vec3 uKd;\n"+
            "uniform vec3 uKs;\n"+
            "uniform float uMaterialShininess;\n"+
            "uniform vec4 uLightPosition;\n"+
            "uniform int uLKeyPress;\n"+
            "out vec3 out_phong_ads_light;\n"+
            "void main(void) {\n"+
            "gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
            "if(uLKeyPress == 1)\n"+
            "{\n"+
            "vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
            "mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
            "vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"+
            "vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"+
            "vec3 lightDirection;\n"+
            "vec3 ambientLight;\n"+
            "vec3 diffusedLight;\n"+
            "vec3 reflectionVector;\n"+
            "vec3 specularLight;\n"+
            "out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
            "lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n"+
            "ambientLight = uLa*uKa;\n"+
            "diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), 0.0f);\n"+
            "reflectionVector = reflect(-lightDirection, transformedNormal);\n"+
            "specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), 0.0f), uMaterialShininess);\n"+
            "out_phong_ads_light = out_phong_ads_light + ambientLight + diffusedLight + specularLight;\n"+
            "} else {\n"+
            "out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
            "}\n"+
            "}\n"
        );

        final String vertexShaderSourceCode_pf = String.format(
            "#version 320 es\n"+
            "precision highp float;\n"+
            "precision mediump int;\n"+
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
            "out_viewerVector = -eyeCoordinates.xyz;\n"+
            "out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"+
            "}\n"+
            "}\n"
        );

        int vertexShaderObject_pv = GLES32.glCreateShader(GLES32.GL_VERTEX_SHADER);

        GLES32.glShaderSource(vertexShaderObject_pv, vertexShaderSourceCode_pv);

        GLES32.glCompileShader(vertexShaderObject_pv);

        //using these three variables for error checking
        int status[] = new int[1];
        int infoLogLength[] = new int[1];
        String szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(vertexShaderObject_pv, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(vertexShaderObject_pv, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(vertexShaderObject_pv);
                System.out.println("AMC: Vertex shader compilation log(pv) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        int vertexShaderObject_pf = GLES32.glCreateShader(GLES32.GL_VERTEX_SHADER);

        GLES32.glShaderSource(vertexShaderObject_pf, vertexShaderSourceCode_pf);

        GLES32.glCompileShader(vertexShaderObject_pf);

        //using these three variables for error checking
        status = new int[1];
        infoLogLength = new int[1];
        szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(vertexShaderObject_pf, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(vertexShaderObject_pf, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(vertexShaderObject_pf);
                System.out.println("AMC: Vertex shader compilation log(pf) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************

        //FRAGMENT SHADER
        // *******************************************
        final String fragmentShaderSourceCode_pv = String.format(
            "#version 320 es\n"+
            "precision highp float;\n"+
            "precision mediump int;\n"+
            "in vec3 out_phong_ads_light;\n"+
            "out vec4 FragColor;\n"+
            "void main(void)\n"+
            "{\n"+
            "FragColor = vec4(out_phong_ads_light, 1.0f);\n"+
            "}\n"
        );

        final String fragmentShaderSourceCode_pf = String.format(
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
            "vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
            "vec3 ambientLight;\n"+
            "vec3 diffusedLight;\n"+
            "vec3 reflectionVector;\n"+
            "vec3 specularLight;\n"+
            "vec3 normalisedLightDirection;\n"+
            "phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
            "normalisedLightDirection = normalize(out_lightDirection);\n"+
            "ambientLight = uLa*uKa;\n"+
            "diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n"+
            "reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n"+
            "specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
            "phong_ads_light = phong_ads_light + ambientLight + diffusedLight + specularLight;\n"+
            "} else {\n"+
            "phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
            "}\n"+
            "FragColor = vec4(phong_ads_light, 1.0f);\n"+
            "}\n"
        );

        int fragmentShaderObject_pv = GLES32.glCreateShader(GLES32.GL_FRAGMENT_SHADER);

        GLES32.glShaderSource(fragmentShaderObject_pv, fragmentShaderSourceCode_pv);

        GLES32.glCompileShader(fragmentShaderObject_pv);

        //using these three variables for error checking
        status[0] = 0;
        infoLogLength[0] = 0;
        szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(fragmentShaderObject_pv, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(fragmentShaderObject_pv, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(fragmentShaderObject_pv);
                System.out.println("AMC: Fragment shader compilation log(pv) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        int fragmentShaderObject_pf = GLES32.glCreateShader(GLES32.GL_FRAGMENT_SHADER);

        GLES32.glShaderSource(fragmentShaderObject_pf, fragmentShaderSourceCode_pf);

        GLES32.glCompileShader(fragmentShaderObject_pf);

        //using these three variables for error checking
        status[0] = 0;
        infoLogLength[0] = 0;
        szInfoLog = null;

        //get compilation status
        GLES32.glGetShaderiv(fragmentShaderObject_pf, GLES32.GL_COMPILE_STATUS, status, 0);
        if (status[0] == GLES32.GL_FALSE) {
            GLES32.glGetShaderiv(fragmentShaderObject_pf, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetShaderInfoLog(fragmentShaderObject_pf);
                System.out.println("AMC: Fragment shader compilation log(pf) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        // *******************************************
        //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
        // *******************************************
        //per-vertex
        shaderProgramObject_pv = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject_pv, vertexShaderObject_pv);
        GLES32.glAttachShader(shaderProgramObject_pv, fragmentShaderObject_pv);

        //bind shader attribute at a certain index in shader to same index in host program
        GLES32.glBindAttribLocation(shaderProgramObject_pv, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject_pv, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
        GLES32.glLinkProgram(shaderProgramObject_pv);
        int linkStatus[] = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject_pv, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject_pv, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject_pv);
                System.out.println("AMC: shader program link log(pv) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        //get the required uniform location from the shader
        pvUniforms.modelMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uModelMatrix");
        pvUniforms.viewMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uViewMatrix");
        pvUniforms.projectionMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uProjectionMatrix");
        pvUniforms.la = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uLa");
        pvUniforms.ld = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uLd");
        pvUniforms.ls = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uLs");
        pvUniforms.ka = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uKa");
        pvUniforms.kd = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uKd");
        pvUniforms.ks = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uKs");
        pvUniforms.lightPosition = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uLightPosition");
        pvUniforms.materialShininess = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uMaterialShininess");
        pvUniforms.lKeyPressed = GLES32.glGetUniformLocation(shaderProgramObject_pv, "uLKeyPress");

        //per-fragment
        shaderProgramObject_pf = GLES32.glCreateProgram();
        GLES32.glAttachShader(shaderProgramObject_pf, vertexShaderObject_pf);
        GLES32.glAttachShader(shaderProgramObject_pf, fragmentShaderObject_pf);

        //bind shader attribute at a certain index in shader to same index in host program
        GLES32.glBindAttribLocation(shaderProgramObject_pf, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
        GLES32.glBindAttribLocation(shaderProgramObject_pf, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
        GLES32.glLinkProgram(shaderProgramObject_pf);
        linkStatus = new int[1];
        infoLogLength[0] = 0;
        szInfoLog = null;
        GLES32.glGetProgramiv(shaderProgramObject_pf, GLES32.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] == GLES32.GL_FALSE) {
            GLES32.glGetProgramiv(shaderProgramObject_pf, GLES32.GL_INFO_LOG_LENGTH, infoLogLength, 0);
            if (infoLogLength[0] > 0) {
                szInfoLog = GLES32.glGetProgramInfoLog(shaderProgramObject_pf);
                System.out.println("AMC: shader program link log(pf) = "+ szInfoLog);
                uninitialize();
                System.exit(0);
            }
        }

        //get the required uniform location from the shader
        pfUniforms.modelMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uModelMatrix");
        pfUniforms.viewMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uViewMatrix");
        pfUniforms.projectionMatrix = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uProjectionMatrix");
        pfUniforms.la = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uLa");
        pfUniforms.ld = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uLd");
        pfUniforms.ls = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uLs");
        pfUniforms.ka = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uKa");
        pfUniforms.kd = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uKd");
        pfUniforms.ks = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uKs");
        pfUniforms.lightPosition = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uLightPosition");
        pfUniforms.materialShininess = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
        pfUniforms.lKeyPressed = GLES32.glGetUniformLocation(shaderProgramObject_pf, "uLKeyPress");

        // Generate sphere data
        Sphere sphere = new Sphere();
        float sphere_vertices[]=new float[1146];
        float sphere_normals[]=new float[1146];
        float sphere_textures[]=new float[764];
        short sphere_elements[]=new short[2280];

        sphere.getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
        numVertices = sphere.getNumberOfSphereVertices();
        numElements = sphere.getNumberOfSphereElements();
        
        for (int i = 0; i < 24; i++) {
            //vertex array object for array of vertex attributes
            GLES32.glGenVertexArrays(1, vao, i);
            GLES32.glBindVertexArray(vao[i]);
            //position
            GLES32.glGenBuffers(1, vbo_position, i);
            GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position[i]);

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
            GLES32.glGenBuffers(1,vbo_normal,i);
            GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER,vbo_normal[i]);
            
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
            GLES32.glGenBuffers(1,vbo_element,i);
            GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element[i]);
            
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
        }
        // *******************************************

        //light initialize
        light[0] = new Light();
        light[0].ambient[0] = light[0].ambient[1] = light[0].ambient[2] = 0.0f;
        light[0].diffused[0] = light[0].diffused[1] = light[0].diffused[2] = 1.0f;
        light[0].specular[0] = light[0].specular[1] = light[0].specular[2] = 1.0f;
        light[0].position[0] = light[0].position[1] = 0.0f;
        light[0].position[2] = -5.0f;
        light[0].position[3] = 1.0f;

        //depth initialization
        GLES32.glClearDepthf(1.0f);
        GLES32.glEnable(GLES32.GL_DEPTH_TEST);
        GLES32.glDepthFunc(GLES32.GL_LEQUAL);

        //set the clear color
        GLES32.glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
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

        ShaderUniforms uniforms;

        //use shader program object
        if (pv_pfToggle == 0) {
            GLES32.glUseProgram(shaderProgramObject_pv);
            uniforms = pvUniforms;
        }
        else {
            GLES32.glUseProgram(shaderProgramObject_pf);
            uniforms = pfUniforms;
        }

        //transformations
        //analogous to glLoadIdentity() in display for model view matrix
        float modelMatrix[] = new float[16];
        Matrix.setIdentityM(modelMatrix, 0);
        float viewMatrix[] = new float[16];
        Matrix.setIdentityM(viewMatrix, 0);
        float scaleMatrix[] = new float[16];
        Matrix.setIdentityM(scaleMatrix, 0);
        float translationMatrix[] = new float[16];
        float rotationMatrixLight[] = new float[16];
        Matrix.setIdentityM(rotationMatrixLight, 0);

        //light movements
	    float lightRadius = 10.0f;  

        for (int i = 0; i < 24; i++) {
            Matrix.setIdentityM(translationMatrix, 0);
            Matrix.translateM(
                    translationMatrix,
                    0,
                    sphereTranslations[i][0],
                    sphereTranslations[i][1],
                    sphereTranslations[i][2]
            );

            Matrix.setIdentityM(scaleMatrix, 0);
            Matrix.scaleM(scaleMatrix, 0, 0.4f, 0.4f, 0.4f);

            Matrix.multiplyMM(modelMatrix, 0, translationMatrix, 0, scaleMatrix, 0);

            GLES32.glUniformMatrix4fv(uniforms.modelMatrix, 1, false, modelMatrix, 0);
            GLES32.glUniformMatrix4fv(uniforms.viewMatrix, 1, false, viewMatrix, 0);
            GLES32.glUniformMatrix4fv(uniforms.projectionMatrix, 1, false, perspectiveProjectionMatrix, 0);

            float[] lightPosition = new float[4];
            float[] lightFinalPos = new float[4];
            float[] lightInitialPos = {0.0f, 0.0f, lightRadius, 1.0f};

            if (keyPressed == 1) {
                Matrix.setRotateM(rotationMatrixLight, 0, angleForXRotation, 1.0f, 0.0f, 0.0f);
                lightInitialPos = new float[]{0.0f, 0.0f, lightRadius, 1.0f};
            }
            else if (keyPressed == 2) {
                Matrix.setRotateM(rotationMatrixLight, 0, angleForYRotation, 0.0f, 1.0f, 0.0f);
                lightInitialPos = new float[]{lightRadius, 0.0f, 0.0f, 1.0f};
            }
            else if (keyPressed == 3) {
                Matrix.setRotateM(rotationMatrixLight, 0, angleForZRotation, 0.0f, 0.0f, 1.0f);
                lightInitialPos = new float[]{0.0f, lightRadius, 0.0f, 1.0f};
            }

            // Multiply vector by rotation matrix
            Matrix.multiplyMV(lightFinalPos, 0, rotationMatrixLight, 0, lightInitialPos, 0);

            lightPosition[0] = lightFinalPos[0];
            lightPosition[1] = lightFinalPos[1];
            lightPosition[2] = lightFinalPos[2];
            lightPosition[3] = 1.0f;

            if (bLight) {

                GLES32.glUniform3fv(uniforms.la, 1, light[0].ambient, 0);
                GLES32.glUniform3fv(uniforms.ld, 1, light[0].diffused, 0);
                GLES32.glUniform3fv(uniforms.ls, 1, light[0].specular, 0);

                GLES32.glUniform3fv(uniforms.ka, 1, materialAmbient[i], 0);
                GLES32.glUniform3fv(uniforms.kd, 1, materialDiffused[i], 0);
                GLES32.glUniform3fv(uniforms.ks, 1, materialSpecular[i], 0);

                GLES32.glUniform1f(uniforms.materialShininess, materialShininess[i]);
                GLES32.glUniform4fv(uniforms.lightPosition, 1, lightPosition, 0);

                GLES32.glUniform1i(uniforms.lKeyPressed, 1);
            }
            else {
                GLES32.glUniform1i(uniforms.lKeyPressed, 0);
            }

            GLES32.glBindVertexArray(vao[i]);
            GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
            GLES32.glDrawElements(GLES32.GL_TRIANGLES, numElements, GLES32.GL_UNSIGNED_SHORT, 0);
            GLES32.glBindVertexArray(0);
        }

        // Unbind shader program
        GLES32.glUseProgram(0);

        requestRender(); //same as swapbuffer
    }

    private void update() {
        //code
        if (bLight)
        {
            if (keyPressed == 1)
                angleForXRotation += 1.0f;
            else if (keyPressed == 2)
                angleForYRotation += 1.0f;
            else if (keyPressed == 3)
                angleForZRotation += 1.0f;

            if (angleForXRotation >= 360.0f) angleForXRotation -= 360.0f;
            if (angleForYRotation >= 360.0f) angleForYRotation -= 360.0f;
            if (angleForZRotation >= 360.0f) angleForZRotation -= 360.0f;
        }
    }

    private void uninitialize() {
        //code
        for (int i = 0; i < 24; i++) {
            // free vbo of normal
            if (vbo_normal[i] != 0) {
                GLES32.glDeleteBuffers(1, vbo_normal, 0);
                vbo_normal[i] = 0;
            }
            // free vbo of element
            if (vbo_element[i] != 0) {
                GLES32.glDeleteBuffers(1, vbo_element, 0);
                vbo_element[i] = 0;
            }
            //free vbo of position
            if (vbo_position[i] != 0) {
                GLES32.glDeleteBuffers(1, vbo_position, 0);
                vbo_position[i] = 0;
            }
            //free vao
            if (vao[i] != 0) {
                GLES32.glDeleteVertexArrays(1, vao, 0);
                vao[i] = 0;
            }
        }

        // delete/detach shader objects and delete shader program object
        if (shaderProgramObject_pv > 0) {
            int shaderCount[] = new int[1];
			int shaderNumber[] = new int[1];
			GLES32.glUseProgram(shaderProgramObject_pv);
			//get the number of attached shaders
			GLES32.glGetProgramiv(shaderProgramObject_pv, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
			for(int i = 0; i < shaderCount[0]; i++){
				shaderNumber[0] = 0;
				//get the shader at index 'i'
				GLES32.glGetAttachedShaders(shaderProgramObject_pv, shaderCount[0], null, 0, shaderNumber, 0);
				//detach the shader
				GLES32.glDetachShader(shaderProgramObject_pv, shaderNumber[0]);
				//delete the shader
				GLES32.glDeleteShader(shaderNumber[0]);
				shaderNumber[0] = 0;
			}
			GLES32.glUseProgram(0);
			//delete the program object
			GLES32.glDeleteProgram(shaderProgramObject_pv);
			shaderProgramObject_pv = 0;

        }
        if (shaderProgramObject_pf > 0) {
            int shaderCount[] = new int[1];
			int shaderNumber[] = new int[1];
			GLES32.glUseProgram(shaderProgramObject_pf);
			//get the number of attached shaders
			GLES32.glGetProgramiv(shaderProgramObject_pf, GLES32.GL_ATTACHED_SHADERS, shaderCount, 0);
			for(int i = 0; i < shaderCount[0]; i++){
				shaderNumber[0] = 0;
				//get the shader at index 'i'
				GLES32.glGetAttachedShaders(shaderProgramObject_pf, shaderCount[0], null, 0, shaderNumber, 0);
				//detach the shader
				GLES32.glDetachShader(shaderProgramObject_pf, shaderNumber[0]);
				//delete the shader
				GLES32.glDeleteShader(shaderNumber[0]);
				shaderNumber[0] = 0;
			}
			GLES32.glUseProgram(0);
			//delete the program object
			GLES32.glDeleteProgram(shaderProgramObject_pf);
			shaderProgramObject_pf = 0;

        }
    }
}