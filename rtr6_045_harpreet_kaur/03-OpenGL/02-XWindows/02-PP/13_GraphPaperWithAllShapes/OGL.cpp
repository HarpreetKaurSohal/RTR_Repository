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
#include <math.h>

#include "vmath.h"
using namespace vmath;

#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define PI 3.141596

struct ToggleSwitch {
	GLboolean graph;
	GLboolean circle;
	GLboolean square;
	GLboolean triangle;
};
struct ToggleSwitch hk_toggleSwitch = { GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE };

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
    AMC_ATTRIBUTE_COLOR,
};

GLuint hk_vaoGraph = 0, hk_vboGraph = 0;
GLsizei hk_graphVertexCount = 0;

GLuint hk_vaoCircle = 0, hk_vboCircle = 0;
GLsizei hk_circleVertexCount = 0;

GLuint hk_vaoTriangle = 0, hk_vboTriangle = 0;
GLsizei hk_triangleVertexCount = 0;

GLuint hk_vaoSquare = 0, hk_vboSquare = 0;
GLsizei hk_squareVertexCount = 0;

GLuint mvpMatrixUniform = 0;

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
            GLX_RGBA,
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
                    case 'G':
                    case 'g':
                        if (hk_toggleSwitch.graph)
                        {
                            hk_toggleSwitch.graph = GL_FALSE;
                        }
                        else {
                            hk_toggleSwitch.graph = GL_TRUE;
                        }
                        break;
                    case 'T':
                    case 't':
                        if (hk_toggleSwitch.triangle)
                        {
                            hk_toggleSwitch.triangle = GL_FALSE;
                        }
                        else {
                            hk_toggleSwitch.triangle = GL_TRUE;
                        }
                        break;
                    case 'S':
                    case 's':
                        if (hk_toggleSwitch.square)
                        {
                            hk_toggleSwitch.square = GL_FALSE;
                        }
                        else {
                            hk_toggleSwitch.square = GL_TRUE;
                        }
                        break;
                    case 'C':
                    case 'c':
                        if (hk_toggleSwitch.circle)
                        {
                            hk_toggleSwitch.circle = GL_FALSE;
                        }
                        else {
                            hk_toggleSwitch.circle = GL_TRUE;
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
    void setupGeometry(void);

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
        "in vec4 aColor;\n" \
		"out vec4 out_color;\n" \
		"void main(void)\n" \
		"{\n" \
		"gl_Position = uMVPMatrix*aPosition;\n" \
        "out_color = aColor;\n" \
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
        "in vec4 out_color;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = out_color;\n" \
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
	glBindAttribLocation(hk_shaderProgramObject, AMC_ATTRIBUTE_COLOR, "aColor");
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
	//provide vertex position, color, normal, texcoord...
	setupGeometry();
	// *******************************************

    //clearColor
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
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
}

// generate circle as line loop vertices (pos.xy + color.rgb interleaved)
void createCircleVertices(float radius, int segments, float centerX, float centerY, float r, float g, float b, float **outData, int *outCount)
{
    int verts = segments;
    // each vertex: 2 pos + 3 color = 5 floats
    float *data = (float*)malloc(sizeof(float) * verts * 5);
    if(!data) { *outData = NULL; *outCount = 0; return; }

    for(int i = 0; i < verts; ++i) {
        float angle = (float)i * 2.0f * M_PI / (float)segments;
        float x = centerX + radius * cosf(angle);
        float y = centerY + radius * sinf(angle);
        int idx = i * 5;
        data[idx + 0] = x;
        data[idx + 1] = y;
        data[idx + 2] = r;
        data[idx + 3] = g;
        data[idx + 4] = b;
    }
    *outData = data;
    *outCount = verts;
}

