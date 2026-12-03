//standard headers
#include<stdio.h>
#include<stdlib.h> //for exit
#include<memory.h> //for memset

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

//solarsystem related variables
int year = 0;
int date = 0;
GLUquadric *quadric = NULL;

//red light
GLfloat hk_lightAmbient0[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_lightDiffused0[] = { 1.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_lightSpecular0[] = { 1.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_lightPosition0[] = { 0.0f, 0.0f, 0.0f, 1.0f };

//green
GLfloat hk_lightAmbient1[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_lightDiffused1[] = { 0.0f, 1.0f, 0.0f, 1.0f };
GLfloat hk_lightSpecular1[] = { 0.0f, 1.0f, 0.0f, 1.0f };
GLfloat hk_lightPosition1[] = { 0.0f, 0.0f, 0.0f, 1.0f };

//blue
GLfloat hk_lightAmbient2[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_lightDiffused2[] = { 0.0f, 0.0f, 1.0f, 1.0f };
GLfloat hk_lightSpecular2[] = { 0.0f, 0.0f, 1.0f, 1.0f };
GLfloat hk_lightPosition2[] = { 0.0f, 0.0f, 0.0f, 1.0f };

GLfloat hk_materialAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_materialDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat hk_materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat hk_materialShininess = 50.0f;

GLfloat hk_lightAngle0 = 0.0f;
GLfloat hk_lightAngle1 = 0.0f;
GLfloat hk_lightAngle2 = 0.0f;

Bool bLight = False;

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
            GLX_DEPTH_SIZE, 24,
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
                    case 'L':
                    case 'l':
                        if (bLight == False)
                        {
                            bLight = True;
                            glEnable(GL_LIGHTING);
                        }
                        else {
                            bLight = False;
                            glDisable(GL_LIGHTING);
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
    void resize(int, int);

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

    //depth related function calls
	glShadeModel(GL_SMOOTH);
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    //clearColor
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    //initialize quadric
	quadric = gluNewQuadric();

    //set polygon property
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glLightfv(GL_LIGHT0, GL_AMBIENT, hk_lightAmbient0);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, hk_lightDiffused0);
	glLightfv(GL_LIGHT0, GL_SPECULAR, hk_lightSpecular0);
	glEnable(GL_LIGHT0);

	glLightfv(GL_LIGHT1, GL_AMBIENT, hk_lightAmbient1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, hk_lightDiffused1);
	glLightfv(GL_LIGHT1, GL_SPECULAR, hk_lightSpecular1);
	glEnable(GL_LIGHT1);

	glLightfv(GL_LIGHT2, GL_AMBIENT, hk_lightAmbient2);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, hk_lightDiffused2);
	glLightfv(GL_LIGHT2, GL_SPECULAR, hk_lightSpecular2);
	glEnable(GL_LIGHT2);

	glMaterialfv(GL_FRONT, GL_AMBIENT, hk_materialAmbient); 
	glMaterialfv(GL_FRONT, GL_DIFFUSE, hk_materialDiffused);
	glMaterialfv(GL_FRONT, GL_SPECULAR, hk_materialSpecular);
	glMaterialf(GL_FRONT, GL_SHININESS, hk_materialShininess);

    //warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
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
    //clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //set matrix to model view mode
	glMatrixMode(GL_MODELVIEW);
	//set into identity matrix
	glLoadIdentity();

    glPushMatrix();
	//translate model backwards by z
	glTranslatef(0.0f, 0.0f, -3.0f);

	//Code for sphere
	//adjust the poles of sphere of sun
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

	//redlight rotation
	glPushMatrix();
	glRotatef(hk_lightAngle0, 1.0f, 0.0f, 0.0f);
	//use other axis position which is not rotating, x axis rotating, so we will update 1, 2 lightposition
	hk_lightPosition0[2] = hk_lightAngle0;
	glLightfv(GL_LIGHT0, GL_POSITION, hk_lightPosition0);
	glPopMatrix();

	//greenlight
	glPushMatrix();
	glRotatef(hk_lightAngle1, 0.0f, 1.0f, 0.0f);
	hk_lightPosition1[0] = hk_lightAngle1;
	glLightfv(GL_LIGHT1, GL_POSITION, hk_lightPosition1);
	glPopMatrix();

	//bluelight
	glPushMatrix();
	glRotatef(hk_lightAngle2, 0.0f, 0.0f, 1.0f);
	hk_lightPosition2[1] = hk_lightAngle2;
	glLightfv(GL_LIGHT2, GL_POSITION, hk_lightPosition2);
	glPopMatrix();

	//make sun yellow
	//glColor3f(1.0f, 1.0f, 0.0f);
	gluSphere(quadric, 0.75f, 30, 30);
	glPopMatrix();

	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void update(void)
{
    //code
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
    //clear quardric
	if (quadric)
	{
		gluDeleteQuadric(quadric);
		quadric = NULL;
	}
    //close the file
	if (hk_gpFile)
	{
		fprintf(hk_gpFile, "Program terminated successfully!");
		fclose(hk_gpFile);
		hk_gpFile = NULL;
	}
}