#include<windows.h>
#include<gl/GL.h>
#include<gl/GLU.h>
#include "OGL.h"
#include<stdio.h>
#include<stdlib.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define NUM_COLORS 10

float hk_colors[NUM_COLORS][3] = {
	{1.0f, 0.0f, 0.0f},  // Red
	{0.0f, 1.0f, 0.0f},  // Green
	{0.0f, 0.0f, 1.0f},  // Blue
	{0.0f, 1.0f, 1.0f},  // Cyan
	{1.0f, 0.0f, 1.0f},  // Magenta
	{1.0f, 1.0f, 0.0f},  // Yellow
	{1.0f, 1.0f, 1.0f},  // White
	{0.5f, 0.0f, 0.5f},  // Purple
	{0.5f, 0.5f, 0.5f},   // Gray
	{1.0f, 0.647f, 0.0f},  // Orange
};

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

BOOL hk_gbFullScreen = FALSE;
HWND hk_ghwnd = NULL;
DWORD hk_dwStyle;
WINDOWPLACEMENT hk_wpPrev;

char hk_gchLogFileName[] = "Log.txt";
FILE* hk_gpFile = NULL;
BOOL hk_gbActiveWindow = TRUE;
BOOL hk_gbEscapeKeyIsPressed = FALSE;
HDC hk_ghdc = NULL;
HGLRC hk_ghrc = NULL;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//local functions
	int initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	//variable declaration
	WNDCLASSEX wndClassEx;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045 OpenGl Assignments");
	BOOL bDone = FALSE;

	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	hk_gpFile = fopen(hk_gchLogFileName, "w");
	if (hk_gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file creating failed!"), TEXT("File I/O Error"), MB_OK);
		exit(0);
	}
	else
	{
		fprintf(hk_gpFile, "Program started successfully!\n");
	}

	wndClassEx.cbSize = sizeof(WNDCLASSEX);
	wndClassEx.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndClassEx.cbClsExtra = 0;
	wndClassEx.cbWndExtra = 0;
	wndClassEx.lpfnWndProc = WndProc;
	wndClassEx.hInstance = hInstance;
	wndClassEx.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wndClassEx.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	wndClassEx.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndClassEx.lpszClassName = szAppName;
	wndClassEx.lpszMenuName = NULL;
	wndClassEx.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

	RegisterClassEx(&wndClassEx);

	hwnd = CreateWindowEx(
		WS_EX_APPWINDOW,
		szAppName,
		TEXT("RTR2024-045 OpenGl Assigments"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
		(screenWidth - WIN_WIDTH) / 2,
		(screenHeight - WIN_HEIGHT) / 2,
		WIN_WIDTH,
		WIN_HEIGHT,
		NULL,
		NULL,
		hInstance,
		NULL
	);

	if (!hwnd) {
		fprintf(hk_gpFile, "Create Window Failed. exiting!!\n");
		exit(0);
	}

	hk_ghwnd = hwnd;

	ShowWindow(hwnd, iCmdShow);

	UpdateWindow(hwnd);

	int result = initialize();
	if (result != 0) {
		fprintf(hk_gpFile, "Intialize function failed. exiting!\n");
		DestroyWindow(hwnd);
		hwnd = hk_ghwnd = NULL;
	}
	else {
		fprintf(hk_gpFile, "Initialize function successfull.\n");
	}

	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	//gameloop
	while (!bDone) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
				bDone = TRUE;
			}
			else {
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else {
			if (hk_gbActiveWindow == TRUE) {
				if (hk_gbEscapeKeyIsPressed == TRUE) {
					bDone = TRUE;
				}
				display();
				update();
			}
		}
	}

	uninitialize();

	return ((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	void toggleFullScreen(void);
	void resize(int, int);
	void uninitialize(void);

	switch (iMsg)
	{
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
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullScreen(void)
{
	MONITORINFO mi;

	if (hk_gbFullScreen == FALSE)
	{
		hk_dwStyle = GetWindowLong(hk_ghwnd, GWL_STYLE);
		if (hk_dwStyle & WS_OVERLAPPEDWINDOW)
		{
			ZeroMemory((void*)&mi, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(hk_ghwnd, &hk_wpPrev) && GetMonitorInfo(MonitorFromWindow(hk_ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(hk_ghwnd, GWL_STYLE, hk_dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(hk_ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
				ShowCursor(FALSE);
			}
		}
	}
	else 
	{
		SetWindowPlacement(hk_ghwnd, &hk_wpPrev);
		SetWindowLong(hk_ghwnd, GWL_STYLE, hk_dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(hk_ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED | SWP_NOOWNERZORDER);
		ShowCursor(TRUE);
	}
}

int initialize(void)
{
	//function declaration
	void resize(int, int);

	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex = 0;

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

	hk_ghdc = GetDC(hk_ghwnd);
	if (hk_ghdc == NULL)
	{
		fprintf(hk_gpFile, "GetDC function failed!\n");
		return -1;
	}

	iPixelFormatIndex = ChoosePixelFormat(hk_ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(hk_gpFile, "choosepixelformat Failed!\n");
		return -2;
	}

	if (SetPixelFormat(hk_ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(hk_gpFile, "setpixelformat Failed!\n");
		return -3;
	}

	hk_ghrc = wglCreateContext(hk_ghdc);
	if (hk_ghrc == NULL)
	{
		fprintf(hk_gpFile, "wglCreateContext Failed!\n");
		return -4;
	}

	if (wglMakeCurrent(hk_ghdc, hk_ghrc) == FALSE)
	{
		fprintf(hk_gpFile, "wglmakecurrent Failed!\n");
		return -5;
	}

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
	return 0;
}

void display(void)
{
	//function declaration
	void drawConcentricSquares(void);

	glClear(GL_COLOR_BUFFER_BIT);
	glTranslatef(0.0f, 0.0f, -3.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glLineWidth(2);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	drawConcentricSquares();

	SwapBuffers(hk_ghdc);
}

void drawConcentricSquares(void)
{
	for (int i_hk = 0; i_hk < 10; i_hk++)
	{
		float vertexReducer = (1.0f / 10)*i_hk;
		glColor3f(hk_colors[i_hk][0], hk_colors[i_hk][1], hk_colors[i_hk][2]);
		glBegin(GL_QUADS);
		glVertex3f(-1.0f + vertexReducer, -1.0f + vertexReducer, 0.0f);
		glVertex3f(1.0f - vertexReducer, -1.0f + vertexReducer, 0.0f);
		glVertex3f(1.0f - vertexReducer, 1.0f - vertexReducer, 0.0f);
		glVertex3f(-1.0f + vertexReducer, 1.0f - vertexReducer, 0.0f);
		glEnd();
	}
}

void resize(int width, int height)
{
	if (height <= 0)
	{
		height = 1;
	}

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	//do perspective projection
	gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void update(void)
{

}

void uninitialize(void)
{
	void toggleFullScreen(void);

	// code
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