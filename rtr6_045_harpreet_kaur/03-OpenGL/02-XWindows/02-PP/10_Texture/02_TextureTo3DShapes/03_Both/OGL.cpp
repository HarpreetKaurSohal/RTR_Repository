//standard headers
#include<stdio.h>
#include<stdlib.h> //for exit
#include<memory.h> //for memset

//xlib headers
#include<X11/Xlib.h> //for all xlib APIs
#include<X11/Xutil.h> 
#include<X11/XKBlib.h> //keyboard related xlib api

//opengl related headers
#include<GL/glew.h> //this should be included above gl.h always
#include<GL/gl.h>
#include<GL/glx.h> //for bridging api 
#include<SOIL/SOIL.h>

#include "vmath.h"
using namespace vmath;

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global variables
Display *hk_gpDisplay = NULL;
XVisualInfo *hk_visualInfo = NULL;
Window hk_window;
Colormap hk_colormap;
Bool hk_bFullscreen = False;
char hk_gszLogFileName[] = "Log.txt";
FILE* hk_gpFile = NULL;
Bool hk_bActiveWindow = False;

typedef GLXContext (*glXCreateContextAttribsARBProc) (Display*, GLXFBConfig, GLXContext, Bool, const int*);
glXCreateContextAttribsARBProc glXCreateContextAttribsARB = NULL;
GLXFBConfig glxFBConfig;

//opengl related variable
GLXContext hk_glxContext = NULL;

//shader related variables
GLuint hk_shaderProgramObject = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
    AMC_ATTRIBUTE_TEXCOORD
};

GLuint vao_pyramid = 0;
GLuint vao_cube = 0;
GLuint vbo_position_pyramid = 0;
GLuint vbo_position_cube = 0;
GLuint vbo_texcoord_pyramid = 0;
GLuint vbo_texcoord_cube = 0;

GLuint mvpMatrixUniform = 0;

mat4 perspectiveProjectionMatrix;

//Rotation angles
GLfloat anglePyramid = 0.0f;
GLfloat angleCube = 0.0f;

//Texture variable
GLuint textureStone;
GLuint textureKundali;
GLuint textureSamplerUniform = 0;


