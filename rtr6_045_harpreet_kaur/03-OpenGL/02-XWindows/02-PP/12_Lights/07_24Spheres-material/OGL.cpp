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

#include <stdbool.h>
#include "Sphere.h"
#include "vmath.h"
using namespace vmath;

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global variables
Display *hk_gpDisplay = NULL;
XVisualInfo *hk_visualInfo = NULL;
Window hk_window;
Colormap hk_colormap;
Bool bFullscreen = False;
char hk_gszLogFileName[] = "Log.txt";
FILE* hk_gpFile = NULL;
Bool hk_bActiveWindow = False;

typedef GLXContext (*glXCreateContextAttribsARBProc) (Display*, GLXFBConfig, GLXContext, Bool, const int*);
glXCreateContextAttribsARBProc glXCreateContextAttribsARB = NULL;
GLXFBConfig glxFBConfig;

//opengl related variable
GLXContext hk_glxContext = NULL;

//shader related variables
GLuint hk_shaderProgramObject_pv = 0;
GLuint hk_shaderProgramObject_pf = 0;

float sphere_vertices[7803];
float sphere_normals[7803];
float sphere_textures[5202];
unsigned short sphere_elements[15000];
int gNumVertices = 0;
int gNumElements = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
    AMC_ATTRIBUTE_NORMAL
};

GLuint vao[24];
GLuint vbo_position[24];
GLuint vbo_normal[24];
GLuint vbo_element[24];

mat4 perspectiveProjectionMatrix;

//light variables
// Per-vertex shader uniforms
GLuint modelMatrixUniform_pv = 0;
GLuint viewMatrixUniform_pv = 0;
GLuint projectionMatrixUniform_pv = 0;
GLuint laUniform_pv = 0;
GLuint ldUniform_pv = 0;
GLuint lsUniform_pv = 0;
GLuint kaUniform_pv = 0;
GLuint kdUniform_pv = 0;
GLuint ksUniform_pv = 0;
GLuint materialShininessUniform_pv = 0;
GLuint lightPositionUniform_pv = 0;
GLuint LKeyPressedUniform_pv = 0;

// Per-fragment shader uniforms
GLuint modelMatrixUniform_pf = 0;
GLuint viewMatrixUniform_pf = 0;
GLuint projectionMatrixUniform_pf = 0;
GLuint laUniform_pf = 0;
GLuint ldUniform_pf = 0;
GLuint lsUniform_pf = 0;
GLuint kaUniform_pf = 0;
GLuint kdUniform_pf = 0;
GLuint ksUniform_pf = 0;
GLuint materialShininessUniform_pf = 0;
GLuint lightPositionUniform_pf = 0;
GLuint LKeyPressedUniform_pf = 0;

Bool bLight = False;
GLuint pv_pfToggle = 0;

struct Light {
	vec4 ambient;
	vec4 diffused;
	vec4 specular;
	vec4 position;
};
struct Light light;

//MATERIALS
// Ambient colors
GLfloat materialAmbient[24][4] = {
	{0.0215f, 0.1745f, 0.0215f, 1.0f},   // Emerald
	{0.135f, 0.2225f, 0.1575f, 1.0f},    // Jade
	{0.05375f, 0.05f, 0.06625f, 1.0f},   // Obsidian
	{0.25f, 0.20725f, 0.20725f, 1.0f},   // Pearl
	{0.1745f, 0.01175f, 0.01175f, 1.0f}, // Ruby
	{0.1f, 0.18725f, 0.1745f, 1.0f},     // Turquoise
	{0.329412f, 0.223529f, 0.027451f, 1.0f}, // Brass
	{0.2125f, 0.1275f, 0.054f, 1.0f},    // Bronze
	{0.25f, 0.25f, 0.25f, 1.0f},         // Chrome
	{0.19125f, 0.0735f, 0.0225f, 1.0f},  // Copper
	{0.24725f, 0.1995f, 0.0745f, 1.0f},  // Gold
	{0.19225f, 0.19225f, 0.19225f, 1.0f},// Silver
	{0.0f, 0.0f, 0.0f, 1.0f},            // Black plastic
	{0.0f, 0.1f, 0.06f, 1.0f},           // Cyan plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Green plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Red plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // White plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Yellow plastic
	{0.02f, 0.02f, 0.02f, 1.0f},         // Black rubber
	{0.0f, 0.05f, 0.05f, 1.0f},          // Cyan rubber
	{0.0f, 0.05f, 0.0f, 1.0f},           // Green rubber
	{0.05f, 0.0f, 0.0f, 1.0f},           // Red rubber
	{0.05f, 0.05f, 0.05f, 1.0f},         // White rubber
	{0.05f, 0.05f, 0.0f, 1.0f}           // Yellow rubber
};