void createGraphVertices(float spacing, int linesPerSide, float r_axis, float g_axis, float b_axis,
                         float r_grid, float g_grid, float b_grid,
                         float **outData, int *outCount)
{
    int totalGridLines = linesPerSide * 2;
    int lines = (linesPerSide * 2) + (linesPerSide * 2) + 2;
    int verts = lines * 2; 
    float *data = (float*)malloc(sizeof(float) * verts * 5);
    if(!data) { *outData = NULL; *outCount = 0; return; }

    int idx = 0;

    for(int side = -1; side <= 1; side += 2) {
        for(int i = 1; i <= linesPerSide; ++i) {
            float x = side * (i * spacing);
            float y0 = -1.0f;
            float y1 = 1.0f;
            float r = r_grid, g = g_grid, b = b_grid;
            data[idx++] = x; data[idx++] = y0; data[idx++] = r; data[idx++] = g; data[idx++] = b;
            data[idx++] = x; data[idx++] = y1; data[idx++] = r; data[idx++] = g; data[idx++] = b;
        }
    }

    // horizontal lines
    for(int side = -1; side <= 1; side += 2) {
        for(int i = 1; i <= linesPerSide; ++i) {
            float y = side * (i * spacing);
            float x0 = -1.0f;
            float x1 = 1.0f;
            float r = r_grid, g = g_grid, b = b_grid;
            data[idx++] = x0; data[idx++] = y; data[idx++] = r; data[idx++] = g; data[idx++] = b;
            data[idx++] = x1; data[idx++] = y; data[idx++] = r; data[idx++] = g; data[idx++] = b;
        }
    }

    // center vertical line (green in your code)
    data[idx++] = 0.0f; data[idx++] = -1.0f; data[idx++] = r_axis; data[idx++] = g_axis; data[idx++] = b_axis;
    data[idx++] = 0.0f; data[idx++] =  1.0f; data[idx++] = r_axis; data[idx++] = g_axis; data[idx++] = b_axis;

    // center horizontal line (red)
    data[idx++] = -1.0f; data[idx++] = 0.0f; data[idx++] = 1.0f; data[idx++] = 0.0f; data[idx++] = 0.0f;
    data[idx++] =  1.0f; data[idx++] = 0.0f; data[idx++] = 1.0f; data[idx++] = 0.0f; data[idx++] = 0.0f;

    *outData = data;
    *outCount = verts;
}

void setupGeometry(void)
{
    // --- Graph ---
    float *graphData = NULL;
    int graphVerts = 0;
    float spacing = 2.0f / 40.0f; 
    createGraphVertices(spacing, 20,
                        0.0f, 1.0f, 0.0f,    // axis color (vertical)
                        0.0f, 0.0f, 1.0f,    // grid color
                        &graphData, &graphVerts);
    if(graphData && graphVerts > 0) {
        glGenVertexArrays(1, &hk_vaoGraph);
        glGenBuffers(1, &hk_vboGraph);
        glBindVertexArray(hk_vaoGraph);
        glBindBuffer(GL_ARRAY_BUFFER, hk_vboGraph);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * graphVerts * 5, graphData, GL_STATIC_DRAW);
        // positions
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(0));
        // colors
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(sizeof(float) * 2));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        hk_graphVertexCount = (GLsizei)graphVerts;
    }
    free(graphData);

    // --- Circle ---
    float *circleData = NULL;
    int circleVerts = 0;
    createCircleVertices(0.15f, 360, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, &circleData, &circleVerts);
    if(circleData && circleVerts > 0) {
        glGenVertexArrays(1, &hk_vaoCircle);
        glGenBuffers(1, &hk_vboCircle);
        glBindVertexArray(hk_vaoCircle);
        glBindBuffer(GL_ARRAY_BUFFER, hk_vboCircle);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * circleVerts * 5, circleData, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(sizeof(float)*2));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        hk_circleVertexCount = (GLsizei)circleVerts;
    }
    free(circleData);

    // --- Triangle (filled) ---
    {
        float triData[] = {
            // x, y,    r,g,b
            -0.3f, 0.0f,  1.0f, 1.0f, 0.0f,
             0.0f, 0.3f,  1.0f, 1.0f, 0.0f,
             0.3f, 0.0f,  1.0f, 1.0f, 0.0f
        };
        glGenVertexArrays(1, &hk_vaoTriangle);
        glGenBuffers(1, &hk_vboTriangle);
        glBindVertexArray(hk_vaoTriangle);
        glBindBuffer(GL_ARRAY_BUFFER, hk_vboTriangle);
        glBufferData(GL_ARRAY_BUFFER, sizeof(triData), triData, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)(sizeof(float)*2));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        hk_triangleVertexCount = 3;
    }

    // --- Square (filled) using two triangles) ---
    {
        float sqData[] = {
            // First triangle
            -0.15f, -0.15f,  1.0f, 1.0f, 0.0f,
            -0.15f,  0.15f,  1.0f, 1.0f, 0.0f,
             0.15f,  0.15f,  1.0f, 1.0f, 0.0f,
            // Second triangle
            -0.15f, -0.15f,  1.0f, 1.0f, 0.0f,
             0.15f,  0.15f,  1.0f, 1.0f, 0.0f,
             0.15f, -0.15f,  1.0f, 1.0f, 0.0f
        };
        glGenVertexArrays(1, &hk_vaoSquare);
        glGenBuffers(1, &hk_vboSquare);
        glBindVertexArray(hk_vaoSquare);
        glBindBuffer(GL_ARRAY_BUFFER, hk_vboSquare);
        glBufferData(GL_ARRAY_BUFFER, sizeof(sqData), sqData, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)(sizeof(float)*2));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        hk_squareVertexCount = 6;
    }
}


