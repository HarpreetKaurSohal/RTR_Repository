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
#include<SOIL/SOIL.h>

#pragma comment(lib, "GLU32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define MAX_LIMIT_CUBE_TRANSLATE_X 8.0f
#define MIN_LIMIT_CUBE_TRANSLATE_X -8.0f
#define MAX_LIMIT_CUBE_TRANSLATE_Y 4.0f
#define MIN_LIMIT_CUBE_TRANSLATE_Y 0.0f
#define CLOSEST_LIMIT_CUBE_TRANSLATE_Z 5.0f
#define FARTHEST_LIMIT_CUBE_TRANSLATE_Z -20.0f
#define INCREMENT 0.1f
#define DECREMENT 0.1f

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

//Rotation angles
GLfloat hk_angleCube = 0.0f;

//Variables for lights
GLfloat hk_lightAmbient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat hk_lightDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat hk_lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat hk_lightPosition[] = { 0.0f, 5.0f, 10.0f, 1.0f };

GLfloat hk_materialAmbient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat hk_materialDiffused[] = { 1.0f, 0.0f, 0.0f, 1.0f };
GLfloat hk_materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat hk_materialShininess = 128.0f;

//texture related global variables
GLuint hk_textureMarble;

//special effects related variables
GLfloat hk_translateCubeX = 0.0f;
GLfloat hk_translateCubeY = 1.0f;
GLfloat hk_translateCubeZ = 0.0f;
GLfloat hk_cubeScale = 0.25f;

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
                    case XK_Right:
                        //to translate cube right
                        if (hk_translateCubeX < MAX_LIMIT_CUBE_TRANSLATE_X)
                        {
                            hk_translateCubeX += INCREMENT;
                        }
                        break;
                    case XK_Left:
                        //to translate cube left
                        if (hk_translateCubeX > MIN_LIMIT_CUBE_TRANSLATE_X)
                        {
                            hk_translateCubeX -= DECREMENT;
                        }
                        break;
                    case XK_Up:
                        //to translate cube up
                        if (hk_translateCubeY < MAX_LIMIT_CUBE_TRANSLATE_Y)
                        {
                            hk_translateCubeY += INCREMENT;
                        }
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
                    case 'D':
                    case 'd':
                        //to translate cube downwards
                        if (hk_translateCubeY > MIN_LIMIT_CUBE_TRANSLATE_Y)
                        {
                            hk_translateCubeY -= DECREMENT;
                        }
                        break;
                    case 'A':
                    case 'a':
                        //to translate cube towards the viewer
                        if (hk_translateCubeZ < CLOSEST_LIMIT_CUBE_TRANSLATE_Z)
                        {
                            hk_translateCubeZ += INCREMENT;
                        }
                        break;
                    case 'S':
                    case 's':
                        //to translate cube away from the viewer
                        if (hk_translateCubeZ > FARTHEST_LIMIT_CUBE_TRANSLATE_Z)
                        {
                            hk_translateCubeZ -= DECREMENT;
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
      Bool loadGLTexture(GLuint*, const char*);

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

     if (loadGLTexture(&hk_textureMarble, "marble.bmp") == False)
	{
		fprintf(hk_gpFile, "Failed to load marble Texture!\n");
		return -6;
	}

    //light configuration
	glLightfv(GL_LIGHT0, GL_AMBIENT, hk_lightAmbient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, hk_lightDiffused);
	glLightfv(GL_LIGHT0, GL_SPECULAR, hk_lightSpecular);
	glLightfv(GL_LIGHT0, GL_POSITION, hk_lightPosition);
	glEnable(GL_LIGHT0);

	glMaterialfv(GL_FRONT, GL_AMBIENT, hk_materialAmbient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, hk_materialDiffused);
	glMaterialfv(GL_FRONT, GL_SPECULAR, hk_materialSpecular);
	glMaterialf(GL_FRONT, GL_SHININESS, hk_materialShininess);

	glEnable(GL_NORMALIZE);
	glEnable(GL_AUTO_NORMAL);

	glEnable(GL_TEXTURE_2D);
    return 0;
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
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, width, height, GL_RGB, GL_UNSIGNED_BYTE, imageData);

	glBindTexture(GL_TEXTURE_2D, 0);
    SOIL_free_image_data(imageData);
    return True;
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
    //function declaration 
	void drawLitCube(void);
	void loadFloor(void);

	//clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	//set matrix to model view mode
	glMatrixMode(GL_MODELVIEW);
	//set into identity matrix
	glLoadIdentity();

	//set up camera
	gluLookAt(0.0f, 5.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	//render the actual cube
	glPushMatrix();
	//translate triangle backwards by z and left direction by x
	glTranslatef(hk_translateCubeX, hk_translateCubeY, hk_translateCubeZ);
	glScalef(hk_cubeScale, hk_cubeScale, hk_cubeScale);

	//CUBE
	glRotatef(hk_angleCube, 1.0f, 0.0f, 0.0f);
	glRotatef(hk_angleCube, 0.0f, 1.0f, 0.0f);
	glRotatef(hk_angleCube, 0.0f, 0.0f, 1.0f);

	//draw cube
	drawLitCube();
	glPopMatrix();

	//to make reflection realistic
	//my floor will have reflection of my cube 
	//make my floor as stencil, we dont need depth testing
	glDisable(GL_DEPTH_TEST);
	//we want to mask our colors
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
	//enable stencil test
	glEnable(GL_STENCIL_TEST);
	//how will be my stencil mark
	//always pass the stencil test
	glStencilFunc(GL_ALWAYS, 1, 1);
	//what should be done wherever stencil mark are created
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	//this call will not render the floor, this is the definition of stencil created above
	loadFloor();

	//render the reflected cube
	//enable depth now 
	glEnable(GL_DEPTH_TEST);
	//we want our colors back
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	//draw only where there is one stored on stencil buffer
	glStencilFunc(GL_EQUAL, 1, 1);
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

	glPushMatrix();
	//translate triangle backwards by z and left direction by x
	glScalef(1.0f, 0.0f, 1.0f);
	glTranslatef(hk_translateCubeX, hk_translateCubeY, hk_translateCubeZ);
	glScalef(hk_cubeScale, hk_cubeScale, hk_cubeScale);

	//CUBE
	glRotatef(hk_angleCube, 1.0f, 0.0f, 0.0f);
	glRotatef(hk_angleCube, 0.0f, 1.0f, 0.0f);
	glRotatef(hk_angleCube, 0.0f, 0.0f, 1.0f);

	//draw cube
	drawLitCube();
	glPopMatrix();
	//disable stencil buffer
	glDisable(GL_STENCIL_TEST);

	//render the floor
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(1.0f, 1.0f, 1.0f, 0.7f);
	//draw floor
	loadFloor();
	glDisable(GL_BLEND);

	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void loadFloor(void)
{
	//code
	//translate triangle backwards by z
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -2.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glScalef(5.0f, 5.0f, 0.0f);

	glBindTexture(GL_TEXTURE_2D, hk_textureMarble);

	//draw rectangle
	glBegin(GL_QUADS);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(1.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 0.0f);
	glEnd();

	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
}

void drawLitCube(void)
{
	//code
	glEnable(GL_LIGHTING);
	glBegin(GL_QUADS);
	//FrontFace
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);
	//RightFace
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);
	//BackFace
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	//LeftFace
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);
	//TopFace
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-1.0f, 1.0f, -1.0f);
	glVertex3f(1.0f, 1.0f, -1.0f);
	glVertex3f(1.0f, 1.0f, 1.0f);
	glVertex3f(-1.0f, 1.0f, 1.0f);
	//BottomFace
	glNormal3f(0.0f, -1.0f, 0.0f);
	glVertex3f(-1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, -1.0f);
	glVertex3f(1.0f, -1.0f, 1.0f);
	glVertex3f(-1.0f, -1.0f, 1.0f);
	glEnd();
	glDisable(GL_LIGHTING);

}

void update(void)
{
	//code
	hk_angleCube += 1.0f;
	if (hk_angleCube >= 360.0f)
	{
		hk_angleCube -= 360.0f;
	}
}

void uninitialize(void) {
    GLXContext currentContext = glXGetCurrentContext();

    //code
    if(currentContext && currentContext == hk_glxContext)
    {
        glXMakeCurrent(hk_gpDisplay, 0, 0);
    }
    //clear textures
	if (hk_textureMarble) {
		glDeleteTextures(1, &hk_textureMarble);
		hk_textureMarble = 0;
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