// Diffuse colors
GLfloat materialDiffused[24][4] = {
	{0.07568f, 0.61424f, 0.07568f, 1.0f}, // Emerald
	{0.54f, 0.89f, 0.63f, 1.0f},          // Jade
	{0.18275f, 0.17f, 0.22525f, 1.0f},    // Obsidian
	{1.0f, 0.829f, 0.829f, 1.0f},         // Pearl
	{0.61424f, 0.04136f, 0.04136f, 1.0f}, // Ruby
	{0.396f, 0.74151f, 0.69102f, 1.0f},   // Turquoise
	{0.780392f, 0.568627f, 0.113725f, 1.0f}, // Brass
	{0.714f, 0.4284f, 0.18144f, 1.0f},    // Bronze
	{0.4f, 0.4f, 0.4f, 1.0f},             // Chrome
	{0.7038f, 0.27048f, 0.0828f, 1.0f},   // Copper
	{0.75164f, 0.60648f, 0.22648f, 1.0f}, // Gold
	{0.50754f, 0.50754f, 0.50754f, 1.0f}, // Silver
	{0.01f, 0.01f, 0.01f, 1.0f},          // Black plastic
	{0.0f, 0.50980392f, 0.50980392f, 1.0f}, // Cyan plastic
	{0.1f, 0.35f, 0.1f, 1.0f},            // Green plastic
	{0.5f, 0.0f, 0.0f, 1.0f},             // Red plastic
	{0.55f, 0.55f, 0.55f, 1.0f},          // White plastic
	{0.5f, 0.5f, 0.0f, 1.0f},             // Yellow plastic
	{0.01f, 0.01f, 0.01f, 1.0f},          // Black rubber
	{0.4f, 0.5f, 0.5f, 1.0f},             // Cyan rubber
	{0.4f, 0.5f, 0.4f, 1.0f},             // Green rubber
	{0.5f, 0.4f, 0.4f, 1.0f},             // Red rubber
	{0.5f, 0.5f, 0.5f, 1.0f},             // White rubber
	{0.5f, 0.5f, 0.4f, 1.0f}              // Yellow rubber
};

// Specular colors
GLfloat materialSpecular[24][4] = {
	{0.633f, 0.727811f, 0.633f, 1.0f},     // Emerald
	{0.316228f, 0.316228f, 0.316228f, 1.0f}, // Jade
	{0.332741f, 0.328634f, 0.346435f, 1.0f}, // Obsidian
	{0.296648f, 0.296648f, 0.296648f, 1.0f}, // Pearl
	{0.727811f, 0.626959f, 0.626959f, 1.0f}, // Ruby
	{0.297254f, 0.30829f, 0.306678f, 1.0f},  // Turquoise
	{0.992157f, 0.941176f, 0.807843f, 1.0f}, // Brass
	{0.393548f, 0.271906f, 0.166721f, 1.0f}, // Bronze
	{0.774597f, 0.774597f, 0.774597f, 1.0f}, // Chrome
	{0.256777f, 0.137622f, 0.086014f, 1.0f}, // Copper
	{0.628281f, 0.555802f, 0.366065f, 1.0f}, // Gold
	{0.508273f, 0.508273f, 0.508273f, 1.0f}, // Silver
	{0.50f, 0.50f, 0.50f, 1.0f},             // Black plastic
	{0.50196078f, 0.50196078f, 0.50196078f, 1.0f}, // Cyan plastic
	{0.45f, 0.55f, 0.45f, 1.0f},             // Green plastic
	{0.7f, 0.6f, 0.6f, 1.0f},                // Red plastic
	{0.70f, 0.70f, 0.70f, 1.0f},             // White plastic
	{0.60f, 0.60f, 0.50f, 1.0f},             // Yellow plastic
	{0.4f, 0.4f, 0.4f, 1.0f},                // Black rubber
	{0.04f, 0.7f, 0.7f, 1.0f},               // Cyan rubber
	{0.04f, 0.7f, 0.04f, 1.0f},              // Green rubber
	{0.7f, 0.04f, 0.04f, 1.0f},              // Red rubber
	{0.7f, 0.7f, 0.7f, 1.0f},                // White rubber
	{0.7f, 0.7f, 0.04f, 1.0f}                // Yellow rubber
};