void display(void)
{
    //code
    //clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //use shader program object
    glUseProgram(hk_shaderProgramObject);

    mat4 modelViewProjectionMatrix = mat4::identity();
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

    if (hk_toggleSwitch.graph && hk_vaoGraph) {
        glBindVertexArray(hk_vaoGraph);
        glLineWidth(1.0f); // base width
        glDrawArrays(GL_LINES, 0, hk_graphVertexCount);
        glBindVertexArray(0);
    }

    if (hk_toggleSwitch.circle && hk_vaoCircle) {
        glBindVertexArray(hk_vaoCircle);
        glLineWidth(1.5f);
        // draw as line loop:
        glDrawArrays(GL_LINE_LOOP, 0, hk_circleVertexCount);
        glBindVertexArray(0);
    }

    if (hk_toggleSwitch.triangle && hk_vaoTriangle) {
        glBindVertexArray(hk_vaoTriangle);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDrawArrays(GL_TRIANGLES, 0, hk_triangleVertexCount);
        glBindVertexArray(0);
    }

    if (hk_toggleSwitch.square && hk_vaoSquare) {
        glBindVertexArray(hk_vaoSquare);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDrawArrays(GL_TRIANGLES, 0, hk_squareVertexCount);
        glBindVertexArray(0);
    }

    // Unbind program
    glUseProgram(0);

	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void update(void)
{
    //code
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

    //code
    //free vbo of graph
	if (hk_vboGraph) {
		glDeleteBuffers(1, &hk_vboGraph);
		hk_vboGraph = 0;
	}
	//free vao
	if (hk_vaoGraph) {
		glDeleteVertexArrays(1, &hk_vaoGraph);
		hk_vaoGraph = 0;
	}
    //free vbo of triangle
	if (hk_vboTriangle) {
		glDeleteBuffers(1, &hk_vboTriangle);
		hk_vboTriangle = 0;
	}
	//free vao
	if (hk_vaoTriangle) {
		glDeleteVertexArrays(1, &hk_vaoTriangle);
		hk_vaoTriangle = 0;
	}
    //free vbo of square
	if (hk_vboSquare) {
		glDeleteBuffers(1, &hk_vboSquare);
		hk_vboSquare = 0;
	}
	//free vao
	if (hk_vaoSquare) {
		glDeleteVertexArrays(1, &hk_vaoSquare);
		hk_vaoSquare = 0;
	}
    //free vbo of circle
	if (hk_vboCircle) {
		glDeleteBuffers(1, &hk_vboCircle);
		hk_vboCircle = 0;
	}
	//free vao
	if (hk_vaoCircle) {
		glDeleteVertexArrays(1, &hk_vaoCircle);
		hk_vaoCircle = 0;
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