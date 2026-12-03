//standard headers
#include<stdio.h>
#include<stdlib.h> //for exit
#include<memory.h> //for memset
#include<math.h>

//xlib headers
#include<X11/Xlib.h> //for all xlib APIs
#include<X11/Xutil.h> 
#include<X11/XKBlib.h> //keyboard related xlib api

//opengl related headers
#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glx.h> //for bridging api 

#pragma comment(lib, "GLU32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

typedef struct {
	float r;
	float g;
	float b;
} Color3f;

typedef struct {
	float p0[2];
	float p1[2];
	float p2[2];
	float p3[2];
	char color[2];
} QuadCoords;

typedef struct {
	QuadCoords quads[35];
} DynamicBharat;

DynamicBharat hk_bharat;

//Global variables
Display *hk_gpDisplay = NULL;
XVisualInfo *hk_visualInfo = NULL;
Window hk_window;
Colormap hk_colormap;
Bool hk_bFullscreen = False;
char hk_gszLogFileName[] = "Log.txt";
FILE* hk_gpFile = NULL;
Bool hk_bActiveWindow = False;

//opengl related variable
GLXContext hk_glxContext = NULL;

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
    int framebufferAttributes[] = 
        {
            GLX_DOUBLEBUFFER,
            GLX_RGBA,
            GLX_RED_SIZE, 8,
            GLX_GREEN_SIZE, 8,
            GLX_BLUE_SIZE, 8,
            GLX_ALPHA_SIZE, 8,
            None
        };
    Bool bDone = False;

    //code
    //create File and check if created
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

    //xclient connects with xserver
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

    //get visual info
    hk_visualInfo = glXChooseVisual(hk_gpDisplay, defaultScreen, framebufferAttributes);
    if(hk_visualInfo== NULL) {
        fprintf(hk_gpFile, "glXChooseVisual failed!");
        uninitialize();
        exit(EXIT_FAILURE);
    }

    //set hk_window attributes
    memset((void*)&windowAttributes, 0, sizeof(XSetWindowAttributes));
    windowAttributes.border_pixel = 0;
    windowAttributes.background_pixmap = 0;
    windowAttributes.background_pixel = XBlackPixel(hk_gpDisplay, hk_visualInfo->screen);
    windowAttributes.hk_colormap = XCreateColormap(
                                    hk_gpDisplay, 
                                    XRootWindow(hk_gpDisplay, hk_visualInfo->screen),
                                    hk_visualInfo->visual,
                                    AllocNone);
    windowAttributes.event_mask = KeyPressMask | ButtonPressMask | FocusChangeMask | StructureNotifyMask | ExposureMask;
    hk_colormap = windowAttributes.hk_colormap;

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
    event.xclient.hk_window = hk_window;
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
    void initBharat(void);

    //code
    hk_glxContext = glXCreateContext(hk_gpDisplay, hk_visualInfo, NULL, True);
    if(hk_glxContext == NULL)
    {
        fprintf(hk_gpFile, "glxCreateContext failed to create glx context.\n");
        return -1;
    }

    glXMakeCurrent(hk_gpDisplay, hk_window, hk_glxContext);

    //print opengl info
	printGLInfo();

    //clearColor
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    initBharat();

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
    //set matrix projection mode
	glMatrixMode(GL_PROJECTION);
	//set into identity matrix
	glLoadIdentity();

	//do perspective projection
	gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
    //code
    Color3f getColor(char);

	int iNumOfQuads= sizeof(hk_bharat.quads) / sizeof(hk_bharat.quads[0]);

	glClear(GL_COLOR_BUFFER_BIT);
	glTranslatef(0.0f, 0.0f, -3.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	for (int i = 0; i < iNumOfQuads; i++) {
		glBegin(GL_QUADS);
		Color3f firstColor = getColor(hk_bharat.quads[i].color[0]);
		glColor3f(firstColor.r, firstColor.g, firstColor.b);
		glVertex3f(hk_bharat.quads[i].p0[0], hk_bharat.quads[i].p0[1], 0.0f);
		glVertex3f(hk_bharat.quads[i].p1[0], hk_bharat.quads[i].p1[1], 0.0f);
		Color3f secondColor = getColor(hk_bharat.quads[i].color[1]);
		glColor3f(secondColor.r, secondColor.g, secondColor.b);
		glVertex3f(hk_bharat.quads[i].p2[0], hk_bharat.quads[i].p2[1], 0.0f);
		glVertex3f(hk_bharat.quads[i].p3[0], hk_bharat.quads[i].p3[1], 0.0f);
		glEnd();
	}
    
	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

Color3f getColor(char color) {
	Color3f c;
	switch (color) {
	case 'o': c.r = 1.0f; c.g = 0.6f; c.b = 0.2f; break;  
	case 'w': c.r = 1.0f; c.g = 1.0f; c.b = 1.0f; break;  
	case 'g': c.r = 0.0745f; c.g = 0.5333f; c.b = 0.0314f; break;  
	default:  c.r = 1.0f; c.g = 1.0f; c.b = 1.0f; break; 
	}
	return c;
}

void initBharat(void) {
	//b
	hk_bharat.quads[0] = (QuadCoords){ {-0.85, 0.2}, {-0.8, 0.2}, {-0.8, 0.0}, {-0.85, 0.0}, {'o', 'w'}};
	hk_bharat.quads[1] = (QuadCoords){ {-0.85, 0.0}, {-0.8, 0.0}, {-0.8, -0.2}, {-0.85, -0.2}, {'w', 'g'}};
	hk_bharat.quads[2] = (QuadCoords){ {-0.8, 0.2}, {-0.8, 0.15}, {-0.65, 0.15}, {-0.65, 0.2}, {'o', 'o'}};
	hk_bharat.quads[3] = (QuadCoords){ {-0.65, 0.2}, {-0.6, 0.15}, {-0.6, 0.05}, {-0.65, 0.0}, {'o', 'w'}};
	hk_bharat.quads[4] = (QuadCoords){ {-0.8, 0.025}, {-0.65, 0.025}, {-0.65, -0.025}, {-0.8, -0.025}, {'w', 'w'}};
	hk_bharat.quads[5] = (QuadCoords){ {-0.65, 0.0}, {-0.6, -0.05}, {-0.6, -0.15}, {-0.65, -0.2}, {'w', 'g'}};
	hk_bharat.quads[6] = (QuadCoords){ {-0.8, -0.15}, {-0.65, -0.15}, {-0.65, -0.2}, {-0.8, -0.2}, {'g', 'g'}};

	//h
	hk_bharat.quads[7] = (QuadCoords){ {-0.55, 0.2}, {-0.5, 0.2}, {-0.5, 0.0}, {-0.55, 0.0}, {'o', 'w'}};
	hk_bharat.quads[8] = (QuadCoords){ {-0.55, 0.0}, {-0.5, 0.0}, {-0.5, -0.2}, {-0.55, -0.2}, {'w', 'g'}};
	hk_bharat.quads[9] = (QuadCoords){ {-0.5, 0.025}, {-0.35, 0.025}, {-0.35, -0.025}, {-0.5, -0.025}, {'w', 'w'}};
	hk_bharat.quads[10] = (QuadCoords){ {-0.35, 0.2}, {-0.3, 0.2}, {-0.3, 0.0}, {-0.35, 0.0}, {'o', 'w'}};
	hk_bharat.quads[11] = (QuadCoords){ {-0.35, 0.0}, {-0.3, 0.0}, {-0.3, -0.2}, {-0.35, -0.2}, {'w', 'g'}};

	//a
	hk_bharat.quads[12] = (QuadCoords){ {-0.25, 0.15}, {-0.2, 0.2}, {-0.2, 0.0}, {-0.25, 0.0}, {'o', 'w'}};
	hk_bharat.quads[13] = (QuadCoords){ {-0.25, 0.0}, {-0.2, 0.0}, {-0.2, -0.2}, {-0.25, -0.2}, {'w', 'g'}};
	hk_bharat.quads[14] = (QuadCoords){ {-0.2, 0.2}, {-0.05, 0.2}, {-0.05, 0.15}, {-0.2, 0.15}, {'o', 'o'}};
	hk_bharat.quads[15] = (QuadCoords){ {-0.2, 0.025}, {-0.05, 0.025}, {-0.05, -0.025}, {-0.2, -0.025}, {'w', 'w'}};
	hk_bharat.quads[16] = (QuadCoords){ {-0.05, 0.2}, {0.0, 0.15}, {0.0, 0.0}, {-0.05, 0.0}, {'o', 'w'}};
	hk_bharat.quads[17] = (QuadCoords){ {-0.05, 0.0}, {0.0, 0.0}, {0.0, -0.2}, {-0.05, -0.2}, {'w', 'g'}};

	//r
	hk_bharat.quads[18] = (QuadCoords){ {0.05, 0.15}, {0.1, 0.2}, {0.1, 0.0}, {0.05, 0.0}, {'o', 'w'}};
	hk_bharat.quads[19] = (QuadCoords){ {0.05, 0.0}, {0.1, 0.0}, {0.1, -0.2}, {0.05, -0.2}, {'w', 'g'}};
	hk_bharat.quads[20] = (QuadCoords){ {0.1, 0.2}, {0.25, 0.2}, {0.25, 0.15}, {0.1, 0.15}, {'o', 'o'}};
	hk_bharat.quads[21] = (QuadCoords){ {0.25, 0.2}, {0.3, 0.15}, {0.3, -0.025}, {0.25, -0.025}, {'o', 'w'}};
	hk_bharat.quads[22] = (QuadCoords){ {0.25, 0.025}, {0.25, -0.025}, {0.1, -0.025}, {0.1, 0.025}, {'w', 'w'}};
	hk_bharat.quads[23] = (QuadCoords){ {0.1, -0.025}, {0.15, -0.025}, {0.3, -0.2}, {0.25, -0.2}, {'w', 'g'}};

	//a
	hk_bharat.quads[24] = (QuadCoords){ {0.35, 0.15}, {0.4, 0.2}, {0.4, 0.0}, {0.35, 0.0}, {'o', 'w'}};
	hk_bharat.quads[25] = (QuadCoords){ {0.35, 0.0}, {0.4, 0.0}, {0.4, -0.2}, {0.35, -0.2}, {'w', 'g'}};
	hk_bharat.quads[26] = (QuadCoords){ {0.4, 0.2}, {0.55, 0.2}, {0.55, 0.15}, {0.4, 0.15}, {'o', 'o'}};
	hk_bharat.quads[27] = (QuadCoords){ {0.4, 0.025}, {0.55, 0.025}, {0.55, -0.025}, {0.4, -0.025}, {'w', 'w'}};
	hk_bharat.quads[28] = (QuadCoords){ {0.55, 0.2}, {0.6, 0.15}, {0.6, 0.0}, {0.55, 0.0}, {'o', 'w'}};
	hk_bharat.quads[29] = (QuadCoords){ {0.55, 0.0}, {0.6, 0.0}, {0.6, -0.2}, {0.55, -0.2}, {'w', 'g'}};

	//t
	hk_bharat.quads[30] = (QuadCoords){ {0.65, 0.2}, {0.9, 0.2}, {0.9, 0.15}, {0.65, 0.15}, {'o', 'o'}};
	hk_bharat.quads[31] = (QuadCoords){ {0.75, 0.15}, {0.8, 0.15}, {0.8, 0.0}, {0.75, 0.0}, {'o', 'w'}};
	hk_bharat.quads[32] = (QuadCoords){ {0.75, 0.0}, {0.8, 0.0}, {0.8, -0.2}, {0.75, -0.2}, {'w', 'g'}};
}

void update(void)
{
    //code
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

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
        free(hk_visualInfo);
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