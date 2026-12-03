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
//image texture
import android.graphics.BitmapFactory;
import android.graphics.Bitmap;
import android.opengl.GLUtils;
  
public class GLESView extends GLSurfaceView implements GLSurfaceView.Renderer, OnGestureListener, OnDoubleTapListener
{
    private Context context;
    //shader related variables
    private int shaderProgramObject = 0;
    private int vao[] = new int[1];
    private int vbo_position[] = new int[1];
    private int vbo_texcoord[] = new int[1];
    private int mvpMatrixUniform = 0;
    private float perspectiveProjectionMatrix[] = new float[16];

    //Texture variable
    private int textureSmiley[] = new int[1];
    private int textureSamplerUniform = 0;

    private float textureOptions[][][] = {
        {{0.5f, 0.0f}, {0.5f, 0.5f}, {0.0f, 0.5f}, {0.0f, 0.0f}},
        {{1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}, {0.0f, 0.0f}},
        {{2.0f, 0.0f}, {2.0f, 2.0f}, {0.0f, 2.0f}, {0.0f, 0.0f}},
        {{0.55f, 0.5f}, {0.45f, 0.5f}, {0.45f, 0.4f}, {0.55f, 0.4f}}
    };

    private float textureCoord[][] = new float[4][2];

    // Texture control variables
    private int gbUpdateTexture = 5;
    private boolean gbTextureEnabled = false;
    private int keypressUniform = 0;

    private GestureDetector gestureDetector;
    public GLESView(Context _context) {
        super(_context);
        context = _context; //convention/recommended, is not used anywhere
        //initialization of opengl es
        setEGLContextClientVersion(3); 
        setRenderer(this);
        setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);

        // Initialize texture coordinates with option 2 (default full texture)
        for(int i = 0; i < 4; i++) {
            textureCoord[i][0] = textureOptions[1][i][0];
            textureCoord[i][1] = textureOptions[1][i][1];
        }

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
        // Use single tap to cycle through texture options
        gbUpdateTexture++;
        if(gbUpdateTexture > 4) {
            gbUpdateTexture = 1;
            gbTextureEnabled = true;
        } else if(gbUpdateTexture >= 1 && gbUpdateTexture <= 4) {
            gbTextureEnabled = true;
        }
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
            "uniform mediump int uKeypress;\n" +
            "in vec2 out_texcoord;\n" +
            "uniform sampler2D uTextureSampler;\n"+
            "out vec4 FragColor;\n"+
            "void main(void) \n"+
            "{\n"+
            "if(uKeypress != 1 && uKeypress != 2 && uKeypress != 3 && uKeypress != 4) {\n"+
            "FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);\n"+
            "} else {\n"+
            "FragColor = texture(uTextureSampler, out_texcoord);\n"+
            "}\n"+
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
        keypressUniform = GLES32.glGetUniformLocation(shaderProgramObject, "uKeypress");
        //provide vertex position, color, normal, texcoord...
        final float rectangle_position[] = new float[]{
            -1.0f, 1.0f, 0.0f,
            -1.0f, -1.0f, 0.0f,
            1.0f, -1.0f, 0.0f,
            1.0f, 1.0f, 0.0f,
        };
        //vertex array object for array of vertex attributes
        GLES32.glGenVertexArrays(1, vao, 0);
        GLES32.glBindVertexArray(vao[0]);
        //position
        GLES32.glGenBuffers(1, vbo_position, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_position[0]);