// Shininess values (multiplied by 128 as OpenGL expects)
GLfloat materialShininess[24] = {
	0.6f * 128, 0.1f * 128, 0.3f * 128, 0.088f * 128, 0.6f * 128, 0.1f * 128,
	0.21794872f * 128, 0.2f * 128, 0.6f * 128, 0.1f * 128, 0.4f * 128, 0.4f * 128,
	0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128,
	0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128
};

//sphere translation vals
GLfloat sphereTranslations[24][3] = {
	{-1.0f,  1.0f, -6.0f}, {-1.0f,  0.6f, -6.0f}, {-1.0f,  0.2f, -6.0f}, {-1.0f, -0.2f, -6.0f},
	{-1.0f, -0.6f, -6.0f}, {-1.0f, -1.0f, -6.0f},

	{-0.33f,  1.0f, -6.0f}, {-0.33f,  0.6f, -6.0f}, {-0.33f,  0.2f, -6.0f}, {-0.33f, -0.2f, -6.0f},
	{-0.33f, -0.6f, -6.0f}, {-0.33f, -1.0f, -6.0f},

	{0.33f,  1.0f, -6.0f}, {0.33f,  0.6f, -6.0f}, {0.33f,  0.2f, -6.0f}, {0.33f, -0.2f, -6.0f},
	{0.33f, -0.6f, -6.0f}, {0.33f, -1.0f, -6.0f},

	{1.0f,  1.0f, -6.0f}, {1.0f,  0.6f, -6.0f}, {1.0f,  0.2f, -6.0f}, {1.0f, -0.2f, -6.0f},
	{1.0f, -0.6f, -6.0f}, {1.0f, -1.0f, -6.0f}
};

