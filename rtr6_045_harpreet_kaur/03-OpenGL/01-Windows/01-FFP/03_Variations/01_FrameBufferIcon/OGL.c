 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//opengl related headers
#include<gl/GL.h>
//icon header
#include "OGL.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

//opengl realted libraries
#pragma comment(lib,"opengl32.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define PI 3.14

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations
//variables for fullscreen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
//variables for File I/O
char gszLogFileName[] = "Log.txt";
FILE* gpFile = NULL;
//active window related variable
BOOL gbActiveWindow = FALSE;
//exit keypress related
BOOL gbEscapeKeyIsPressed = FALSE;
//opengl related variables
HDC ghdc = NULL;
HGLRC ghrc = NULL;


// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//local function declaration
	int initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	//variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045");
	BOOL bDone = FALSE;
	//centering of window
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	//create File and check if created
	gpFile = fopen(gszLogFileName, "w");
	if (gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file creation failed!"), TEXT("File I/O Error"), MB_OK);
		exit(0); 
	}
	else
	{
		fprintf(gpFile, "Program started successfully!\n");
	}

	//code
	//window class initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc; //function pointer
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH); //return value typecasted to hbrush type
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

	//registration of window class, same as glutInit()
	RegisterClassEx(&wndclass);

	//create window
	hwnd = CreateWindowEx(WS_EX_APPWINDOW, //Window style extended application window above taskbar
		szAppName, //window class name
		TEXT("Harpreet Kaur"), //glutCreateWindow window name parameter
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE, //type DWORD double word, 
		(screenWidth - WIN_WIDTH) / 2, //glutInitWindowPosition() parameter
		(screenHeight - WIN_HEIGHT) / 2, //glutInitWindowPosition() parameter
		WIN_WIDTH, //width of window, glutInitWindowSize()
		WIN_HEIGHT, //height of window
		NULL,
		NULL,
		hInstance,
		NULL);
	if (hwnd == NULL)
	{
		printf("Create window failed! Exiting");
		exit(0);
	}

	ghwnd = hwnd;

	//show window
	ShowWindow(hwnd, iCmdShow);

	//paint the background of the window
	UpdateWindow(hwnd);

	//initialize
	int result = initialize();
	if (result != 0)
	{
		fprintf(gpFile, "Initialize function failed!\n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
		fprintf(gpFile, "Initialize function successfull!\n");
	}

	//set this window as foreground and active window
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	//Game loop
	while (bDone == FALSE)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				bDone = TRUE;
			}
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else
		{
			if (gbActiveWindow == TRUE)
			{
				if (gbEscapeKeyIsPressed == TRUE)
				{
					bDone = TRUE;
				}

				//render
				display();
				//update
				update();
			}
		}
	}

	//uninitialize
	uninitialize();
	

	return ((int)msg.wParam);
}

//callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	//function declaration
	void toggleFullScreen(void);
	void resize(int, int);
	void uninitialize(void);

	//code
	switch (iMsg)
	{
	//mesagehandler, messagelistener, eventlistener
	case WM_CREATE:
		ZeroMemory((void*)&wpPrev, sizeof(WINDOWPLACEMENT));
		wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		gbActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		gbActiveWindow = FALSE;
		break;
	case WM_ERASEBKGND:
		return(0);
	case WM_SIZE:
		resize(LOWORD(lParam), HIWORD(lParam));
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			gbEscapeKeyIsPressed = TRUE;
			break;
		default:
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'F':
		case 'f':
			if (gbFullScreen == FALSE)
			{
				toggleFullScreen();
				gbFullScreen = TRUE;
			}
			else
			{
				toggleFullScreen();
				gbFullScreen = FALSE;
			}
			break;
		default:
			break;
		}
		break;
	case WM_CLOSE:
		uninitialize();
		break;
	case WM_DESTROY: //glutLeaveMainLoop()
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullScreen(void) 
{
	//variable declaration 
	MONITORINFO mi;

	if (gbFullScreen == FALSE)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			//initialize structure
			ZeroMemory((void*)&mi, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW); //remove ws_overlappedwindow
				SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
				ShowCursor(FALSE);
			}
		}
	}
	else
	{
		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
	}	
}

