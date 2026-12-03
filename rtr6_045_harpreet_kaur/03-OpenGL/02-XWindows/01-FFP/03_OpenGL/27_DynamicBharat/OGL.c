//standard headers
#include<stdio.h>
#include<stdlib.h> //for exit
#include<memory.h> //for memset
#include<math.h>
#include <time.h>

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
#define PI 3.14

float hk_tiranga[3][3] = { { 1.0f, 0.6f, 0.2f }, { 1.0f, 1.0f, 1.0f}, {0.0745f, 0.5333, 0.0314f} };

typedef struct {
	float r;
	float g;
	float b;
} Color3f;

typedef struct {
	float p0[2];
	float p1[2];
	float p2[2];
} BiezierPoints;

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

typedef struct {
	float xCoord;
	float yCoord;
} TranslateCoord;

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
TranslateCoord hk_gbBCoord = { -1.0f, 0.0f };
TranslateCoord hk_gbHCoord = { -1.0f, 1.0f };
TranslateCoord hk_gbA1Coord = { -1.0f, -1.0f };
TranslateCoord hk_gbRCoord = { 1.0f, 1.0f };
TranslateCoord hk_gbA2Coord = { 1.0f, -1.0f };
TranslateCoord hk_gbTCoord = { 1.0f, 0.0f };
TranslateCoord hk_gbOJetCoord = { -1.0f, 1.0f };
TranslateCoord hk_gbWJetCoord = { -1.0f, 0.0f };
TranslateCoord hk_gbGJetCoord = { -1.0f, 1.0f };
float hk_gbBTransparency = 0.0f;
float hk_gbHTransparency = 0.0f;
float hk_gbA1Transparency = 0.0f;
float hk_gbRTransparency = 0.0f;
float hk_gbA2Transparency = 0.0f;
float hk_gbTTransparency = 0.0f;
float hk_gbChakraScale = 0.8f;
float hk_gbJyotScale = 0.0f;
float hk_gbSceneOneScale = 0.0f;
float hk_gbSceneTwoScale = 1.0f;
GLfloat hk_gbAngleChakra = 0.0f;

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
    void initBharat(void);

    //code
    hk_glxContext = glXCreateContext(hk_gpDisplay, hk_visualInfo, NULL, True);
    if(hk_glxContext == NULL)
    {
        fprintf(hk_gpFile, "glxCreateContext failed to create glx context.\n");
        return -1;
    }

    glXMakeCurrent(hk_gpDisplay, hk_window, hk_glxContext);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	initBharat();

    //clearColor
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    return 0;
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
    void SceneOne(void);
	void SceneTwo(void);

	glClear(GL_COLOR_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (hk_gbSceneOneScale < 1.0f)
	{
		glPushMatrix();
		SceneOne();
		glPopMatrix();

		glPushMatrix();
		glTranslatef(0.0f, 0.0f, -3.0f);
		glBegin(GL_QUADS);
		glColor4f(0.0f, 0.0f, 0.0f, hk_gbSceneOneScale);
		glVertex3f(1.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, -1.0f, 0.0f);
		glVertex3f(1.0f, -1.0f, 0.0f);
		glEnd();
		glPopMatrix();
	}

	if (hk_gbSceneOneScale >= 1.0f)
	{
		glPushMatrix();
		glTranslatef(0.0f, 0.0f, -3.0f);
		glScalef(2.0f, 2.0f, 2.0f);
		SceneTwo();
		glPopMatrix();

		glPushMatrix();
		glTranslatef(0.0f, 0.0f, -3.0f);
		glScalef(2.0f, 2.0f, 2.0f);
		glBegin(GL_QUADS);
		glColor4f(0.0f, 0.0f, 0.0f, hk_gbSceneTwoScale);
		glVertex3f(1.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, 1.0f, 0.0f);
		glVertex3f(-1.0f, -1.0f, 0.0f);
		glVertex3f(1.0f, -1.0f, 0.0f);
		glEnd();
		glPopMatrix();
	}

	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void SceneOne(void)
{
	void createLetter(int, float);
	int getSize(int, int[]);
	void drawJet(char color);

	int lettersSize[6] = { 7, 5, 6, 6, 6, 3 };
	int tosize, fromsize;
	int iNumOfQuads = sizeof(hk_bharat.quads) / sizeof(hk_bharat.quads[0]);

	//b
	tosize = getSize(0, lettersSize);
	for (int i = 0; i < tosize; i++)
	{
		glPushMatrix();
		glTranslatef(hk_gbBCoord.xCoord, hk_gbBCoord.yCoord, -3.0f);
		createLetter(i, hk_gbBTransparency);
		glPopMatrix();
	}

	//h
	fromsize = getSize(0, lettersSize);
	tosize = getSize(1, lettersSize);
	if (hk_gbBCoord.xCoord >= 0.0f)
	{
		for (int i = fromsize; i < tosize; i++)
		{
			glPushMatrix();
			glTranslatef(hk_gbHCoord.xCoord, hk_gbHCoord.yCoord, -3.0f);
			createLetter(i, hk_gbHTransparency);
			glPopMatrix();
		}
	}

	//a
	fromsize = getSize(1, lettersSize);
	tosize = getSize(2, lettersSize);
	if (hk_gbHCoord.xCoord >= 0.0f && hk_gbHCoord.yCoord <= 0.0f)
	{
		for (int i = fromsize; i < tosize; i++)
		{
			glPushMatrix();
			glTranslatef(hk_gbA1Coord.xCoord, hk_gbA1Coord.yCoord, -3.0f);
			createLetter(i, hk_gbA1Transparency);
			glPopMatrix();
		}
	}

	//r
	fromsize = getSize(2, lettersSize);
	tosize = getSize(3, lettersSize);
	if (hk_gbA1Coord.xCoord >= 0.0f && hk_gbA1Coord.yCoord >= 0.0f)
	{
		for (int i = fromsize; i < tosize; i++)
		{
			glPushMatrix();
			glTranslatef(hk_gbRCoord.xCoord, hk_gbRCoord.yCoord, -3.0f);
			createLetter(i, hk_gbRTransparency);
			glPopMatrix();
		}
	}

	//a
	fromsize = getSize(3, lettersSize);
	tosize = getSize(4, lettersSize);
	if (hk_gbRCoord.xCoord <= 0.0f && hk_gbRCoord.yCoord <= 0.0f)
	{
		for (int i = fromsize; i < tosize; i++)
		{
			glPushMatrix();
			glTranslatef(hk_gbA2Coord.xCoord, hk_gbA2Coord.yCoord, -3.0f);
			createLetter(i, hk_gbA2Transparency);
			glPopMatrix();
		}
	}

	//t
	fromsize = getSize(4, lettersSize);
	tosize = getSize(5, lettersSize);
	if (hk_gbA2Coord.xCoord <= 0.0f && hk_gbA2Coord.yCoord >= 0.0f)
	{
		for (int i = fromsize; i < tosize; i++)
		{
			glPushMatrix();
			glTranslatef(hk_gbTCoord.xCoord, hk_gbTCoord.yCoord, -3.0f);
			createLetter(i, hk_gbTTransparency);
			glPopMatrix();
		}
	}

	if (hk_gbTCoord.xCoord <= 0.0f)
	{
		//orangejet
		glPushMatrix();
		glTranslatef(hk_gbOJetCoord.xCoord, hk_gbOJetCoord.yCoord, -2.5f);
		glScalef(0.2f, 0.2f, 0.2f);
		drawJet('o');
		glPopMatrix();

		//whitejet
		glPushMatrix();
		glTranslatef(hk_gbWJetCoord.xCoord, hk_gbWJetCoord.yCoord, -2.5f);
		glScalef(0.2f, 0.2f, 0.2f);
		drawJet('w');
		glPopMatrix();

		//greenjet
		glPushMatrix();
		glTranslatef(hk_gbGJetCoord.xCoord, hk_gbGJetCoord.yCoord, -2.5f);
		glScalef(0.2f, 0.2f, 0.2f);
		drawJet('g');
		glPopMatrix();
	}
}

void SceneTwo(void)
{
	void drawAshokChakra(float, float);
	void drawAmarJawanJyot(void);

	//flag
	glBegin(GL_QUADS);
	glColor3f(hk_tiranga[0][0], hk_tiranga[0][1], hk_tiranga[0][2]);
	glVertex3f(1.0f, 1.0f, 0.0f);
	glVertex3f(-1.0f, 1.0f, 0.0f);
	glColor3f(hk_tiranga[1][0], hk_tiranga[1][1], hk_tiranga[1][2]);
	glVertex3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.0f, 0.0f, 0.0f);

	glColor3f(hk_tiranga[1][0], hk_tiranga[1][1], hk_tiranga[1][2]);
	glVertex3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-1.0f, 0.0f, 0.0f);
	glColor3f(hk_tiranga[2][0], hk_tiranga[2][1], hk_tiranga[2][2]);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 0.0f);
	glEnd();

	//ashok chakra
	glPushMatrix();
	glRotatef(hk_gbAngleChakra, 0.0f, 0.0f, 1.0f);
	glScalef(hk_gbChakraScale, hk_gbChakraScale, hk_gbChakraScale);
	drawAshokChakra(0.0f, 0.0f);
	glPopMatrix();

	//draw AJJ
	glPushMatrix();
	glScalef(hk_gbJyotScale, hk_gbJyotScale, hk_gbJyotScale);
	drawAmarJawanJyot();
	glPopMatrix();
}

