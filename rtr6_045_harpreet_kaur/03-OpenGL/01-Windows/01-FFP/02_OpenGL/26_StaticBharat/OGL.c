#include<windows.h>
#include<gl/GL.h>
#include<gl/GLU.h>
#include "OGL.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#pragma comment(lib, "opengl32.lib")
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
	void initBharat(void);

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
	initBharat();

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
	return 0;
}

void display(void)
{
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

	SwapBuffers(hk_ghdc);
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