GLfloat hk_angleForXRotation = 0.0f;
GLfloat hk_angleForYRotation = 0.0f;
GLfloat hk_angleForZRotation = 0.0f;
GLint hk_keyPressed = -1;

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
                    case 'E':
                    case 'e':
                    if(bFullscreen) {
                        toggleFullscreen();
                        bFullscreen = True;
                    } else {
                        toggleFullscreen();
                        bFullscreen = False;
                    }
                    break;
					case 'F':
					case 'f':
						pv_pfToggle = 1;
						break;
					case 'V':
					case 'v':
						pv_pfToggle = 0;
						break;
					case 'L':
					case 'l':
						if (bLight == False)
						{
							bLight = True;
						}
						else {
							bLight = False;
						}
						break;
					case 'X':
					case 'x':
						hk_keyPressed = 1;
						hk_angleForXRotation = 0.0f;
						break;
					case 'Y':
					case 'y':
						hk_keyPressed = 2;
						hk_angleForYRotation = 0.0f;
						break;
					case 'Z':
					case 'z':
						hk_keyPressed = 3;
						hk_angleForZRotation = 0.0f;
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
    event.xclient.data.l[0] = bFullscreen ? 0 : 1;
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
    void resize(int, int);
	void uninitialize(void);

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
	const GLchar* vertexShaderSourceCode_pv =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"in vec3 aNormal;\n" \
		"uniform mat4 uModelMatrix;\n" \
		"uniform mat4 uViewMatrix;\n" \
		"uniform mat4 uProjectionMatrix;\n" \
		"uniform vec3 uLa;\n" \
		"uniform vec3 uLd;\n" \
		"uniform vec3 uLs;\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform vec4 uLightPosition;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_phong_ads_light;\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"vec3 transformedNormal = normalize(normalMatrix*aNormal);\n" \
		"vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n" \
		"vec3 lightDirection;\n" \
		"vec3 ambientLight;\n" \
		"vec3 diffusedLight;\n" \
		"vec3 reflectionVector;\n" \
		"vec3 specularLight;\n" \
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n" \
		"ambientLight = uLa*uKa;\n" \
		"diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), 0.0f);\n" \
		"reflectionVector = reflect(-lightDirection, transformedNormal);\n" \
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), 0.0f), uMaterialShininess);\n" \
		"out_phong_ads_light = out_phong_ads_light + ambientLight + diffusedLight + specularLight;\n" \
		"} else {\n" \
		"out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n" \
		"}\n" \
		"}\n";

	const GLchar* vertexShaderSourceCode_pf =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"in vec3 aNormal;\n" \
		"uniform mat4 uModelMatrix;\n" \
		"uniform mat4 uViewMatrix;\n" \
		"uniform mat4 uProjectionMatrix;\n" \
		"uniform vec4 uLightPosition;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_viewerVector;\n" \
		"out vec3 out_transformedNormal;\n" \
		"out vec3 out_lightDirection;\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"out_transformedNormal = normalMatrix*aNormal;\n" \
		"out_viewerVector = -eyeCoordinates.xyz;\n" \
		"out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n" \
		"}\n" \
		"}\n";

	GLuint vertexShaderObject_pv = glCreateShader(GL_VERTEX_SHADER);
	GLuint vertexShaderObject_pf = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShaderObject_pv, 1, (const GLchar**)&vertexShaderSourceCode_pv, NULL);
	glShaderSource(vertexShaderObject_pf, 1, (const GLchar**)&vertexShaderSourceCode_pf, NULL);

	glCompileShader(vertexShaderObject_pv);
	glCompileShader(vertexShaderObject_pf);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status-pv
	glGetShaderiv(vertexShaderObject_pv, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "pv-Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}
	//get compilation status-pf
	glGetShaderiv(vertexShaderObject_pf, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "pf-Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}
	// *******************************************

	//FRAGMENT SHADER
	// *******************************************
	const GLchar* fragmentShaderSourceCode_pv =
		"#version 460 core\n" \
		"in vec3 out_phong_ads_light;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = vec4(out_phong_ads_light, 1.0f);\n" \
		"}\n";

	const GLchar* fragmentShaderSourceCode_pf =
		"#version 460 core\n" \
		"vec3 phong_ads_light;\n" \
		"in vec3 out_lightDirection;\n" \
		"in vec3 out_transformedNormal;\n" \
		"in vec3 out_viewerVector;\n" \
		"uniform vec3 uLa;\n" \
		"uniform vec3 uLd;\n" \
		"uniform vec3 uLs;\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n" \
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n" \
		"vec3 ambientLight;\n" \
		"vec3 diffusedLight;\n" \
		"vec3 reflectionVector;\n" \
		"vec3 specularLight;\n" \
		"vec3 normalisedLightDirection;\n" \
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"normalisedLightDirection = normalize(out_lightDirection);\n" \
		"ambientLight = uLa*uKa;\n" \
		"diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n" \
		"reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n" \
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n" \
		"phong_ads_light = phong_ads_light + ambientLight + diffusedLight + specularLight;\n" \
		"} else {\n" \
		"phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n" \
		"}\n" \
		"FragColor = vec4(phong_ads_light, 1.0f);\n" \
		"}\n";

	GLuint fragmentShaderObject_pv = glCreateShader(GL_FRAGMENT_SHADER);
	GLuint fragmentShaderObject_pf = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShaderObject_pv, 1, (const GLchar**)&fragmentShaderSourceCode_pv, NULL);
	glShaderSource(fragmentShaderObject_pf, 1, (const GLchar**)&fragmentShaderSourceCode_pf, NULL);

	glCompileShader(fragmentShaderObject_pv);
	glCompileShader(fragmentShaderObject_pf);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;

	glGetShaderiv(fragmentShaderObject_pv, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "pv-Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	glGetShaderiv(fragmentShaderObject_pf, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "pf-Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -10;
	}
	// *******************************************

	//CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	// *******************************************
	//per-vertex
	hk_shaderProgramObject_pv = glCreateProgram();
	glAttachShader(hk_shaderProgramObject_pv, vertexShaderObject_pv);
	glAttachShader(hk_shaderProgramObject_pv, fragmentShaderObject_pv);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(hk_shaderProgramObject_pv, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(hk_shaderProgramObject_pv, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(hk_shaderProgramObject_pv);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(hk_shaderProgramObject_pv, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(hk_shaderProgramObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(hk_shaderProgramObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uModelMatrix");
	viewMatrixUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uViewMatrix");
	projectionMatrixUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uProjectionMatrix");
	laUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uLa");
	ldUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uLd");
	lsUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uLs");
	kaUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uKa");
	kdUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uKd");
	ksUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uKs");
	lightPositionUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uLightPosition");
	materialShininessUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uMaterialShininess");
	LKeyPressedUniform_pv = glGetUniformLocation(hk_shaderProgramObject_pv, "uLKeyPress");

	//per-fragment
	hk_shaderProgramObject_pf = glCreateProgram();
	glAttachShader(hk_shaderProgramObject_pf, vertexShaderObject_pf);
	glAttachShader(hk_shaderProgramObject_pf, fragmentShaderObject_pf);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(hk_shaderProgramObject_pf, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(hk_shaderProgramObject_pf, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(hk_shaderProgramObject_pf);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(hk_shaderProgramObject_pf, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(hk_shaderProgramObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(hk_shaderProgramObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uModelMatrix");
	viewMatrixUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uViewMatrix");
	projectionMatrixUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uProjectionMatrix");
	laUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uLa");
	ldUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uLd");
	lsUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uLs");
	kaUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uKa");
	kdUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uKd");
	ksUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uKs");
	lightPositionUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uLightPosition");
	materialShininessUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uMaterialShininess");
	LKeyPressedUniform_pf = glGetUniformLocation(hk_shaderProgramObject_pf, "uLKeyPress");

	//provide vertex position, color, normal, texcoord...
	getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
	gNumVertices = getNumberOfSphereVertices();
	gNumElements = getNumberOfSphereElements();

	for (int i = 0; i < 24; i++) {
		//vertex array object for array of vertex attributes
		glGenVertexArrays(1, &vao[i]);
		glBindVertexArray(vao[i]);
		//position
		glGenBuffers(1, &vbo_position[i]);
		glBindBuffer(GL_ARRAY_BUFFER, vbo_position[i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices, GL_STATIC_DRAW);
		glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
		glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		//normals
		glGenBuffers(1, &vbo_normal[i]);
		glBindBuffer(GL_ARRAY_BUFFER, vbo_normal[i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals, GL_STATIC_DRAW);
		glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
		glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		// element vbo
		glGenBuffers(1, &vbo_element[i]);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements), sphere_elements, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		// unbind vao
		glBindVertexArray(0);
	}
	// *******************************************

	//depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.5f, 0.5f, 0.5f, 1.0f);

	//analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

    //warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);

	//initialization of light
	light.ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light.diffused = vec4(1.0f, 1.0f, 1.0f, 1.0f);
	light.specular = vec4(1.0f, 1.0f, 1.0f, 1.0f);
	light.position = vec4(0.0f, 0.0f, -5.0f, 1.0f);
    return 0;
}

void printGLInfo(void)
{
	//variable declaration
	GLint numExtensions, i;
	 
	//code
	//print opengl information
	fprintf(hk_gpFile, "OPENGL INFORMATION\n");
	fprintf(hk_gpFile, "*******************\n");
	fprintf(hk_gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(hk_gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(hk_gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(hk_gpFile, "GLSL Version : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	//get number of extensions
	glGetIntegerv(GL_NUM_EXTENSIONS, &numExtensions);
	//print opengl extensions
	for (i = 0; i < numExtensions; i++) {
		fprintf(hk_gpFile, "%s\n", glGetStringi(GL_EXTENSIONS, i));
	}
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

	//perspective projection, glMatrixMode
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
    //code
    //clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Select shader and corresponding uniforms
    GLuint currentShader;
    GLuint modelUniform, viewUniform, projUniform;
    GLuint laUnif, ldUnif, lsUnif, kaUnif, kdUnif, ksUnif;
    GLuint matShineUnif, lightPosUnif, lKeyUnif;
    
    if (pv_pfToggle == 0) {
        currentShader = hk_shaderProgramObject_pv;
        modelUniform = modelMatrixUniform_pv;
        viewUniform = viewMatrixUniform_pv;
        projUniform = projectionMatrixUniform_pv;
        laUnif = laUniform_pv;
        ldUnif = ldUniform_pv;
        lsUnif = lsUniform_pv;
        kaUnif = kaUniform_pv;
        kdUnif = kdUniform_pv;
        ksUnif = ksUniform_pv;
        matShineUnif = materialShininessUniform_pv;
        lightPosUnif = lightPositionUniform_pv;
        lKeyUnif = LKeyPressedUniform_pv;
    } else {
        currentShader = hk_shaderProgramObject_pf;
        modelUniform = modelMatrixUniform_pf;
        viewUniform = viewMatrixUniform_pf;
        projUniform = projectionMatrixUniform_pf;
        laUnif = laUniform_pf;
        ldUnif = ldUniform_pf;
        lsUnif = lsUniform_pf;
        kaUnif = kaUniform_pf;
        kdUnif = kdUniform_pf;
        ksUnif = ksUniform_pf;
        matShineUnif = materialShininessUniform_pf;
        lightPosUnif = lightPositionUniform_pf;
        lKeyUnif = LKeyPressedUniform_pf;
    }
    
    glUseProgram(currentShader);

    // Transformations
    mat4 modelMatrix = mat4::identity();
    mat4 viewMatrix = mat4::identity();
	mat4 rotationMatrixLight = mat4::identity();
    mat4 translationMatrix = vmath::translate(0.0f, 0.0f, -3.0f);

	//light movements
	float lightRadius = 10.0f;

	for (int i = 0; i < 24; i++) {
		//glTranslatef()
		translationMatrix = vmath::translate(
			sphereTranslations[i][0],
			sphereTranslations[i][1],
			sphereTranslations[i][2]
		);
		modelMatrix = translationMatrix;
		modelMatrix = modelMatrix * vmath::scale(0.2f, 0.2f, 0.2f);
		//send this matrix to the shader in uniform
		glUniformMatrix4fv(modelUniform, 1, GL_FALSE, modelMatrix);
		glUniformMatrix4fv(viewUniform, 1, GL_FALSE, viewMatrix);
		glUniformMatrix4fv(projUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

		if (hk_keyPressed == 1)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForXRotation, 1.0f, 0.0f, 0.0f);
			vec4 light1InitialPos = vec4(0.0f, 0.0f, lightRadius, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}
		else if (hk_keyPressed == 2)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForYRotation, 0.0f, 1.0f, 0.0f);
			vec4 light1InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}
		else if (hk_keyPressed == 3)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForZRotation, 0.0f, 0.0f, 1.0f);
			vec4 light1InitialPos = vec4(0.0f, lightRadius, 0.0f, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}

		if (bLight == True) {
			glUniform3fv(laUnif, 1, light.ambient);
			glUniform3fv(ldUnif, 1, light.diffused);
			glUniform3fv(lsUnif, 1, light.specular);
			glUniform3fv(kaUnif, 1, materialAmbient[i]);
			glUniform3fv(kdUnif, 1, materialDiffused[i]);
			glUniform3fv(ksUnif, 1, materialSpecular[i]);
			glUniform1f(matShineUnif, materialShininess[i]);
			glUniform4fv(lightPosUnif, 1, light.position);
			glUniform1i(lKeyUnif, 1);
		} else {
			glUniform1i(lKeyUnif, 0);
		}

		//bind with vao
		glBindVertexArray(vao[i]);
		//draw the vertex arrays
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
		glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
		//unbind with vao
		glBindVertexArray(0);
	}
    
    glUseProgram(0);
	
	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void update(void)
{
    //code
	if (bLight)
	{
		if (hk_keyPressed == 1)
			hk_angleForXRotation += 1.0f;
		else if (hk_keyPressed == 2)
			hk_angleForYRotation += 1.0f;
		else if (hk_keyPressed == 3)
			hk_angleForZRotation += 1.0f;

		if (hk_angleForXRotation >= 360.0f) hk_angleForXRotation -= 360.0f;
		if (hk_angleForYRotation >= 360.0f) hk_angleForYRotation -= 360.0f;
		if (hk_angleForZRotation >= 360.0f) hk_angleForZRotation -= 360.0f;
	}
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

    for (int i = 0; i < 24; i++) {
		//free vbo of element
		if (vbo_element[i]) {
			glDeleteBuffers(1, &vbo_element[i]);
			vbo_element[i] = 0;
		}
		//free vbo of normal
		if (vbo_normal[i]) {
			glDeleteBuffers(1, &vbo_normal[i]);
			vbo_normal[i] = 0;
		}
		//free vbo of position
		if (vbo_position[i]) {
			glDeleteBuffers(1, &vbo_position[i]);
			vbo_position[i] = 0;
		}
		//free vao
		if (vao[i]) {
			glDeleteVertexArrays(1, &vao[i]);
			vao[i] = 0;
		}
	}

	// delete/detach shader objects and delete shader program object
	if (hk_shaderProgramObject_pv) {
		glUseProgram(hk_shaderProgramObject_pv);
		GLint numShaders;
		glGetProgramiv(hk_shaderProgramObject_pv, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(hk_shaderProgramObject_pv, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(hk_shaderProgramObject_pv, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			XFree(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(hk_shaderProgramObject_pv);
		hk_shaderProgramObject_pv = 0;
	}

	if (hk_shaderProgramObject_pf) {
		glUseProgram(hk_shaderProgramObject_pf);
		GLint numShaders;
		glGetProgramiv(hk_shaderProgramObject_pf, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(hk_shaderProgramObject_pf, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(hk_shaderProgramObject_pf, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			XFree(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(hk_shaderProgramObject_pf);
		hk_shaderProgramObject_pf = 0;
	}	

    //code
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