        //create a native buffer suitable for native io but for java
        //*4 to convert to float byte size
        java.nio.ByteBuffer byteBuffer = java.nio.ByteBuffer.allocateDirect(rectangle_position.length * 4);
        //to check byte order BigIndian/LittleIndian order 
        byteBuffer.order(java.nio.ByteOrder.nativeOrder());
        //convert byte buffer to float buffer
        java.nio.FloatBuffer rectanglePositionBuffer = byteBuffer.asFloatBuffer();
        // fill our data in in this float buffer
        rectanglePositionBuffer.put(rectangle_position);
        rectanglePositionBuffer.position(0);

        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, rectangle_position.length * 4, rectanglePositionBuffer, GLES32.GL_STATIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        //texcoord
        GLES32.glGenBuffers(1, vbo_texcoord, 0);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_texcoord[0]);
        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, 4 * 2 * 4, null, GLES32.GL_DYNAMIC_DRAW);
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

         // load textures
        textureSmiley[0] = loadGLTexture(R.raw.smiley);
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

        //transformations
        //analogous to glLoadIdentity() in display for model view matrix
        float modelViewMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewMatrix, 0);
        float translationMatrix[] = new float[16];
        Matrix.setIdentityM(translationMatrix, 0);

        Matrix.translateM(translationMatrix, 0, 0.0f, 0.0f, -3.0f);
        modelViewMatrix = translationMatrix;
        float modelViewProjectionMatrix[] = new float[16];
        Matrix.setIdentityM(modelViewProjectionMatrix, 0);

        Matrix.multiplyMM(modelViewProjectionMatrix, 0, perspectiveProjectionMatrix, 0, modelViewMatrix, 0);

        //send this matrix to the shader in uniform
        GLES32.glUniformMatrix4fv(mvpMatrixUniform, 1, false, modelViewProjectionMatrix, 0);
        // bind the texture
        GLES32.glActiveTexture(GLES32.GL_TEXTURE0);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, textureSmiley[0]);
        GLES32.glUniform1i(textureSamplerUniform, 0);
        GLES32.glUniform1i(keypressUniform, gbUpdateTexture);
        //bind with vao
        GLES32.glBindVertexArray(vao[0]);

        // Update texture coordinates dynamically
        float rectangle_texcoord[] = new float[8];
        rectangle_texcoord[0] = textureCoord[0][0];
        rectangle_texcoord[1] = textureCoord[0][1];
        rectangle_texcoord[2] = textureCoord[1][0];
        rectangle_texcoord[3] = textureCoord[1][1];
        rectangle_texcoord[4] = textureCoord[2][0];
        rectangle_texcoord[5] = textureCoord[2][1];
        rectangle_texcoord[6] = textureCoord[3][0];
        rectangle_texcoord[7] = textureCoord[3][1];

        ByteBuffer byteBuffer = ByteBuffer.allocateDirect(rectangle_texcoord.length * 4);
        byteBuffer.order(ByteOrder.nativeOrder());
        FloatBuffer rectangleTexCoordBuffer = byteBuffer.asFloatBuffer();
        rectangleTexCoordBuffer.put(rectangle_texcoord);
        rectangleTexCoordBuffer.position(0);

        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, vbo_texcoord[0]);
        GLES32.glBufferData(GLES32.GL_ARRAY_BUFFER, rectangle_texcoord.length * 4, rectangleTexCoordBuffer, GLES32.GL_DYNAMIC_DRAW);
        GLES32.glVertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, GLES32.GL_FLOAT, false, 0, 0);
        GLES32.glEnableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_TEXCOORD);
        GLES32.glBindBuffer(GLES32.GL_ARRAY_BUFFER, 0);

        //draw the vertex arrays
        GLES32.glDrawArrays(GLES32.GL_TRIANGLE_FAN, 0, 4);
        GLES32.glBindTexture(GLES32.GL_TEXTURE_2D, 0);
        //unbind with vao
        GLES32.glBindVertexArray(0);
        //un-use shader program object
        GLES32.glUseProgram(0);

        requestRender(); //same as swapbuffer
    }

    private void update() {
        //code
        // Update texture coordinates based on selected option
        switch (gbUpdateTexture) {
            case 1:
                for(int i = 0; i < 4; i++) {
                    textureCoord[i][0] = textureOptions[0][i][0];
                    textureCoord[i][1] = textureOptions[0][i][1];
                }
                break;
            case 2:
                for(int i = 0; i < 4; i++) {
                    textureCoord[i][0] = textureOptions[1][i][0];
                    textureCoord[i][1] = textureOptions[1][i][1];
                }
                break;
            case 3:
                for(int i = 0; i < 4; i++) {
                    textureCoord[i][0] = textureOptions[2][i][0];
                    textureCoord[i][1] = textureOptions[2][i][1];
                }
                break;
            case 4:
                for(int i = 0; i < 4; i++) {
                    textureCoord[i][0] = textureOptions[3][i][0];
                    textureCoord[i][1] = textureOptions[3][i][1];
                }
                break;
            default:
                // Keep current texture coordinates
                break;
        }

        // Enable/disable texture
        if (gbTextureEnabled) {
            GLES32.glEnable(GLES32.GL_TEXTURE_2D);
        } else {
            GLES32.glDisable(GLES32.GL_TEXTURE_2D);
        }
    }

    private void uninitialize() {
        //code
        //texture cleanup
        if (textureSmiley[0] > 0) {
            GLES32.glDeleteTextures(1, textureSmiley, 0);
            textureSmiley[0] = 0;
        }
        // free vbo of texcoord
        if (vbo_texcoord[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_texcoord, 0);
            vbo_texcoord[0] = 0;
        }
        //free vbo of position
        if (vbo_position[0] > 0) {
            GLES32.glDeleteBuffers(1, vbo_position, 0);
            vbo_position[0] = 0;
        }
        //free vao
        if (vao[0] > 0) {
            GLES32.glDeleteVertexArrays(1, vao, 0);
            vao[0] = 0;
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