//stub functions
int initialize(void)
{
	//function declaration
	void printGLInfo(void);

	//variable declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex = 0;

	// code
	//pixel format descriptor initialization
	ZeroMemory((void*)&pfd, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cRedBits = 8;
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;

	//getDC
	ghdc = GetDC(ghwnd);
	if (ghdc == NULL)
	{
		fprintf(gpFile, "get DC Failed!\n");
		return -1;
	}

	//get matching pixel format index using hdc and pfd
	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(gpFile, "choosepixelformat Failed!\n");
		return -2;
	}

	//select the pixel format of found index
	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(gpFile, "setpixelformat Failed!\n");
		return -3;
	}

	//create rendering context using hdc, pfd, pixel format index and chosen pixel format index
	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		fprintf(gpFile, "wglCreateContext Failed!\n");
		return -4 ;
	}

	//make this rendering context as current context
	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		fprintf(gpFile, "wglmakecurrent Failed!\n");
		return -5;
	}

	//print opengl info
	printGLInfo();

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return 0;
}

void printGLInfo(void)
{
	//code
	//print opengl information
	fprintf(gpFile, "OPENGL INFORMATION\n");
	fprintf(gpFile, "*******************\n");
	fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(gpFile, "*******************\n");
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
	void drawCircleCommon(float, float, float);
	void addText(void);
	void addMarks(void);

	//code
	//clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT);

	//background
	glColor3f(0.004f, 0.196f, 0.125f);
	glBegin(GL_QUADS);
	glVertex3f(-0.7f, 0.5f, 0.0f);
	glVertex3f(0.7f, 0.5f, 0.0f);
	glVertex3f(0.7f, -0.5f, 0.0f);
	glVertex3f(-0.7f, -0.5f, 0.0f);
	glEnd();

	//swapbuffers
	glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
	glBegin(GL_QUADS);
	glVertex3f(-0.15f, 0.15f, 0.0f);
	glVertex3f(-0.02f, 0.15f, 0.0f);
	glVertex3f(-0.02f, -0.15f, 0.0f);
	glVertex3f(-0.15f, -0.15f, 0.0f);
	glEnd();
	glBegin(GL_QUADS);
	glVertex3f(0.15f, 0.15f, 0.0f);
	glVertex3f(0.02f, 0.15f, 0.0f);
	glVertex3f(0.02f, -0.15f, 0.0f);
	glVertex3f(0.15f, -0.15f, 0.0f);
	glEnd();

	//arrows
	glColor4f(0.196f, 0.804f, 0.196f, 0.5f);
	glBegin(GL_QUADS);
	glVertex3f(-0.04f, 0.17f, 0.0f);
	glVertex3f(0.0f, 0.17f, 0.0f);
	glVertex3f(0.0f, 0.13f, 0.0f);
	glVertex3f(-0.04f, 0.13f, 0.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f, 0.19f, 0.0f);
	glVertex3f(0.04f, 0.15f, 0.0f);
	glVertex3f(0.0f, 0.11f, 0.0f);
	glEnd();

	glBegin(GL_QUADS);
	glVertex3f(0.04f, -0.17f, 0.0f);
	glVertex3f(0.0f, -0.17f, 0.0f);
	glVertex3f(0.0f, -0.13f, 0.0f);
	glVertex3f(0.04f, -0.13f, 0.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f, -0.19f, 0.0f);
	glVertex3f(-0.04f, -0.15f, 0.0f);
	glVertex3f(0.0f, -0.11f, 0.0f);
	glEnd();

	//buffers
	glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
	drawCircleCommon(-0.3f, -0.25f, 0.1f);
	drawCircleCommon(-0.11f, -0.35f, 0.1f);
	drawCircleCommon(0.11f, -0.35f, 0.1f);
	drawCircleCommon(0.3f, -0.25f, 0.1f);

	drawCircleCommon(-0.3f, 0.25f, 0.1f);
	drawCircleCommon(0.0f, 0.35f, 0.1f);
	drawCircleCommon(0.3f, 0.25f, 0.1f);

	//text
	addText();

	//add marks
	addMarks();


	//swap the buffers
	SwapBuffers(ghdc);
}

