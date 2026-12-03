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
GLuint shaderProgramObject_pv = 0;
GLuint shaderProgramObject_pf = 0;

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

GLuint vao = 0;
GLuint vbo_position = 0;
GLuint vbo_normal = 0;
GLuint vbo_element = 0;

// Per-vertex shader uniforms
GLuint modelMatrixUniform_pv = 0;
GLuint viewMatrixUniform_pv = 0;
GLuint projectionMatrixUniform_pv = 0;
GLuint laUniform_pv[3];
GLuint ldUniform_pv[3];
GLuint lsUniform_pv[3];
GLuint kaUniform_pv = 0;
GLuint kdUniform_pv = 0;
GLuint ksUniform_pv = 0;
GLuint materialShininessUniform_pv = 0;
GLuint lightPositionUniform_pv[3];
GLuint LKeyPressedUniform_pv = 0;

// Per-fragment shader uniforms
GLuint modelMatrixUniform_pf = 0;
GLuint viewMatrixUniform_pf = 0;
GLuint projectionMatrixUniform_pf = 0;
GLuint laUniform_pf[3];
GLuint ldUniform_pf[3];
GLuint lsUniform_pf[3];
GLuint kaUniform_pf = 0;
GLuint kdUniform_pf = 0;
GLuint ksUniform_pf = 0;
GLuint materialShininessUniform_pf = 0;
GLuint lightPositionUniform_pf[3];
GLuint LKeyPressedUniform_pf = 0;

mat4 perspectiveProjectionMatrix;

Bool bLight = False;
GLuint pv_pfToggle = 0;

struct Light {
	vec4 ambient;
	vec4 diffused;
	vec4 specular;
	vec4 position;
};
struct Light light[3];

GLfloat materialAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat materialDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialShininess = 50.0f;