void drawAmarJawanJyot(void)
{
	glColor4f(0.0f, 0.0f, 0.0f, hk_gbJyotScale);
	glBegin(GL_QUADS);
	glVertex3f(0.15f, -0.3f, 0.0f);
	glVertex3f(-0.15f, -0.3f, 0.0f);
	glVertex3f(-0.15f, -0.4f, 0.0f);
	glVertex3f(0.15f, -0.4f, 0.0f);

	glVertex3f(0.1f, -0.25f, 0.0f);
	glVertex3f(-0.1f, -0.25f, 0.0f);
	glVertex3f(-0.1f, -0.3f, 0.0f);
	glVertex3f(0.1f, -0.3f, 0.0f);

	glVertex3f(0.005f, -0.25f, 0.0f);
	glVertex3f(-0.005f, -0.25f, 0.0f);
	glVertex3f(-0.005f, -0.1f, 0.0f);
	glVertex3f(0.005f, -0.1f, 0.0f);

	glVertex3f(0.015f, -0.05f, 0.0f);
	glVertex3f(-0.015f, -0.05f, 0.0f);
	glVertex3f(-0.015f, -0.1f, 0.0f);
	glVertex3f(0.015f, -0.1f, 0.0f);

	glVertex3f(0.025f, 0.05f, 0.0f);
	glVertex3f(-0.025f, 0.05f, 0.0f);
	glVertex3f(-0.025f, -0.05f, 0.0f);
	glVertex3f(0.025f, -0.05f, 0.0f);

	glVertex3f(0.015f, 0.13f, 0.0f);
	glVertex3f(-0.015f, 0.13f, 0.0f);
	glVertex3f(-0.015f, 0.05f, 0.0f);
	glVertex3f(0.015f, 0.05f, 0.0f);

	glVertex3f(0.06f, 0.18f, 0.0f);
	glVertex3f(0.0f, 0.18f, 0.0f);
	glVertex3f(-0.015f, 0.13f, 0.0f);
	glVertex3f(0.015f, 0.13f, 0.0f);

	glVertex3f(0.1f, 0.28f, 0.0f);
	glVertex3f(0.0f, 0.26f, 0.0f);
	glVertex3f(0.0f, 0.18f, 0.0f);
	glVertex3f(0.06f, 0.18f, 0.0f);

	glVertex3f(0.015f, 0.13f, 0.0f);
	glVertex3f(0.113f, 0.15f, 0.0f);
	glVertex3f(0.113f, 0.1f, 0.0f);
	glVertex3f(0.015f, 0.075f, 0.0f);

	glVertex3f(0.025f, 0.045f, 0.0f);
	glVertex3f(0.08f, 0.012f, 0.0f);
	glVertex3f(0.08f, -0.02f, 0.0f);
	glVertex3f(0.025f, 0.01f, 0.0f);

	glVertex3f(-0.057f, 0.27f, 0.0f);
	glVertex3f(-0.05f, 0.26f, 0.0f);
	glVertex3f(0.15f, 0.29f, 0.0f);
	glVertex3f(0.157f, 0.3f, 0.0f);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(-0.04f, 0.27f, 0.0f);
	glVertex3f(-0.053f, 0.33f, 0.0f);
	glVertex3f(-0.035f, 0.35f, 0.0f);
	glVertex3f(0.008f, 0.38f, 0.0f);
	glVertex3f(0.05f, 0.382f, 0.0f);
	glVertex3f(0.1f, 0.38f, 0.0f);
	glVertex3f(0.14f, 0.355f, 0.0f);
	glVertex3f(0.14f, 0.29f, 0.0f);
	glEnd();

	glLineWidth(2);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.015f, -0.1f, 0.0f);
	glVertex3f(0.15f, 0.0f, 0.0f);
	glVertex3f(0.15f, 0.15f, 0.0f);
	glVertex3f(0.1f, 0.28f, 0.0f);
	glEnd();

	glBegin(GL_LINE_STRIP);
	glVertex3f(0.04f, 0.083f, 0.0f);
	glVertex3f(0.04f, 0.05f, 0.0f);
	glVertex3f(0.025f, 0.05f, 0.0f);
	glEnd();

	glBegin(GL_LINES);
	glVertex3f(-0.015f, -0.2f, 0.0f);
	glVertex3f(-0.005f, -0.2f, 0.0f);
	glEnd();
}