void addMarks(void)
{
	//function declaration
	void drawCircleCommon(float, float, float);

	//code
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glLineWidth(2.0f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.6f, 0.5f, 0.0f);
	glVertex3f(-0.61f, 0.45f, 0.0f);
	glVertex3f(-0.55f, 0.38f, 0.0f);
	glVertex3f(-0.55f, 0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.55f, 0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.5f, 0.5f, 0.0f);
	glVertex3f(-0.5f, 0.45f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.5f, 0.45f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.3f, 0.5f, 0.0f);
	glVertex3f(-0.3f, 0.47f, 0.0f);
	glVertex3f(-0.28f, 0.45f, 0.0f);
	glVertex3f(-0.28f, 0.4f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.28f, 0.4f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.15f, 0.5f, 0.0f);
	glVertex3f(0.15f, 0.45f, 0.0f);
	glVertex3f(0.12f, 0.38f, 0.0f);
	glVertex3f(0.12f, 0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.12f, 0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.35f, 0.5f, 0.0f);
	glVertex3f(0.35f, 0.47f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.35f, 0.47f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.45f, 0.5f, 0.0f);
	glVertex3f(0.45f, 0.45f, 0.0f);
	glVertex3f(0.4f, 0.38f, 0.0f);
	glVertex3f(0.41f, 0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.41f, 0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.55f, 0.5f, 0.0f);
	glVertex3f(0.55f, 0.45f, 0.0f);
	glVertex3f(0.6f, 0.4f, 0.0f);
	glVertex3f(0.58f, 0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.58f, 0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.7f, 0.45f, 0.0f);
	glVertex3f(0.61f, 0.45f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.61f, 0.45f, 0.007f);
	
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.65f, -0.5f, 0.0f);
	glVertex3f(-0.65f, -0.45f, 0.0f);
	glVertex3f(-0.58f, -0.4f, 0.0f);
	glVertex3f(-0.58f, -0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.58f, -0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.61f, -0.5f, 0.0f);
	glVertex3f(-0.61f, -0.45f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.61f, -0.45f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.4f, -0.5f, 0.0f);
	glVertex3f(-0.38f, -0.47f, 0.0f);
	glVertex3f(-0.42f, -0.45f, 0.0f);
	glVertex3f(-0.42f, -0.4f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.42f, -0.4f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.22f, -0.5f, 0.0f);
	glVertex3f(-0.22f, -0.43f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(-0.22f, -0.43f, 0.007f);

	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.35f, -0.5f, 0.0f);
	glVertex3f(0.35f, -0.45f, 0.0f);
	glVertex3f(0.43f, -0.45f, 0.0f);
	glVertex3f(0.43f, -0.4f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.43f, -0.4f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.52f, -0.5f, 0.0f);
	glVertex3f(0.52f, -0.42f, 0.0f);
	glVertex3f(0.5f, -0.4f, 0.0f);
	glVertex3f(0.5f, -0.35f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.5f, -0.35f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.6f, -0.5f, 0.0f);
	glVertex3f(0.6f, -0.47f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.6f, -0.47f, 0.007f);
	glColor4f(0.196f, 0.804f, 0.196f, 0.3f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.65f, -0.5f, 0.0f);
	glVertex3f(0.65f, -0.43f, 0.0f);
	glEnd();
	glColor3f(0.0f, 1.0f, 0.0f);
	drawCircleCommon(0.65f, -0.43f, 0.007f);
}

