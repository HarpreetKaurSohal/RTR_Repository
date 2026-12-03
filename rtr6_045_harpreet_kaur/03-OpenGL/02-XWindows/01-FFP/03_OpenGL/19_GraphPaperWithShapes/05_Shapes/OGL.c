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
#include<GL/glx.h> //for bridging api 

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
    //code
    hk_glxContext = glXCreateContext(hk_gpDisplay, hk_visualInfo, NULL, True);
    if(hk_glxContext == NULL)
    {
        fprintf(hk_gpFile, "glxCreateContext failed to create glx context.\n");
        return -1;
    }

    glXMakeCurrent(hk_gpDisplay, hk_window, hk_glxContext);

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
}

void display(void)
{
    //function declaration
	void drawGraph(void);
	void circleFunction(void);

    //code
    //clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT);

    //graph
	if (hk_toggleSwitch.graph)
	{
		drawGraph();
	}

	//circle
	glLineWidth(1.5);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glColor3f(1.0f, 1.0f, 0.0f);

	if (hk_toggleSwitch.circle)
	{
		circleFunction();
	}

	//triangle
	if (hk_toggleSwitch.triangle)
	{
		glBegin(GL_TRIANGLES);
		glVertex3f(-0.3f, 0.0f, 0.0f);
		glVertex3f(0.0f, 0.3f, 0.0f);
		glVertex3f(0.3f, 0.0f, 0.0f);
		glEnd();
	}

	//square
	if (hk_toggleSwitch.square)
	{
		glBegin(GL_QUADS);
		glVertex3f(-0.15f, -0.15f, 0.0f);
		glVertex3f(-0.15f, 0.15f, 0.0f);
		glVertex3f(0.15f, 0.15f, 0.0f);
		glVertex3f(0.15f, -0.15f, 0.0f);
		glEnd();
	}
    
	//swap the buffers
	glXSwapBuffers(hk_gpDisplay, hk_window);
}

void drawGraph(void)
{
	//function declaration 
	void drawVerticalLines(char dir[]);
	void drawHorizontalLines(char dir[]);
	void drawLine(float, float, float, char);

	//code
	//draw graph lines
	glColor3f(0.0f, 0.0f, 1.0f);
	drawVerticalLines("pos");
	drawHorizontalLines("pos");

	//draw graph lines
	glColor3f(0.0f, 0.0f, 1.0f);
	drawVerticalLines("neg");
	drawHorizontalLines("neg");

	//center line
	glLineWidth(2);
	//vertical
	glColor3f(0.0f, 1.0f, 0.0f);
	drawLine(0.0f, -1.0f, 2.0f, 'v');
	//horizontal
	glColor3f(1.0f, 0.0f, 0.0f);
	drawLine(-1.0f, 0.0f, 2.0f, 'h');
}

void circleFunction(void)
{
	glBegin(GL_LINE_LOOP);
	for (float angle = 0.0f; angle < 360.0f; angle += 1.0f) {
		float x = 0.0f + 0.15f * cos(angle * PI / 180);
		float y = 0.0f + 0.15f * sin(angle * PI / 180);
		glVertex3f(x, y, 0.0f);
	}
	glEnd();
}

void drawVerticalLines(char dir[])
{
	//function declaration
	void drawLine(float, float, float, char);

	//variable declaration
	int hk_i;
	float xCoord;
	float lineSpacing = 2.0f / 40;
	float updatedStart = strcmp(dir, "pos") ? lineSpacing : -lineSpacing;

	//code
	//20 lines at a time
	for (hk_i = 0; hk_i < 20; hk_i++)
	{
		if (strcmp(dir, "pos"))
		{
			xCoord = updatedStart + (hk_i * lineSpacing);
		}
		else
		{
			xCoord = updatedStart - (hk_i * lineSpacing);
		}

		if ((hk_i + 1) % 5 == 0)
		{
			glLineWidth(1.5f);
		}
		else
		{
			glLineWidth(1);
		}
		drawLine(xCoord, -1.0f, 2.0f, 'v');
	}
}

void drawHorizontalLines(char dir[])
{
	//function declaration
	void drawLine(float, float, float, char);

	//variable declaration
	int hk_i;
	float yCoord;
	float lineSpacing = 2.0f / 40;
	float updatedStart = strcmp(dir,"pos") ? lineSpacing : -lineSpacing;

	//code
	//20 lines at a time
	for (hk_i = 0; hk_i < 20; hk_i++)
	{
		if (strcmp(dir, "pos"))
		{
			yCoord = updatedStart + (hk_i * lineSpacing);
		}
		else
		{
			yCoord = updatedStart - (hk_i * lineSpacing);
		}

		if ((hk_i + 1) % 5 == 0)
		{
			glLineWidth(1.5f);
		}
		else
		{
			glLineWidth(1);
		}
		drawLine(-1.0f, yCoord, 2.0f, 'h');
	}
}

void drawLine(float xCoord, float yCoord, float length, char ch)
{
	float coords[5];
	
	if (ch == 'h') {
		coords[0] = (xCoord + length);
		coords[1] = yCoord;
	}
	else
	{
		coords[0] = xCoord;
		coords[1] = (yCoord + length);
	}
	glBegin(GL_LINES);
	glVertex3f(xCoord, yCoord, 0.0f);
	glVertex3f(coords[0], coords[1], 0.0f);
	glEnd();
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