GLfloat hk_lightAngle0 = 0.0f;
GLfloat hk_lightAngle1 = 0.0f;
GLfloat hk_lightAngle2 = 0.0f;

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
		"uniform vec3 uLa[3];\n" \
		"uniform vec3 uLd[3];\n" \
		"uniform vec3 uLs[3];\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform vec4 uLightPosition[3];\n" \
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
		"vec3 lightDirection[3];\n" \
		"vec3 ambientLight[3];\n" \
		"vec3 diffusedLight[3];\n" \
		"vec3 reflectionVector[3];\n" \
		"vec3 specularLight[3];\n" \
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"lightDirection[i] = normalize(vec3(uLightPosition[i] - eyeCoordinates));\n" \
		"ambientLight[i] = uLa[i]*uKa;\n" \
		"diffusedLight[i] = uLd[i]*uKd*max(dot(lightDirection[i], transformedNormal), 0.0f);\n" \
		"reflectionVector[i] = reflect(-lightDirection[i], transformedNormal);\n" \
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], viewerVector), 0.0f), uMaterialShininess);\n" \
		"out_phong_ads_light = out_phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n" \
		"}\n" \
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
		"uniform vec4 uLightPosition[3];\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_viewerVector;\n" \
		"out vec3 out_transformedNormal;\n" \
		"out vec3 out_lightDirection[3];\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"out_transformedNormal = normalMatrix*aNormal;\n" \
		"out_viewerVector = -eyeCoordinates.xyz;\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"out_lightDirection[i] = vec3(uLightPosition[i] - eyeCoordinates);\n" \
		"}\n" \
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
		"in vec3 out_lightDirection[3];\n" \
		"in vec3 out_transformedNormal;\n" \
		"in vec3 out_viewerVector;\n" \
		"uniform vec3 uLa[3];\n" \
		"uniform vec3 uLd[3];\n" \
		"uniform vec3 uLs[3];\n" \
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
		"vec3 ambientLight[3];\n" \
		"vec3 diffusedLight[3];\n" \
		"vec3 reflectionVector[3];\n" \
		"vec3 specularLight[3];\n" \
		"vec3 normalisedLightDirection[3];\n" \
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"normalisedLightDirection[i] = normalize(out_lightDirection[i]);\n" \
		"ambientLight[i] = uLa[i]*uKa;\n" \
		"diffusedLight[i] = uLd[i]*uKd*max(dot(normalisedLightDirection[i], normalisedTransformedNormals), 0.0f);\n" \
		"reflectionVector[i] = reflect(-normalisedLightDirection[i], normalisedTransformedNormals);\n" \
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], normalisedViewerVector), 0.0f), uMaterialShininess);\n" \
		"phong_ads_light = phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n" \
		"}\n" \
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
	shaderProgramObject_pv = glCreateProgram();
	glAttachShader(shaderProgramObject_pv, vertexShaderObject_pv);
	glAttachShader(shaderProgramObject_pv, fragmentShaderObject_pv);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject_pv);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(shaderProgramObject_pv, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uModelMatrix");
	viewMatrixUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uViewMatrix");
	projectionMatrixUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uProjectionMatrix");
	laUniform_pv[0] = glGetUniformLocation(shaderProgramObject_pv, "uLa[0]");
	ldUniform_pv[0] = glGetUniformLocation(shaderProgramObject_pv, "uLd[0]");
	lsUniform_pv[0] = glGetUniformLocation(shaderProgramObject_pv, "uLs[0]");
	laUniform_pv[1] = glGetUniformLocation(shaderProgramObject_pv, "uLa[1]");
	ldUniform_pv[1] = glGetUniformLocation(shaderProgramObject_pv, "uLd[1]");
	lsUniform_pv[1] = glGetUniformLocation(shaderProgramObject_pv, "uLs[1]");
	laUniform_pv[2] = glGetUniformLocation(shaderProgramObject_pv, "uLa[2]");
	ldUniform_pv[2] = glGetUniformLocation(shaderProgramObject_pv, "uLd[2]");
	lsUniform_pv[2] = glGetUniformLocation(shaderProgramObject_pv, "uLs[2]");
	kaUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uKa");
	kdUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uKd");
	ksUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uKs");
	lightPositionUniform_pv[0] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[0]");
	lightPositionUniform_pv[1] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[1]");
	lightPositionUniform_pv[2] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[2]");
	materialShininessUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uMaterialShininess");
	LKeyPressedUniform_pv = glGetUniformLocation(shaderProgramObject_pv, "uLKeyPress");

	//per-fragment
	shaderProgramObject_pf = glCreateProgram();
	glAttachShader(shaderProgramObject_pf, vertexShaderObject_pf);
	glAttachShader(shaderProgramObject_pf, fragmentShaderObject_pf);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject_pf);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(shaderProgramObject_pf, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(hk_gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uModelMatrix");
	viewMatrixUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uViewMatrix");
	projectionMatrixUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uProjectionMatrix");
	laUniform_pf[0] = glGetUniformLocation(shaderProgramObject_pf, "uLa[0]");
	ldUniform_pf[0] = glGetUniformLocation(shaderProgramObject_pf, "uLd[0]");
	lsUniform_pf[0] = glGetUniformLocation(shaderProgramObject_pf, "uLs[0]");
	laUniform_pf[1] = glGetUniformLocation(shaderProgramObject_pf, "uLa[1]");
	ldUniform_pf[1] = glGetUniformLocation(shaderProgramObject_pf, "uLd[1]");
	lsUniform_pf[1] = glGetUniformLocation(shaderProgramObject_pf, "uLs[1]");
	laUniform_pf[2] = glGetUniformLocation(shaderProgramObject_pf, "uLa[2]");
	ldUniform_pf[2] = glGetUniformLocation(shaderProgramObject_pf, "uLd[2]");
	lsUniform_pf[2] = glGetUniformLocation(shaderProgramObject_pf, "uLs[2]");
	kaUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uKa");
	kdUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uKd");
	ksUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uKs");
	lightPositionUniform_pf[0] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[0]");
	lightPositionUniform_pf[1] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[1]");
	lightPositionUniform_pf[2] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[2]");
	materialShininessUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
	LKeyPressedUniform_pf = glGetUniformLocation(shaderProgramObject_pf, "uLKeyPress");

	//provide vertex position, color, normal, texcoord...
	getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
	gNumVertices = getNumberOfSphereVertices();
	gNumElements = getNumberOfSphereElements();

	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	//position
	glGenBuffers(1, &vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//normals
	glGenBuffers(1, &vbo_normal);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_normal);
	glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	// element vbo
	glGenBuffers(1, &vbo_element);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements), sphere_elements, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	// unbind vao
	glBindVertexArray(0);
	// *******************************************

	//depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

    //warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
	
	//initialization of three lights
	light[0].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[0].diffused = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	light[0].specular = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	light[0].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[1].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[1].diffused = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	light[1].specular = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	light[1].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[2].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[2].diffused = vec4(0.0f, 0.0f, 1.0f, 1.0f);
	light[2].specular = vec4(0.0f, 0.0f, 1.0f, 1.0f);
	light[2].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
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

	// Use shader program object and select corresponding uniforms
	GLuint currentShader;
	GLuint currentModelUniform, currentViewUniform, currentProjUniform;
	GLuint currentLaUniform[3], currentLdUniform[3], currentLsUniform[3];
	GLuint currentKaUniform, currentKdUniform, currentKsUniform;
	GLuint currentMatShineUniform, currentLightPosUniform[3], currentLKeyUniform;

	if (pv_pfToggle == 0) {
		currentShader = shaderProgramObject_pv;
		currentModelUniform = modelMatrixUniform_pv;
		currentViewUniform = viewMatrixUniform_pv;
		currentProjUniform = projectionMatrixUniform_pv;
		currentLaUniform[0] = laUniform_pv[0];
		currentLaUniform[1] = laUniform_pv[1];
		currentLaUniform[2] = laUniform_pv[2];
		currentLdUniform[0] = ldUniform_pv[0];
		currentLdUniform[1] = ldUniform_pv[1];
		currentLdUniform[2] = ldUniform_pv[2];
		currentLsUniform[0] = lsUniform_pv[0];
		currentLsUniform[1] = lsUniform_pv[1];
		currentLsUniform[2] = lsUniform_pv[2];
		currentKaUniform = kaUniform_pv;
		currentKdUniform = kdUniform_pv;
		currentKsUniform = ksUniform_pv;
		currentMatShineUniform = materialShininessUniform_pv;
		currentLightPosUniform[0] = lightPositionUniform_pv[0];
		currentLightPosUniform[1] = lightPositionUniform_pv[1];
		currentLightPosUniform[2] = lightPositionUniform_pv[2];
		currentLKeyUniform = LKeyPressedUniform_pv;
	}
	else {
		currentShader = shaderProgramObject_pf;
		currentModelUniform = modelMatrixUniform_pf;
		currentViewUniform = viewMatrixUniform_pf;
		currentProjUniform = projectionMatrixUniform_pf;
		currentLaUniform[0] = laUniform_pf[0];
		currentLaUniform[1] = laUniform_pf[1];
		currentLaUniform[2] = laUniform_pf[2];
		currentLdUniform[0] = ldUniform_pf[0];
		currentLdUniform[1] = ldUniform_pf[1];
		currentLdUniform[2] = ldUniform_pf[2];
		currentLsUniform[0] = lsUniform_pf[0];
		currentLsUniform[1] = lsUniform_pf[1];
		currentLsUniform[2] = lsUniform_pf[2];
		currentKaUniform = kaUniform_pf;
		currentKdUniform = kdUniform_pf;
		currentKsUniform = ksUniform_pf;
		currentMatShineUniform = materialShininessUniform_pf;
		currentLightPosUniform[0] = lightPositionUniform_pf[0];
		currentLightPosUniform[1] = lightPositionUniform_pf[1];
		currentLightPosUniform[2] = lightPositionUniform_pf[2];
		currentLKeyUniform = LKeyPressedUniform_pf;
	}

	glUseProgram(currentShader);

	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();

	//glTranslatef()
	translationMatrix = vmath::translate(0.0f, 0.0f, -3.0f);
	modelMatrix = translationMatrix;

	//send this matrix to the shader in uniform
	glUniformMatrix4fv(currentModelUniform, 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(currentViewUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(currentProjUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

	//light movements
	float lightRadius = 5.0f; 

	mat4 rotationMatrixLight1 = mat4::identity();
	mat4 rotationMatrixLight2 = mat4::identity();
	mat4 rotationMatrixLight3 = mat4::identity();

	rotationMatrixLight1 = vmath::rotate(hk_lightAngle0, 1.0f, 0.0f, 0.0f);
	vec4 light1InitialPos = vec4(0.0f, 0.0f, lightRadius, 1.0f);
	vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight1);
	light[0].position[0] = light1FinalPos[0];
	light[0].position[1] = light1FinalPos[1];
	light[0].position[2] = light1FinalPos[2];
	light[0].position[3] = 1.0f; 

	rotationMatrixLight2 = vmath::rotate(hk_lightAngle1, 0.0f, 1.0f, 0.0f);
	vec4 light2InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
	vec4 light2FinalPos = vec4(light2InitialPos * rotationMatrixLight2);
	light[1].position[0] = light2FinalPos[0];
	light[1].position[1] = light2FinalPos[1];
	light[1].position[2] = light2FinalPos[2];
	light[1].position[3] = 1.0f; 

	rotationMatrixLight3 = vmath::rotate(hk_lightAngle2, 0.0f, 0.0f, 1.0f);
	vec4 light3InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
	vec4 light3FinalPos = vec4(light3InitialPos * rotationMatrixLight3);
	light[2].position[0] = light3FinalPos[0];
	light[2].position[1] = light3FinalPos[1];
	light[2].position[2] = light3FinalPos[2];
	light[2].position[3] = 1.0f; 

	if (bLight == True) {
		glUniform3fv(currentLaUniform[0], 1, light[0].ambient);
		glUniform3fv(currentLdUniform[0], 1, light[0].diffused);
		glUniform3fv(currentLsUniform[0], 1, light[0].specular);
		glUniform3fv(currentLaUniform[1], 1, light[1].ambient);
		glUniform3fv(currentLdUniform[1], 1, light[1].diffused);
		glUniform3fv(currentLsUniform[1], 1, light[1].specular);
		glUniform3fv(currentLaUniform[2], 1, light[2].ambient);
		glUniform3fv(currentLdUniform[2], 1, light[2].diffused);
		glUniform3fv(currentLsUniform[2], 1, light[2].specular);
		glUniform3fv(currentKaUniform, 1, materialAmbient);
		glUniform3fv(currentKdUniform, 1, materialDiffused);
		glUniform3fv(currentKsUniform, 1, materialSpecular);
		glUniform1f(currentMatShineUniform, materialShininess);
		glUniform4fv(currentLightPosUniform[0], 1, light[0].position);
		glUniform4fv(currentLightPosUniform[1], 1, light[1].position);
		glUniform4fv(currentLightPosUniform[2], 1, light[2].position);
		glUniform1i(currentLKeyUniform, 1);
	}
	else {
		glUniform1i(currentLKeyUniform, 0);
	}

	//bind with vao
	glBindVertexArray(vao);
	//draw the vertex arrays
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
	glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
	//unbind with vao
	glBindVertexArray(0);
	//un-use shader program object
	glUseProgram(0);
	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void update(void)
{
    //code
	if (bLight)
	{
		//update red light position
		hk_lightAngle0 = hk_lightAngle0 + 1.0f;
		if (hk_lightAngle0 >= 360.0f) hk_lightAngle0 -= 360.0f;

		//update green light position
		hk_lightAngle1 = hk_lightAngle1 + 1.0f;
		if (hk_lightAngle1 >= 360.0f) hk_lightAngle1 -= 360.0f;

		//update blue light position
		hk_lightAngle2 = hk_lightAngle2 + 1.0f;
		if (hk_lightAngle2 >= 360.0f) hk_lightAngle2 -= 360.0f;
	}
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

    //free vbo of element
	if (vbo_element) {
		glDeleteBuffers(1, &vbo_element);
		vbo_element = 0;
	}
	//free vbo of normal
	if (vbo_normal) {
		glDeleteBuffers(1, &vbo_normal);
		vbo_normal = 0;
	}
    //free vbo of position
	if (vbo_position) {
		glDeleteBuffers(1, &vbo_position);
		vbo_position = 0;
	}
	//free vao
	if (vao) {
		glDeleteVertexArrays(1, &vao);
		vao = 0;
	}

	// delete/detach shader objects and delete shader program object
	if (shaderProgramObject_pv) {
		glUseProgram(shaderProgramObject_pv);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_pv, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_pv, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_pv, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_pv);
		shaderProgramObject_pv = 0;
	}
	// delete/detach shader objects and delete shader program object
	if (shaderProgramObject_pf) {
		glUseProgram(shaderProgramObject_pf);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_pf, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_pf, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_pf, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_pf);
		shaderProgramObject_pf = 0;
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