void drawAshokChakra(float centerX, float centerY) {
	float radius = 0.2f;
	int numberOfSpokes = 24;
	float degree;

	// Draw the circle
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(1.0f, 1.0f, 1.0f, hk_gbChakraScale); // Setting color to white with transparency 
	glVertex3f(centerX, centerY, 0.0f);
	for (degree = 0.0f; degree <= 360.0f; degree++)
	{
		glVertex3f(centerX + radius * cos(degree * PI / 180), centerY + radius * sin(degree * PI / 180), 0.0f);
	} glEnd();

	glLineWidth(4.0f);
	glBegin(GL_LINE_LOOP);
	glColor4f(0.0f, 0.0f, 1.0f, hk_gbChakraScale); // Blue color
	for (float degree = 0.0f; degree < 360.0f; degree++) {
		glVertex3f(centerX + radius * cos(degree * PI / 180),
			centerY + radius * sin(degree * PI / 180),
			0.0f);
	}
	glEnd();

	// Draw the spokes
	radius = 0.18f;
	glColor4f(0.0f, 0.0f, 1.0f, hk_gbChakraScale); // blue color for spokes
	glLineWidth(3.0f);
	glBegin(GL_LINES);
	for (int i = 0; i < numberOfSpokes; i++) {
		float angle = i * (360.0f / numberOfSpokes) * PI / 180.0f;
		float x1 = centerX;
		float y1 = centerY;
		float x2 = centerX + radius * cos(angle);
		float y2 = centerY + radius * sin(angle);

		glVertex3f(x1, y1, 0.0f); // Center point
		glVertex3f(x2, y2, 0.0f); // Outer point on the circle
	}
	glEnd();
}