void addText(void)
{
	//f
	glColor3f(1.0f, 1.0f, 1.0f);
	glLineWidth(3.0f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.6f, -0.13f, 0.0f);
	glVertex3f(-0.6f, 0.13f, 0.0f);
	glVertex3f(-0.5f, 0.13f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(-0.5f, 0.03f, 0.0f);
	glVertex3f(-0.6f, 0.03f, 0.0f);
	glEnd();

	//r
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.48f, -0.12f, 0.0f);
	glVertex3f(-0.48f, 0.1f, 0.0f);
	glVertex3f(-0.4f, 0.1f, 0.0f);
	glVertex3f(-0.4f, 0.0f, 0.0f);
	glVertex3f(-0.48f, 0.0f, 0.0f);
	glVertex3f(-0.4f, -0.12f, 0.0f);
	glEnd();

	//a
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.38f, -0.08f, 0.0f);
	glVertex3f(-0.35f, 0.08f, 0.0f);
	glVertex3f(-0.3f, -0.075f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(-0.37f, -0.02f, 0.0f);
	glVertex3f(-0.32f, -0.02f, 0.0f);
	glEnd();

	//m
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.275f, -0.07f, 0.0f);
	glVertex3f(-0.275f, 0.055f, 0.0f);
	glVertex3f(-0.23f, 0.0f, 0.0f);
	glVertex3f(-0.18f, 0.055f, 0.0f);
	glVertex3f(-0.18f, -0.07f, 0.0f);
	glEnd();

	//e
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.075f, -0.05f, 0.0f);
	glVertex3f(-0.15f, -0.05f, 0.0f);
	glVertex3f(-0.15f, 0.05f, 0.0f);
	glVertex3f(-0.075f, 0.05f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(-0.15f, 0.0f, 0.0f);
	glVertex3f(-0.075f, 0.0f, 0.0f);
	glEnd();

	//b
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.05f, -0.05f, 0.0f);
	glVertex3f(-0.05f, 0.05f, 0.0f);
	glVertex3f(0.05f, 0.05f, 0.0f);
	glVertex3f(0.05f, 0.0f, 0.0f);
	glVertex3f(-0.05f, 0.0f, 0.0f);
	glEnd();
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.05f, 0.0f, 0.0f);
	glVertex3f(0.05f, -0.05f, 0.0f);
	glVertex3f(-0.05f, -0.05f, 0.0f);
	glEnd();

	//u
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.08f, 0.05f, 0.0f);
	glVertex3f(0.08f, -0.05f, 0.0f);
	glVertex3f(0.15f, -0.05f, 0.0f);
	glVertex3f(0.15f, 0.05f, 0.0f);
	glEnd();

	//f
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.18f, -0.065f, 0.0f);
	glVertex3f(0.18f, 0.065f, 0.0f);
	glVertex3f(0.25f, 0.065f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(0.25f, 0.0f, 0.0f);
	glVertex3f(0.18f, 0.0f, 0.0f);
	glEnd();

	//f
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.28f, -0.08f, 0.0f);
	glVertex3f(0.28f, 0.08f, 0.0f);
	glVertex3f(0.35f, 0.08f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(0.35f, 0.0f, 0.0f);
	glVertex3f(0.28f, 0.0f, 0.0f);
	glEnd();

	//e
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.45f, -0.1f, 0.0f);
	glVertex3f(0.38f, -0.1f, 0.0f);
	glVertex3f(0.38f, 0.1f, 0.0f);
	glVertex3f(0.45f, 0.1f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(0.45f, 0.0f, 0.0f);
	glVertex3f(0.38f, 0.0f, 0.0f);
	glEnd();

	//r
	glBegin(GL_LINE_STRIP);
	glVertex3f(0.5f, -0.12f, 0.0f);
	glVertex3f(0.5f, 0.12f, 0.0f);
	glVertex3f(0.6f, 0.12f, 0.0f);
	glVertex3f(0.6f, 0.0f, 0.0f);
	glVertex3f(0.5f, 0.0f, 0.0f);
	glVertex3f(0.6f, -0.13f, 0.0f);
	glEnd();
}

void drawCircleCommon(float xVertex, float yVertex, float radius)
{
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(xVertex, yVertex, 0.0f);

	for (float angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
		float x = xVertex + radius * cos(angle * PI / 180);
		float y = yVertex + radius * sin(angle * PI / 180);
		glVertex3f(x, y, 0.0f);
	}

	glEnd();
}

void update(void)
{
	//code
}

void uninitialize(void)
{
	//function declaration
	void toggleFullScreen(void);

	// code
	// if fullscreen restore to normal before exiting
	if (gbFullScreen == TRUE)
	{
		toggleFullScreen();
		gbFullScreen = FALSE;
	}

	// make hdc as current context by releasing rendering context as current context
	if (wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}
	//delete the rendering context
	if (ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}
	//release the dc
	if (ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}
	//destroy window
	if (ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}
	//close the file
	if (gpFile)
	{
		fprintf(gpFile, "Program terminated successfully!");
		fclose(gpFile);
		gpFile = NULL;
	}
}

