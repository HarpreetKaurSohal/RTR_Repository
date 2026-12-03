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
    private Context context;

    //shader related variables
    private int shaderProgramObject = 0;
    private int vao[] = new int[3];
    private int vbo_position[] = new int[3];
    private int vbo_normal[] = new int[3];
    private int vbo_element[] = new int[3];
    private int mvpMatrixUniform = 0;
    private int sphereColorUniform = 0;
    private int numElements = 0;
    private int numVertices = 0;
    private float perspectiveProjectionMatrix[] = new float[16];

    //robotic arm related variables
    int shoulder = 0;
    int elbow = 0;
    int wrist = 0;
    private int toggleSwitch = 0;
    private boolean rotate = false;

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
        if (toggleSwitch < 3)
            toggleSwitch++;
        else
            toggleSwitch = 0;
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
        rotate = !rotate;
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
            "void main(void)\n"+
            "{\n"+
            "gl_Position = uMVPMatrix*aPosition;\n"+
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
            "out vec4 FragColor;\n"+
            "uniform vec3 uSphereColor;"+
            "void main(void) \n"+
            "{\n"+
            "FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f) * vec4(uSphereColor, 1.0f);\n"+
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
	    sphereColorUniform = GLES32.glGetUniformLocation(shaderProgramObject, "uSphereColor");
        
        // Generate sphere data
        Sphere sphere = new Sphere();
        float sphere_vertices[]=new float[1146];
        float sphere_normals[]=new float[1146];
        float sphere_textures[]=new float[764];
        short sphere_elements[]=new short[2280];

        sphere.getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
        numVertices = sphere.getNumberOfSphereVertices();
        numElements = sphere.getNumberOfSphereElements();
        
        for (int i = 0; i < 3; i++) {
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

        //depth initialization
        GLES32.glClearDepthf(1.0f);
        GLES32.glEnable(GLES32.GL_DEPTH_TEST);
        GLES32.glDepthFunc(GLES32.GL_LEQUAL);

        //set the clear color
        GLES32.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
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

        //use shader program object
        GLES32.glUseProgram(shaderProgramObject);

        //transformations
        float modelViewMatrix[] = new float[16];
        float commonTranslationMatrix[] = new float[16];
        float translationMatrix[] = new float[16];
        float shoulderMatrixStack[] = new float[16];
        float elbowMatrixStack[] = new float[16];
        float wristMatrixStack[] = new float[16];
        float scaleMatrix[] = new float[16];
        float shoulderRotationMatrix[] = new float[16];
        float elbowRotationMatrix[] = new float[16];
        float wristRotationMatrix[] = new float[16];

        float shoulderMatrix[] = new float[16];
        float elbowMatrix[] = new float[16];
        float wristMatrix[] = new float[16];

        Matrix.setIdentityM(modelViewMatrix,0);
        Matrix.setIdentityM(commonTranslationMatrix,0);
        Matrix.setIdentityM(translationMatrix,0);
        Matrix.setIdentityM(shoulderMatrixStack,0);
        Matrix.setIdentityM(elbowMatrixStack,0);
        Matrix.setIdentityM(wristMatrixStack,0);
        Matrix.setIdentityM(scaleMatrix,0);
        Matrix.setIdentityM(shoulderRotationMatrix,0);
        Matrix.setIdentityM(elbowRotationMatrix,0);
        Matrix.setIdentityM(wristRotationMatrix,0);

        Matrix.setIdentityM(shoulderMatrix,0);
        Matrix.setIdentityM(elbowMatrix,0);
        Matrix.setIdentityM(wristMatrix,0);
   
        Matrix.translateM(commonTranslationMatrix,0,0.0f,0.0f,-15.0f);
        
        GLES32.glUniform3f(sphereColorUniform,0.5f,0.35f,0.05f);

        //shoulder
        Matrix.setIdentityM(shoulderRotationMatrix,0);
        Matrix.rotateM(shoulderRotationMatrix,0,(float)shoulder,0.0f,0.0f,1.0f);

        Matrix.setIdentityM(translationMatrix,0);
        Matrix.translateM(translationMatrix,0,0.5f,0.0f,0.0f);

        Matrix.multiplyMM(shoulderMatrixStack,0,shoulderRotationMatrix,0,translationMatrix,0);

        Matrix.setIdentityM(scaleMatrix,0);
        Matrix.scaleM(scaleMatrix,0,1.0f,0.4f,0.4f);

        float tempMatrix1[] = new float[16];

        Matrix.multiplyMM(tempMatrix1,0,commonTranslationMatrix,0,shoulderMatrixStack,0);
        Matrix.multiplyMM(modelViewMatrix,0,tempMatrix1,0,scaleMatrix,0);

        Matrix.multiplyMM(shoulderMatrix,0,perspectiveProjectionMatrix,0,modelViewMatrix,0);

        GLES32.glUniformMatrix4fv(mvpMatrixUniform,1,false,shoulderMatrix,0);

        GLES32.glBindVertexArray(vao[0]);
        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element[0]);
        GLES32.glDrawElements(GLES32.GL_TRIANGLES,numElements,GLES32.GL_UNSIGNED_SHORT,0);
        GLES32.glBindVertexArray(0);

        //elbow
        Matrix.setIdentityM(elbowRotationMatrix,0);
        Matrix.rotateM(elbowRotationMatrix,0,(float)elbow,0.0f,0.0f,1.0f);

        float tempMatrix2[] = new float[16];
        float tempMatrix3[] = new float[16];

        Matrix.setIdentityM(translationMatrix,0);
        Matrix.translateM(translationMatrix,0,0.5f,0.0f,0.0f);

        Matrix.multiplyMM(tempMatrix1,0,shoulderMatrixStack,0,translationMatrix,0);
        Matrix.multiplyMM(tempMatrix2,0,tempMatrix1,0,elbowRotationMatrix,0);

        Matrix.setIdentityM(translationMatrix,0);
        Matrix.translateM(translationMatrix,0,0.4f,0.0f,0.0f);

        Matrix.multiplyMM(elbowMatrixStack,0,tempMatrix2,0,translationMatrix,0);

        Matrix.setIdentityM(scaleMatrix,0);
        Matrix.scaleM(scaleMatrix,0,0.8f,0.3f,0.3f);

        Matrix.multiplyMM(tempMatrix3,0,commonTranslationMatrix,0,elbowMatrixStack,0);
        Matrix.multiplyMM(modelViewMatrix,0,tempMatrix3,0,scaleMatrix,0);

        Matrix.multiplyMM(elbowMatrix,0,perspectiveProjectionMatrix,0,modelViewMatrix,0);

        GLES32.glUniformMatrix4fv(mvpMatrixUniform,1,false,elbowMatrix,0);

        GLES32.glBindVertexArray(vao[1]);
        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element[1]);
        GLES32.glDrawElements(GLES32.GL_TRIANGLES,numElements,GLES32.GL_UNSIGNED_SHORT,0);
        GLES32.glBindVertexArray(0);

        //wrist
        Matrix.setIdentityM(wristRotationMatrix,0);
        Matrix.rotateM(wristRotationMatrix,0,(float)wrist,0.0f,0.0f,1.0f);

        Matrix.setIdentityM(translationMatrix,0);
        Matrix.translateM(translationMatrix,0,0.4f,0.0f,0.0f);

        Matrix.multiplyMM(tempMatrix1,0,elbowMatrixStack,0,translationMatrix,0);
        Matrix.multiplyMM(tempMatrix2,0,tempMatrix1,0,wristRotationMatrix,0);

        Matrix.setIdentityM(translationMatrix,0);
        Matrix.translateM(translationMatrix,0,0.3f,0.0f,0.0f);

        Matrix.multiplyMM(wristMatrixStack,0,tempMatrix2,0,translationMatrix,0);

        Matrix.setIdentityM(scaleMatrix,0);
        Matrix.scaleM(scaleMatrix,0,0.6f,0.2f,0.2f);

        Matrix.multiplyMM(tempMatrix3,0,commonTranslationMatrix,0,wristMatrixStack,0);
        Matrix.multiplyMM(modelViewMatrix,0,tempMatrix3,0,scaleMatrix,0);

        Matrix.multiplyMM(wristMatrix,0,perspectiveProjectionMatrix,0,modelViewMatrix,0);

        GLES32.glUniformMatrix4fv(mvpMatrixUniform,1,false,wristMatrix,0);

        GLES32.glBindVertexArray(vao[2]);
        GLES32.glBindBuffer(GLES32.GL_ELEMENT_ARRAY_BUFFER,vbo_element[2]);
        GLES32.glDrawElements(GLES32.GL_TRIANGLES,numElements,GLES32.GL_UNSIGNED_SHORT,0);
        GLES32.glBindVertexArray(0);

        //un-use shader program object
        GLES32.glUseProgram(0);

        requestRender(); //same as swapbuffer
    }

    private void update() {
        //code
        if (rotate) {
            if (toggleSwitch == 0) {
                shoulder = (shoulder + 6) % 360;
            } else if (toggleSwitch == 1) {
                elbow = (elbow + 6) % 360;
            } else {
                wrist = (wrist + 6) % 360;
            }
        }
    }

    private void uninitialize() {
        //code
        for (int i = 0; i < 3; i++) {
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