int getSize(int index, int arrayOfSizes[])
{
	int sum = 0;
	for (int i = 0; i <= index; i++) {
		sum += arrayOfSizes[i];
	}
	return sum;
}

void createLetter(int i, float transparency)
{
	Color3f getColor(char);

	glBegin(GL_QUADS);
	Color3f firstColor = getColor(hk_bharat.quads[i].color[0]);
	float r1 = (1.0f - transparency) * 1.0f + transparency * firstColor.r;
	float g1 = (1.0f - transparency) * 1.0f + transparency * firstColor.g;
	float b1 = (1.0f - transparency) * 1.0f + transparency * firstColor.b;
	glColor3f(r1, g1, b1);
	glVertex3f(hk_bharat.quads[i].p0[0], hk_bharat.quads[i].p0[1], 0.0f);
	glVertex3f(hk_bharat.quads[i].p1[0], hk_bharat.quads[i].p1[1], 0.0f);
	Color3f secondColor = getColor(hk_bharat.quads[i].color[1]);
	float r2 = (1.0f - transparency) * 1.0f + transparency * secondColor.r;
	float g2= (1.0f - transparency) * 1.0f + transparency * secondColor.g;
	float b2 = (1.0f - transparency) * 1.0f + transparency * secondColor.b;
	glColor3f(r2, g2, b2);
	glVertex3f(hk_bharat.quads[i].p2[0], hk_bharat.quads[i].p2[1], 0.0f);
	glVertex3f(hk_bharat.quads[i].p3[0], hk_bharat.quads[i].p3[1], 0.0f);
	glEnd();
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

void drawJet(char color) 
{
	void drawCircleCommon(float, float, float);

	Color3f applyColor = getColor(color);

	//starting from head
	//glLineWidth(2);
	glBegin(GL_LINES);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.7f, 0.0f, 0.0f);
	glVertex3f(0.59f, 0.0f, 0.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.6f, 0.0f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.45f, 0.05f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.45f, -0.05f, 0.0f);
	glEnd();
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.45f, -0.05f, 0.0f);
	glVertex3f(0.45f, 0.05f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.3f, 0.05f, 0.0f);
	glVertex3f(0.3f, -0.05f, 0.0f);
	glEnd();
	glBegin(GL_POLYGON);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.2f, -0.1f, 0.0f);
	glVertex3f(0.3f, -0.05f, 0.0f);
	glVertex3f(0.3f, 0.05f, 0.0f);
	glVertex3f(0.2f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.1f, 0.1f, 0.0f);
	glVertex3f(0.1f, -0.1f, 0.0f);
	glEnd();
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.1f, 0.1f, 0.0f);
	glVertex3f(0.2f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.1f, 0.2f, 0.0f);
	glVertex3f(0.05f, 0.2f, 0.0f);
	glEnd();
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.1f, -0.1f, 0.0f);
	glVertex3f(0.2f, -0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.1f, -0.2f, 0.0f);
	glVertex3f(0.05f, -0.2f, 0.0f);
	glEnd();

	//middlepart
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(0.1f, -0.1f, 0.0f);
	glVertex3f(0.1f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.35f, 0.1f, 0.0f);
	glVertex3f(-0.35f, -0.1f, 0.0f);

	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.35f, 0.1f, 0.0f);
	glVertex3f(0.0f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.3f, 0.5f, 0.0f);
	glVertex3f(-0.45f, 0.5f, 0.0f);

	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.35f, -0.1f, 0.0f);
	glVertex3f(0.0f, -0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.3f, -0.5f, 0.0f);
	glVertex3f(-0.45f, -0.5f, 0.0f);
	glEnd();

	glBegin(GL_LINES);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.2f, 0.49f, 0.0f);
	glVertex3f(-0.3f, 0.49f, 0.0f);

	glVertex3f(-0.2f, -0.49f, 0.0f);
	glVertex3f(-0.3f, -0.49f, 0.0f);
	glEnd();

	//flags
	for (int i = 0; i < 3; i++) {
		glColor3f(hk_tiranga[i][0], hk_tiranga[i][1], hk_tiranga[i][2]);
		drawCircleCommon(-0.33f, 0.4f, 0.05f - (0.012f * i));
	}

	for (int i = 0; i < 3; i++) {
		glColor3f(hk_tiranga[i][0], hk_tiranga[i][1], hk_tiranga[i][2]);
		drawCircleCommon(-0.33f, -0.4f, 0.05f - (0.012f * i));
	}

	//tail
	glBegin(GL_POLYGON);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.35f, -0.1f, 0.0f);
	glVertex3f(-0.35f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.45f, 0.1f, 0.0f);
	glVertex3f(-0.6f, 0.075f, 0.0f);
	glVertex3f(-0.6f, -0.075f, 0.0f);
	glVertex3f(-0.45f, -0.1f, 0.0f);
	glEnd();
	glBegin(GL_POLYGON);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.65f, 0.1f, 0.0f);
	glVertex3f(-0.6f, 0.075f, 0.0f);
	glVertex3f(-0.45f, 0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.58f, 0.3f, 0.0f);
	glVertex3f(-0.65f, 0.25f, 0.0f);
	glEnd();
	glBegin(GL_POLYGON);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.65f, -0.1f, 0.0f);
	glVertex3f(-0.6f, -0.075f, 0.0f);
	glVertex3f(-0.45f, -0.1f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.58f, -0.3f, 0.0f);
	glVertex3f(-0.65f, -0.25f, 0.0f);
	glEnd();

	//flames
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.6f, 0.0f, 0.0f);
	glVertex3f(-0.6f, 0.075f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.65f, 0.07f, 0.0f);
	glVertex3f(-0.65f, 0.005f, 0.0f);
	glEnd();
	glBegin(GL_QUADS);
	glColor3f(0.5f, 0.5f, 0.5f);
	glVertex3f(-0.6f, 0.0f, 0.0f);
	glVertex3f(-0.6f, -0.075f, 0.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.65f, -0.07f, 0.0f);
	glVertex3f(-0.65f, -0.005f, 0.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glColor4f(applyColor.r, applyColor.g, applyColor.b, 1.0f);
	glVertex3f(-0.65f, 0.07f, 0.0f);
	glVertex3f(-0.65f, 0.005f, 0.0f);
	glColor4f(applyColor.r, applyColor.g, applyColor.b, 0.0f);
	glVertex3f(-0.8f, 0.0425f, 0.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glColor4f(applyColor.r, applyColor.g, applyColor.b, 1.0f);
	glVertex3f(-0.65f, -0.07f, 0.0f);
	glVertex3f(-0.65f, -0.005f, 0.0f);
	glColor4f(applyColor.r, applyColor.g, applyColor.b, 0.0f);
	glVertex3f(-0.8f, -0.0425f, 0.0f);
	glEnd();
}

void drawCircleCommon(float xVertex, float yVertex, float radius)
{
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(xVertex, yVertex);

	for (float angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
		float x = xVertex + radius * cos(angle * PI / 180);
		float y = yVertex + radius * sin(angle * PI / 180);
		glVertex2f(x, y);
	}

	glEnd();
}

TranslateCoord bieziersCurveCoord(BiezierPoints curve, float t)
{

	float oneMinusT = 1.0f - t;

	float x = oneMinusT * oneMinusT * curve.p0[0] +
		2 * oneMinusT * t * curve.p1[0] +
		t * t * curve.p2[0];

	float y = oneMinusT * oneMinusT * curve.p0[1] +
		2 * oneMinusT * t * curve.p1[1] +
		t * t * curve.p2[1];

	TranslateCoord result = { x, y };
	return result;
}

float gbT = 0.0f;

void update(void)
{
	TranslateCoord bieziersCurveCoord(BiezierPoints, float);
	float speed = 0.005f;
	static int started = 0;
	static clock_t startTime;

	if (hk_gbBCoord.xCoord < 0.0f) hk_gbBCoord.xCoord += speed;
	
	if (hk_gbBCoord.xCoord >= 0.0f)
	{
		if (hk_gbHCoord.xCoord < 0.0f) hk_gbHCoord.xCoord += speed;
		if (hk_gbHCoord.yCoord > 0.0f) hk_gbHCoord.yCoord -= speed;
	}

	if (hk_gbHCoord.xCoord >= 0.0f && hk_gbHCoord.yCoord <= 0.0f)
	{
		if (hk_gbA1Coord.xCoord < 0.0f) hk_gbA1Coord.xCoord += speed;
		if (hk_gbA1Coord.yCoord < 0.0f) hk_gbA1Coord.yCoord += speed;
	}

	if (hk_gbA1Coord.xCoord >= 0.0f && hk_gbA1Coord.yCoord >= 0.0f)
	{
		if (hk_gbRCoord.xCoord > 0.0f) hk_gbRCoord.xCoord -= speed;
		if (hk_gbRCoord.yCoord > 0.0f) hk_gbRCoord.yCoord -= speed;
	}

	if (hk_gbRCoord.xCoord <= 0.0f && hk_gbRCoord.yCoord <= 0.0f)
	{
		if (hk_gbA2Coord.xCoord > 0.0f) hk_gbA2Coord.xCoord -= speed;
		if (hk_gbA2Coord.yCoord < 0.0f) hk_gbA2Coord.yCoord += speed;
	}

	if (hk_gbA2Coord.xCoord <= 0.0f && hk_gbA2Coord.yCoord >= 0.0f)
	{
		if (hk_gbTCoord.xCoord > 0.0f) hk_gbTCoord.xCoord -= speed;
	}

	if (hk_gbTCoord.xCoord <= 0.0f) 
	{
			BiezierPoints curveO = { {-2.0f, 1.0f}, {0.0f, -0.7f}, {1.7f, 1.0f} };
			TranslateCoord updatedPosO = bieziersCurveCoord(curveO, gbT);
			hk_gbOJetCoord = updatedPosO;
			hk_gbWJetCoord.xCoord = (-1.6f + gbT*3.5f);
			BiezierPoints curveG = { {-2.0f, -1.0f}, {0.0f, 0.7f}, {1.7f, -1.0f} };
			TranslateCoord updatedPosG = bieziersCurveCoord(curveG, gbT);
			hk_gbGJetCoord = updatedPosG;
			gbT += 0.001;

			//change letter transparency
			if (hk_gbWJetCoord.xCoord >= -0.85 && hk_gbBTransparency <= 1.0f)
			{
				hk_gbBTransparency += 0.01;
			}
			if (hk_gbWJetCoord.xCoord >= -0.55 && hk_gbHTransparency <= 1.0f)
			{
				hk_gbHTransparency += 0.01;
			}
			if (hk_gbWJetCoord.xCoord >= -0.25 && hk_gbA1Transparency <= 1.0f)
			{
				hk_gbA1Transparency += 0.01;
			}
			if (hk_gbWJetCoord.xCoord >= 0.05 && hk_gbRTransparency <= 1.0f)
			{
				hk_gbRTransparency += 0.01;
			}
			if (hk_gbWJetCoord.xCoord >= 0.35 && hk_gbA2Transparency <= 1.0f)
			{
				hk_gbA2Transparency += 0.01;
			}
			if (hk_gbWJetCoord.xCoord >= 0.65 && hk_gbTTransparency <= 1.0f)
			{
				hk_gbTTransparency += 0.01;
			}
	}

	if (hk_gbWJetCoord.xCoord >= 1.0f)
	{
		if (!started) {
			startTime = clock();
			started = 1;
			return;
		}

		double elapsedSeconds = (double)(clock() - startTime) / CLOCKS_PER_SEC;
		if (elapsedSeconds < 0.8) {
			return;
		}

		if (hk_gbSceneOneScale < 1.0f) hk_gbSceneOneScale += speed;

		if (hk_gbSceneOneScale > 1.0f) hk_gbSceneOneScale = 1.0f;

		if (hk_gbSceneOneScale >= 1.0f && hk_gbSceneTwoScale > 0.0f)
		{
			hk_gbSceneTwoScale -= speed;
		}

		if (hk_gbSceneTwoScale < 0.0f) hk_gbSceneTwoScale = 0.0f;

		if (hk_gbSceneTwoScale <= 0.5f)
		{
			hk_gbAngleChakra += 1.0f;

			if (hk_gbAngleChakra >= 360.0f) hk_gbAngleChakra -= 360.0f;

			double chakraElapsedSeconds = (double)(clock() - startTime) / CLOCKS_PER_SEC;
			if (chakraElapsedSeconds > 1.5) 
			{
				// Now do the updates
				if (hk_gbChakraScale > 0.0f) hk_gbChakraScale -= speed;
				if (hk_gbJyotScale < 0.8f) hk_gbJyotScale += speed;
			}
		}
	}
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