int main(void) {
    //function declarations
    void toggleFullscreen(void);
    int initialize(void);
    void resize(int, int);
    void display(void);
    void update(void);
    void uninitialize(void);

    //variable declarations
    int defaultScreen;
    int defaultDepth;
    XSetWindowAttributes windowAttributes;
    Atom windowManagerDeleteAtom;
    XEvent event;
    Screen *screen = NULL;
    int screenWidth, screenHeight;
    KeySym keySym;
    char keys[26]; //although we need only 0th index conventionally the aray size is equal to size of albhabets either small or big
    Bool bDone = False;
    
    //variables to convert ffp to pp
    GLXFBConfig *pGlxFBConfig = NULL;
    GLXFBConfig bestGlxFBConfig;
    XVisualInfo *pXVisualInfo = NULL;
    int iNumFBConfigs;

      //code
    //create File and check if created - MOVED TO TOP
	hk_gpFile = fopen(hk_gszLogFileName, "w");
	if (hk_gpFile == NULL)
	{
		printf("Log file creation failed!");
		exit(EXIT_FAILURE); 
	}
	else
	{
		fprintf(hk_gpFile, "Program started successfully!\n");
	}

    //xclient connects with xserver - MOVED BEFORE FB CONFIG
    hk_gpDisplay = XOpenDisplay(NULL);
    if(hk_gpDisplay == NULL) {
        fprintf(hk_gpFile, "Connection to xServer failed!\n");
        uninitialize();
        exit(EXIT_FAILURE);
    }

    //create the default screen object
    defaultScreen = XDefaultScreen(hk_gpDisplay);

    //get default depth
    defaultDepth = XDefaultDepth(hk_gpDisplay, defaultScreen);

    int framebufferAttributes[] = 
        {
            GLX_X_RENDERABLE, True,
            GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT,
            GLX_RENDER_TYPE, GLX_RGBA_BIT,
            GLX_X_VISUAL_TYPE, GLX_TRUE_COLOR,
            GLX_DOUBLEBUFFER, True,
            GLX_RED_SIZE, 8,
            GLX_GREEN_SIZE, 8,
            GLX_BLUE_SIZE, 8,
            GLX_ALPHA_SIZE, 8,
            GLX_DEPTH_SIZE, 24,
            GLX_STENCIL_SIZE, 8,
            None
        };
    
    //GET FB CONFIGS
    pGlxFBConfig = glXChooseFBConfig(hk_gpDisplay, defaultScreen, framebufferAttributes, &iNumFBConfigs);
    if(pGlxFBConfig == NULL) {
        fprintf(hk_gpFile, "Choose fb config failed!\n");
        uninitialize();
        exit(EXIT_FAILURE);
    } else {
        fprintf(hk_gpFile, "Found number of fbConfigs= %d\n", iNumFBConfigs);
    }

    //best fb config
    int indexOfBestFBConfig = -1, indexOfWorstFBConfig = -1;
    int bestNumbOfSamples = -1, worstNumberOfSamples = 999;
    for(int i = 0; i<iNumFBConfigs; i++) {
        pXVisualInfo = glXGetVisualFromFBConfig(hk_gpDisplay, pGlxFBConfig[i]);
        if(pXVisualInfo) {
            int sampleBuffer, samples;
            glXGetFBConfigAttrib(hk_gpDisplay, pGlxFBConfig[i], GLX_SAMPLE_BUFFERS, &sampleBuffer);
            glXGetFBConfigAttrib(hk_gpDisplay, pGlxFBConfig[i], GLX_SAMPLES, &samples);
            if(indexOfBestFBConfig < 0 || sampleBuffer && samples > bestNumbOfSamples) {
                indexOfBestFBConfig = i;
                bestNumbOfSamples = samples;
            } 
            if(indexOfWorstFBConfig < 0 || !sampleBuffer || samples < worstNumberOfSamples) {
                indexOfWorstFBConfig = i;
                worstNumberOfSamples = samples;
            }
            XFree(pXVisualInfo);
        }
    }
    bestGlxFBConfig = pGlxFBConfig[indexOfBestFBConfig];

    //set the global glx fbconfig
    glxFBConfig = bestGlxFBConfig;
    
    XFree(pGlxFBConfig);

    //choosing best fb config we create visual info
    hk_visualInfo = glXGetVisualFromFBConfig(hk_gpDisplay, glxFBConfig);

    //set hk_window attributes
    memset((void*)&windowAttributes, 0, sizeof(XSetWindowAttributes));
    windowAttributes.border_pixel = 0;
    windowAttributes.background_pixmap = 0;
    windowAttributes.background_pixel = XBlackPixel(hk_gpDisplay, hk_visualInfo->screen);
    windowAttributes.colormap = XCreateColormap(
                                    hk_gpDisplay, 
                                    XRootWindow(hk_gpDisplay, hk_visualInfo->screen),
                                    hk_visualInfo->visual,
                                    AllocNone);
    windowAttributes.event_mask = KeyPressMask | ButtonPressMask | FocusChangeMask | StructureNotifyMask | ExposureMask;
    hk_colormap = windowAttributes.colormap;

    //create the hk_window
    hk_window = XCreateWindow(
        hk_gpDisplay,
        XRootWindow(hk_gpDisplay, hk_visualInfo->screen),
        0,
        0,
        WIN_WIDTH,
        WIN_HEIGHT,
        0,
        hk_visualInfo->depth,
        InputOutput,
        hk_visualInfo->visual,
        CWBorderPixel | CWBackPixel | CWEventMask | CWColormap,
        &windowAttributes
    );
    if(!hk_window) {
        fprintf(hk_gpFile, "Failed to create hk_window!");
        uninitialize();
        exit(EXIT_FAILURE);
    }

    //create atom for hk_window manager to destroy the hk_window
    windowManagerDeleteAtom = XInternAtom(hk_gpDisplay, "WM_DELETE_WINDOW", True);
    XSetWMProtocols(hk_gpDisplay, hk_window, &windowManagerDeleteAtom, 1);

    //set hk_window title
    XStoreName(hk_gpDisplay, hk_window, "Harpreet Kaur Sohal");

    //map the hk_window to show it
    XMapWindow(hk_gpDisplay, hk_window);

    //centering the hk_window
    screen = XScreenOfDisplay(hk_gpDisplay, hk_visualInfo->screen);
    screenWidth = XWidthOfScreen(screen);
    screenHeight = XHeightOfScreen(screen);
    XMoveWindow(hk_gpDisplay, hk_window, screenWidth/2-WIN_WIDTH/2, screenHeight/2-WIN_HEIGHT/2);

    int iResult = initialize();
    if(iResult == -1)
    {
        uninitialize();
        exit(EXIT_FAILURE);
    } else {
        fprintf(hk_gpFile, "Initialization succeeded!\n");
    }

    //game loop
    while(bDone == False) 
    {
        while(XPending(hk_gpDisplay)) {
        XNextEvent(hk_gpDisplay, &event);

        switch(event.type) {
            case MapNotify: 
                break;
            case FocusIn:
                hk_bActiveWindow = True;
                break;
            case FocusOut:
                hk_bActiveWindow = False;
                break;
            case ConfigureNotify:
                resize(event.xconfigure.width, event.xconfigure.height);
                break;
            case KeyPress: 
                //for escape key
                keySym = XkbKeycodeToKeysym(hk_gpDisplay, event.xkey.keycode, 0, 0); 
                switch(keySym) {
                    case XK_Escape: 
                        bDone = True;
                        break;
                    default: break;
                }
                //for alphabetic keypress
                XLookupString(&event.xkey, keys, sizeof(keys), NULL, NULL);
                switch(keys[0]) {
                    case 'F':
                    case 'f':
                    if(hk_bFullscreen) {
                        toggleFullscreen();
                        hk_bFullscreen = True;
                    } else {
                        toggleFullscreen();
                        hk_bFullscreen = False;
                    }
                    break;
                    default: break;
                }
                break;
            case ButtonPress:
                break;
            case Expose:
                break;
            case 33: 
                bDone = True;
                break;
            default: break;
        }
    }

        //rendering
        if(hk_bActiveWindow == True)
        {
            display();
            update();
        } 
    }

    uninitialize();

    return 0;
}

