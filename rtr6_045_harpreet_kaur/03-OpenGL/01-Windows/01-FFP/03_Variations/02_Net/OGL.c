 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//opengl related headers
#include<gl/GL.h>
#include<gl/GLU.h>
//icon header
#include "OGL.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

//opengl realted libraries
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib, "GLU32.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define MAX_CURVES 40
#define PI 3.141596

typedef struct {
	float p0[2];
	float p1[2];
	float p2[2];
} NetThreads;

typedef struct {
	NetThreads curves[MAX_CURVES];
	int curveCount; 
} NetStructure;

// Global net structure
NetStructure net;

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations
//variables for fullscreen
BOOL hk_gbFullScreen = FALSE;
HWND hk_ghwnd = NULL;
DWORD hk_dwStyle;
WINDOWPLACEMENT hk_wpPrev;
//variables for File I/O
char hk_gszLogFileName[] = "Log.txt";
FILE* hk_gpFile = NULL;
//active window related variable
BOOL hk_gbActiveWindow = FALSE;
//exit keypress related
BOOL hk_gbEscapeKeyIsPressed = FALSE;
//opengl related variables
HDC hk_ghdc = NULL;
HGLRC hk_ghrc = NULL;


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
	hk_gpFile = fopen(hk_gszLogFileName, "w");
	if (hk_gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file creation failed!"), TEXT("File I/O Error"), MB_OK);
		exit(0); 
	}
	else
	{
		fprintf(hk_gpFile, "Program started successfully!\n");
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

	hk_ghwnd = hwnd;

	//show window
	ShowWindow(hwnd, iCmdShow);

	//paint the background of the window
	UpdateWindow(hwnd);

	//initialize
	int result = initialize();
	if (result != 0)
	{
		fprintf(hk_gpFile, "Initialize function failed!\n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
		fprintf(hk_gpFile, "Initialize function successfull!\n");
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
			if (hk_gbActiveWindow == TRUE)
			{
				if (hk_gbEscapeKeyIsPressed == TRUE)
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
		ZeroMemory((void*)&hk_wpPrev, sizeof(WINDOWPLACEMENT));
		hk_wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		hk_gbActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		hk_gbActiveWindow = FALSE;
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
			hk_gbEscapeKeyIsPressed = TRUE;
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
			if (hk_gbFullScreen == FALSE)
			{
				toggleFullScreen();
				hk_gbFullScreen = TRUE;
			}
			else
			{
				toggleFullScreen();
				hk_gbFullScreen = FALSE;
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

	if (hk_gbFullScreen == FALSE)
	{
		hk_dwStyle = GetWindowLong(hk_ghwnd, GWL_STYLE);
		if (hk_dwStyle & WS_OVERLAPPEDWINDOW)
		{
			//initialize structure
			ZeroMemory((void*)&mi, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(hk_ghwnd, &hk_wpPrev) && GetMonitorInfo(MonitorFromWindow(hk_ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(hk_ghwnd, GWL_STYLE, hk_dwStyle & ~WS_OVERLAPPEDWINDOW); //remove ws_overlappedwindow
				SetWindowPos(hk_ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
				ShowCursor(FALSE);
			}
		}
	}
	else
	{
		SetWindowPlacement(hk_ghwnd, &hk_wpPrev);
		SetWindowLong(hk_ghwnd, GWL_STYLE, hk_dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(hk_ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
	}	
}

//stub functions
int initialize(void)
{
	//function declaration
	void printGLInfo(void);
	void resize(int, int);
	void initNet(void);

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
	hk_ghdc = GetDC(hk_ghwnd);
	if (hk_ghdc == NULL)
	{
		fprintf(hk_gpFile, "get DC Failed!\n");
		return -1;
	}

	//get matching pixel format index using hdc and pfd
	iPixelFormatIndex = ChoosePixelFormat(hk_ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(hk_gpFile, "choosepixelformat Failed!\n");
		return -2;
	}

	//select the pixel format of found index
	if (SetPixelFormat(hk_ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(hk_gpFile, "setpixelformat Failed!\n");
		return -3;
	}

	//create rendering context using hdc, pfd, pixel format index and chosen pixel format index
	hk_ghrc = wglCreateContext(hk_ghdc);
	if (hk_ghrc == NULL)
	{
		fprintf(hk_gpFile, "wglCreateContext Failed!\n");
		return -4 ;
	}

	//make this rendering context as current context
	if (wglMakeCurrent(hk_ghdc, hk_ghrc) == FALSE)
	{
		fprintf(hk_gpFile, "wglmakecurrent Failed!\n");
		return -5;
	}

	//print opengl info
	printGLInfo();

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	//initNet();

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
	void drawNet(void);
	//code
	//clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT);
	//translate triangle backwards by z
	glTranslatef(0.0f, 0.0f, -2.0f);
	//set matrix to model view mode
	glMatrixMode(GL_MODELVIEW);
	//set into identity matrix
	glLoadIdentity();
	glRotatef(35.0f, 0.5f, 1.0f, 0.0f);

	glColor3f(0.0f, 0.0f, 0.0f);
	glLineWidth(3.0f);
	drawNet();

	//swap the buffers
	SwapBuffers(hk_ghdc);
}

void drawNet()
{
	float length = 10.0f, height = 5.0f, width = 7.0f;
	float scale = 10.0f;

	int xDiv = 10, yDiv = 5, zDiv = 7;

	float x0 = 0 / scale, x1 = length / scale;
	float y0 = 0 / scale, y1 = height / scale;
	float z0 = 0 / scale, z1 = width / scale;

	glTranslatef(-length / (2 * scale), -height / (2 * scale), 0.0f);

	glBegin(GL_LINES);


	// Draw lines on Front and Back Face
	for (int i = 0; i <= xDiv; i++) {
		float x = (length * i / xDiv) / scale;
		// Vertical Lines
		glVertex3f(x, y0, z0); glVertex3f(x, y1, z0);
		glVertex3f(x, y0, z1); glVertex3f(x, y1, z1);
	}

	for (int j = 0; j <= yDiv; j++) {
		float y = (height * j / yDiv) / scale;
		// Horizontal Lines
		glVertex3f(x0, y, z0); glVertex3f(x1, y, z0);
		glVertex3f(x0, y, z1); glVertex3f(x1, y, z1);
	}

	// Draw lines on Left and Right Face
	for (int j = 0; j <= yDiv; j++) {
		float y = (height * j / yDiv) / scale;
		// Horizontal Lines
		glVertex3f(x0, y, z0); glVertex3f(x0, y, z1);
		glVertex3f(x1, y, z0); glVertex3f(x1, y, z1);
	}

	for (int k = 0; k <= zDiv; k++) {
		float z = (width * k / zDiv) / scale;
		// Vertical Lines
		glVertex3f(x0, y0, z); glVertex3f(x0, y1, z);
		glVertex3f(x1, y0, z); glVertex3f(x1, y1, z);
	}

	// TOP FACE
	for (int i = 0; i <= xDiv; i++) {
		float x = (length * i / xDiv) / scale;
		glVertex3f(x, y1, z0); glVertex3f(x, y1, z1);
	}
	for (int k = 0; k <= zDiv; k++) {
		float z = (width * k / zDiv) / scale;
		glVertex3f(x0, y1, z); glVertex3f(x1, y1, z);
	}

	glEnd();
}

/*
void drawSingleThread(NetThreads curve) {
	glBegin(GL_LINE_STRIP);
	for (float t = 0; t <= 1; t += 0.01f) {
		float x = (1 - t) * (1 - t) * curve.p0[0] +
			2 * (1 - t) * t * curve.p1[0] +
			t * t * curve.p2[0];

		float y = (1 - t) * (1 - t) * curve.p0[1] +
			2 * (1 - t) * t * curve.p1[1] +
			t * t * curve.p2[1];

		glVertex2f(x, y);
	}
	glEnd();
}

void drawCircles(NetThreads curve) {
	glBegin(GL_TRIANGLE_FAN);

		glVertex2f(curve.p2[0], curve.p2[1]);
		for (float angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
			float x = curve.p2[0] + 0.02 * cos(angle * PI / 180);
			float y = curve.p2[1] + 0.02 * sin(angle * PI / 180);
			glVertex2f(x, y);
		}

	glEnd();
}

// Function to draw the net structure
void drawNet(void) {
	void drawSingleThread(NetThreads);
	void drawCircles(NetThreads);

	for (int i = 0; i < net.curveCount; i++) {
		drawSingleThread(net.curves[i]);
		drawCircles(net.curves[i]);
	}
}

void initNet(void) {
	net.curveCount = 17; 

	net.curves[0] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.8f, -0.9f} };

	net.curves[1] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.9f, -0.75f} };

	net.curves[2] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.95f, -0.55f} };

	net.curves[3] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.85f, -0.25f} };

	net.curves[4] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.75f, 0.05f} };

	net.curves[5] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.6f, -0.9f} };

	net.curves[6] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.4f, -0.95f} };

	net.curves[7] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {-0.2f, -1.0f} };

	net.curves[8] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.0f, -0.95f} };

	net.curves[9] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.2f, -0.85f} };

	net.curves[10] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.4f, -0.75f} };

	net.curves[11] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.6f, -0.7f} };

	net.curves[12] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.8f, -0.6f} };

	net.curves[13] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.9f, -0.5f} };

	net.curves[14] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {1.0f, -0.35f} };

	net.curves[15] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.95f, -0.15f} };

	net.curves[16] = (NetThreads){ {0.0f, 0.9f}, {-0.1f, 0.4f}, {0.9f, 0.05f} };
}
*/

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
	if (hk_gbFullScreen == TRUE)
	{
		toggleFullScreen();
		hk_gbFullScreen = FALSE;
	}

	// make hdc as current context by releasing rendering context as current context
	if (wglGetCurrentContext() == hk_ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}
	//delete the rendering context
	if (hk_ghrc)
	{
		wglDeleteContext(hk_ghrc);
		hk_ghrc = NULL;
	}
	//release the dc
	if (hk_ghdc)
	{
		ReleaseDC(hk_ghwnd, hk_ghdc);
		hk_ghdc = NULL;
	}
	//destroy window
	if (hk_ghwnd)
	{
		DestroyWindow(hk_ghwnd);
		hk_ghwnd = NULL;
	}
	//close the file
	if (hk_gpFile)
	{
		fprintf(hk_gpFile, "Program terminated successfully!");
		fclose(hk_gpFile);
		hk_gpFile = NULL;
	}
}

