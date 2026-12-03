//standard headers
#include<stdio.h>
#include<stdlib.h> //for exit
#include<memory.h> //for memset

//xlib headers
#include<X11/Xlib.h> //for all xlib APIs
#include<X11/Xutil.h> 

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

//Global variables
Display *hk_gpDisplay = NULL;
XVisualInfo hk_visualInfo;
Window hk_window;
Colormap hk_colormap;

int main(void) {
    //function declarations
    void uninitialize(void);

    //variable declarations
    int defaultScreen;
    int defaultDepth;
    Status status;
    XSetWindowAttributes windowAttributes;
    Atom windowManagerDeleteAtom;
    XEvent event;
    Screen *screen = NULL;
    int screenWidth, screenHeight;

    //code
    //xclient connects with xserver
    hk_gpDisplay = XOpenDisplay(NULL);
    if(hk_gpDisplay == NULL) {
        printf("Connection to xServer failed!");
        uninitialize();
        exit(EXIT_FAILURE);
    }

    //create the default screen object
    defaultScreen = XDefaultScreen(hk_gpDisplay);

    //get default depth
    defaultDepth = XDefaultDepth(hk_gpDisplay, defaultScreen);

    //get visual info
    memset((void*)&hk_visualInfo, 0, sizeof(XVisualInfo));
    status = XMatchVisualInfo(hk_gpDisplay, defaultScreen, defaultDepth, TrueColor, &hk_visualInfo);
    if(status == 0) {
        printf("XMatchVisualInfo failed!");
        uninitialize();
        exit(EXIT_FAILURE);
    }

    //set hk_window attributes
    memset((void*)&windowAttributes, 0, sizeof(XSetWindowAttributes));
    windowAttributes.border_pixel = 0;
    windowAttributes.background_pixmap = 0;
    windowAttributes.background_pixel = XBlackPixel(hk_gpDisplay, hk_visualInfo.screen);
    windowAttributes.hk_colormap = XCreateColormap(
                                    hk_gpDisplay, 
                                    XRootWindow(hk_gpDisplay, hk_visualInfo.screen),
                                    hk_visualInfo.visual,
                                    AllocNone);
    windowAttributes.event_mask = KeyPressMask | ButtonPressMask | FocusChangeMask | StructureNotifyMask | ExposureMask;
    hk_colormap = windowAttributes.hk_colormap;

    //create the hk_window
    hk_window = XCreateWindow(
        hk_gpDisplay,
        XRootWindow(hk_gpDisplay, hk_visualInfo.screen),
        0,
        0,
        WIN_WIDTH,
        WIN_HEIGHT,
        0,
        hk_visualInfo.depth,
        InputOutput,
        hk_visualInfo.visual,
        CWBorderPixel | CWBackPixel | CWEventMask | CWColormap,
        &windowAttributes
    );
    if(!hk_window) {
        printf("Failed to create hk_window!");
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
    screen = XScreenOfDisplay(hk_gpDisplay, hk_visualInfo.screen);
    screenWidth = XWidthOfScreen(screen);
    screenHeight = XHeightOfScreen(screen);
    XMoveWindow(hk_gpDisplay, hk_window, screenWidth/2-WIN_WIDTH/2, screenHeight/2-WIN_HEIGHT/2);

    //message loop
    while(1) {
        XNextEvent(hk_gpDisplay, &event);

        switch(event.type) {
            case MapNotify: 
                printf("MapNotify event recieved!\n");
                break;
            case FocusIn:
                printf("Windows got focus!\n");
                break;
            case FocusOut:
                printf("Windows lost focus!\n");
                break;
            case ConfigureNotify:
                printf("Windows is resized!\n");
                break;
            case KeyPress: 
                printf("Key is pressed!\n");
                break;
            case ButtonPress:
                switch(event.xbutton.button) {
                    case 1: 
                    printf("Left button is clicked!\n");
                    break;
                    case 2: 
                    printf("Middle button is clicked!\n");
                    break;
                    case 3: 
                    printf("Right button is clicked!\n");
                    break;
                    default:
                    break;
                }
                break;
            case Expose:
                break;
            case 33: 
                uninitialize();
                exit(EXIT_SUCCESS);
                break;
            default: break;
        }
    }

    uninitialize();

    return 0;
}

void uninitialize(void) {
    //code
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
}