void toggleFullscreen(void)
{
    //variable declaration
    Atom windowManagerNormalStateAtom = XInternAtom(hk_gpDisplay, "_NET_WM_STATE", False);
    Atom windowManagerFullscreenStateAtom = XInternAtom(hk_gpDisplay, "_NET_WM_STATE_FULLSCREEN", False);
    XEvent event;

    //code
    memset((void*)&event, 0, sizeof(XEvent));
    event.type = ClientMessage;
    event.xclient.window = hk_window;
    event.xclient.message_type = windowManagerNormalStateAtom;
    event.xclient.format = 32;
    event.xclient.data.l[0] = hk_bFullscreen ? 0 : 1;
    event.xclient.data.l[1] = windowManagerFullscreenStateAtom;

    //send above event to xServer
    XSendEvent(
        hk_gpDisplay,
        XRootWindow(hk_gpDisplay, hk_visualInfo->screen),
        False,
        SubstructureNotifyMask,
        &event
        );
}

int initialize(void)
{
    //function declaration
    void printGLInfo(void);
    void uninitialize(void);
    Bool loadGLTexture(GLuint*, const char*);

    GLenum glewResult;

    //code
    //get function pointer
    glXCreateContextAttribsARB = (glXCreateContextAttribsARBProc)glXGetProcAddressARB((const GLubyte*)"glXCreateContextAttribsARB");

    //declare attribs array
    int attribs[] = {
        GLX_CONTEXT_MAJOR_VERSION_ARB, 4,
        GLX_CONTEXT_MINOR_VERSION_ARB, 6,
        GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_CORE_PROFILE_BIT_ARB,
        None,
    };

    hk_glxContext = glXCreateContextAttribsARB(hk_gpDisplay, glxFBConfig, 0, True, attribs);
    if(!hk_glxContext)
    {
        //declare attribs array
        int attribs[] = {
            GLX_CONTEXT_MAJOR_VERSION_ARB, 1,
            GLX_CONTEXT_MINOR_VERSION_ARB, 0,
            None,
        };

        hk_glxContext = glXCreateContextAttribsARB(hk_gpDisplay, glxFBConfig, 0, True, attribs);

        fprintf(hk_gpFile, "glXCreateContextAttribsARB failed to create glx context. Cannot get opengl context 4.6 but recieved lesser context(1.0).\n");
    } else {
        fprintf(hk_gpFile, "Got opengl context 4.6 successfully.\n");
    }

    if(!hk_glxContext) {
        fprintf(hk_gpFile, "Failed to create any OpenGL context!\n");
        return -1;
    }

    Bool result = glXMakeCurrent(hk_gpDisplay, hk_window, hk_glxContext);
    if(!result) {
        fprintf(hk_gpFile, "glXMakeCurrent failed!\n");
        return -1;
    }

     //initialize glew
	glewResult = glewInit();
	if (glewResult != GLEW_OK) {
		fprintf(hk_gpFile, "glew Init Failed!\n");
		return -6;
	}

    //print opengl info
	printGLInfo();

    //VERTEX SHADER
	// *******************************************
	//GLSL version 4.60 * 100 = 460
	const GLchar* vertexShaderSourceCode =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"uniform mat4 uMVPMatrix;\n" \
		"in vec2 aTexCoord;\n" \
		"out vec2 out_texcoord;\n" \
		"void main(void) {\n" \
		"gl_Position = uMVPMatrix*aPosition;\n" \
		"out_texcoord = aTexCoord;\n" \
		"}\n";

	GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSourceCode, NULL);

	glCompileShader(vertexShaderObject);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status
	glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
	}
	// *******************************************

	//FRAGMENT SHADER
	// *******************************************
	const GLchar* fragmentShaderSourceCode =
		"#version 460 core\n" \
		"in vec2 out_texcoord;\n" \
		"uniform sampler2D uTextureSampler;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = texture(uTextureSampler, out_texcoord);\n" \
		"}\n";

	GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSourceCode, NULL);

	glCompileShader(fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
	}
	// *******************************************

	//CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	// *******************************************
	hk_shaderProgramObject = glCreateProgram();
	glAttachShader(hk_shaderProgramObject, vertexShaderObject);
	glAttachShader(hk_shaderProgramObject, fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(hk_shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(hk_shaderProgramObject, AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
    glLinkProgram(hk_shaderProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(hk_shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(hk_shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(hk_shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
        return -9;
	}
    //get the required uniform location from the shader
	mvpMatrixUniform = glGetUniformLocation(hk_shaderProgramObject, "uMVPMatrix");
    textureSamplerUniform = glGetUniformLocation(hk_shaderProgramObject, "uTextureSampler");
	//provide vertex position, color, normal, texcoord...
	const GLfloat pyramid_position[] =
	{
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
	const GLfloat cube_position[] =
	{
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
	const GLfloat pyramid_texcoord[] =
	{
		// front
		0.5, 1.0, // front-top
		0.0, 0.0, // front-left
		1.0, 0.0, // front-right

		// right
		0.5, 1.0, // right-top
		1.0, 0.0, // right-left
		0.0, 0.0, // right-right

		// back
		0.5, 1.0, // back-top
		0.0, 0.0, // back-left
		1.0, 0.0, // back-right

		// left
		0.5, 1.0, // left-top
		1.0, 0.0, // left-left
		0.0, 0.0, // left-right
	};

	const GLfloat cube_texcoord[] =
	{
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
	//PYRAMID
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao_pyramid);
	glBindVertexArray(vao_pyramid);
	//position
	glGenBuffers(1, &vbo_position_pyramid);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_pyramid);
	glBufferData(GL_ARRAY_BUFFER, sizeof(pyramid_position), pyramid_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//texcoord
	glGenBuffers(1, &vbo_texcoord_pyramid);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord_pyramid);
	glBufferData(GL_ARRAY_BUFFER, sizeof(pyramid_texcoord), pyramid_texcoord, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	//CUBE
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao_cube);
	glBindVertexArray(vao_cube);
	//position
	glGenBuffers(1, &vbo_position_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//texcoord
	glGenBuffers(1, &vbo_texcoord_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_texcoord), cube_texcoord, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	// *******************************************

    // //depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

    //clearColor
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    //loadTextures
	if (loadGLTexture(&textureStone, "Stone.bmp") == False)
	{
		fprintf(hk_gpFile, "Failed to load Stone Texture!\n");
		return -6;
	}
    if (loadGLTexture(&textureKundali, "Kundali.bmp") == False)
	{
		fprintf(hk_gpFile, "Failed to load Kundali Texture!\n");
		return -6;
	}

    //enable texturing
	glEnable(GL_TEXTURE_2D);

    //analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

    return 0;
}

void printGLInfo(void)
{
	//code
	//print opengl information
	fprintf(hk_gpFile, "OPENGL INFORMATION\n");
	fprintf(hk_gpFile, "*******************\n");
	fprintf(hk_gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(hk_gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(hk_gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(hk_gpFile, "*******************\n");
}

Bool loadGLTexture(GLuint* texture, const char* imageFilePath)
{
    int width, height;
    unsigned char* imageData = NULL;

    //code
    imageData = SOIL_load_image(imageFilePath, &width, &height, NULL, SOIL_LOAD_RGB);
    if(imageData == NULL) {
        fprintf(hk_gpFile, "Failed to load image texture\n");
        return False;
    }

    glGenTextures(1, texture);

	glBindTexture(GL_TEXTURE_2D, *texture);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);
	glGenerateMipmap(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, 0);
    SOIL_free_image_data(imageData);
    return True;
}


void resize(int width, int height) 
{
    // code
	//if height by accident becomes 0 make it one
	if (height <= 0)
	{
		height = 1;
	}
	//set the viewport
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    //perspective projection, glMatrixMode
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
    //code
    //clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //use shader program object
	glUseProgram(hk_shaderProgramObject);

   //PYRAMID
	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelViewMatrix = mat4::identity();
	mat4 scaleMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();
	mat4 rotationMatrix = mat4::identity();
	mat4 cubeRotationMatrix1 = mat4::identity();
	mat4 cubeRotationMatrix2 = mat4::identity();
	mat4 cubeRotationMatrix3 = mat4::identity();
	mat4 modelViewProjectionMatrix = mat4::identity();

	translationMatrix = vmath::translate(-1.5f, 0.0f, -6.0f);
	rotationMatrix = vmath::rotate(anglePyramid, 0.0f, 1.0f, 0.0f);
	modelViewMatrix = translationMatrix * rotationMatrix;
	//order of multiplication is important
	modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

	//for texture
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureStone);
	glUniform1i(textureSamplerUniform, 0);
	//bind with vao_pyramid
	glBindVertexArray(vao_pyramid);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLES, 0, 12);
	//unbind texture
	glBindTexture(GL_TEXTURE_2D, 0);
	//unbind with vao_pyramid
	glBindVertexArray(0);

	//CUBE
	//transformations
	//glTranslatef()
	scaleMatrix = vmath::scale(0.75f, 0.75f, 0.75f);
	translationMatrix = vmath::translate(1.5f, 0.0f, -6.0f);
	cubeRotationMatrix1 = vmath::rotate(angleCube, 1.0f, 0.0f, 0.0f);
	cubeRotationMatrix2 = vmath::rotate(angleCube, 0.0f, 1.0f, 0.0f);
	cubeRotationMatrix3 = vmath::rotate(angleCube, 0.0f, 0.0f, 1.0f);
	modelViewMatrix = translationMatrix * scaleMatrix * cubeRotationMatrix1 * cubeRotationMatrix2 * cubeRotationMatrix3;
	//order of multiplication is important
	modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

	//for texture
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureKundali);
	glUniform1i(textureSamplerUniform, 0);
	//bind with vao_pyramid
	glBindVertexArray(vao_cube);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4); 
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
	//unbind texture
	glBindTexture(GL_TEXTURE_2D, 0);
	//unbind with vao_pyramid
	glBindVertexArray(0);

	//un-use shader program object
	glUseProgram(0);

	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void update(void)
{
    //code
    anglePyramid += 0.5f;
	if (anglePyramid >= 360.0f)
	{
		anglePyramid -= 360.0f;
	}

	angleCube -= 0.5f;
	if (angleCube <= 0.0f)
	{
		angleCube += 360.0f;
	}
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

    //code
   	//clear textures
	if (textureKundali) {
		glDeleteTextures(1, &textureKundali);
		textureKundali = 0;
	}
	if (textureStone) {
		glDeleteTextures(1, &textureStone);
		textureStone = 0;
	}
	//free vbo of color
	if (vbo_texcoord_pyramid) {
		glDeleteBuffers(1, &vbo_texcoord_pyramid);
		vbo_texcoord_pyramid = 0;
	}
	//free vbo of position
	if (vbo_position_pyramid) {
		glDeleteBuffers(1, &vbo_position_pyramid);
		vbo_position_pyramid = 0;
	}
	//free vao_pyramid
	if (vao_pyramid) {
		glDeleteVertexArrays(1, &vao_pyramid);
		vao_pyramid = 0;
	}
	//free vbo of color
	if (vbo_texcoord_cube) {
		glDeleteBuffers(1, &vbo_texcoord_cube);
		vbo_texcoord_cube = 0;
	}
	//free vbo of position
	if (vbo_position_cube) {
		glDeleteBuffers(1, &vbo_position_cube);
		vbo_position_cube = 0;
	}
	//free vao_cube
	if (vao_cube) {
		glDeleteVertexArrays(1, &vao_cube);
		vao_cube = 0;
	}

    // delete/detach shader objects and delete shader program object
	if (hk_shaderProgramObject) {
		glUseProgram(hk_shaderProgramObject);
		GLint numShaders;
		glGetProgramiv(hk_shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(hk_shaderProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(hk_shaderProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(hk_shaderProgramObject);
		hk_shaderProgramObject = 0;
	}

    if(currentContext && currentContext == hk_glxContext)
    {
        glXMakeCurrent(hk_gpDisplay, 0, 0);
    }

    if(hk_glxContext)
    {
        glXDestroyContext(hk_gpDisplay, hk_glxContext);
        hk_glxContext = NULL;
    }

    if(hk_visualInfo)
    {
        XFree(hk_visualInfo);
        hk_visualInfo = NULL;
    }

    if(hk_window) {
        XDestroyWindow(hk_gpDisplay, hk_window);
    }

    if(hk_colormap) {
        XFreeColormap(hk_gpDisplay, hk_colormap);
    }

    if(hk_gpDisplay) {
        XCloseDisplay(hk_gpDisplay);
        hk_gpDisplay = NULL;
    }

    //close the file
	if (hk_gpFile)
	{
		fprintf(hk_gpFile, "Program terminated successfully!");
		fclose(hk_gpFile);
		hk_gpFile = NULL;
	}
}