#include<windows.h>
#include<gl/GL.h>
#include<gl/GLU.h>
#include "OGL.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include <time.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define PI 3.14

float tiranga[3][3] = { { 1.0f, 0.6f, 0.2f }, { 1.0f, 1.0f, 1.0f}, {0.0745f, 0.5333, 0.0314f} };

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

char gchLogFileName[] = "Log.txt";
FILE* gpFile = NULL;
BOOL gbActiveWindow = TRUE;
BOOL gbEscapeKeyIsPressed = FALSE;
HDC ghdc = NULL;
HGLRC ghrc = NULL;

float gbChakraScale = 1.0f;
float gbJyotScale = 0.0f;
GLfloat gbAngleChakra = 0.0f;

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

	gpFile = fopen(gchLogFileName, "w");
	if (gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file creating failed!"), TEXT("File I/O Error"), MB_OK);
		exit(0);
	}
	else
	{
		fprintf(gpFile, "Program started successfully!\n");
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
		fprintf(gpFile, "Create Window Failed. exiting!!\n");
		exit(0);
	}

	ghwnd = hwnd;

	ShowWindow(hwnd, iCmdShow);

	UpdateWindow(hwnd);

	int result = initialize();
	if (result != 0) {
		fprintf(gpFile, "Intialize function failed. exiting!\n");
		DestroyWindow(hwnd);
		hwnd = ghwnd = NULL;
	}
	else {
		fprintf(gpFile, "Initialize function successfull.\n");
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
			if (gbActiveWindow == TRUE) {
				if (gbEscapeKeyIsPressed == TRUE) {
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

	if (gbFullScreen == FALSE)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			ZeroMemory((void*)&mi, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
				ShowCursor(FALSE);
			}
		}
	}
	else 
	{
		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED | SWP_NOOWNERZORDER);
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

	ghdc = GetDC(ghwnd);
	if (ghdc == NULL)
	{
		fprintf(gpFile, "GetDC function failed!\n");
		return -1;
	}

	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(gpFile, "choosepixelformat Failed!\n");
		return -2;
	}

	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(gpFile, "setpixelformat Failed!\n");
		return -3;
	}

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		fprintf(gpFile, "wglCreateContext Failed!\n");
		return -4;
	}

	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		fprintf(gpFile, "wglmakecurrent Failed!\n");
		return -5;
	}

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
	return 0;
}

void display(void)
{
	void drawAshokChakra(float, float);
	void drawAmarJawanJyot(void);

	glClear(GL_COLOR_BUFFER_BIT);
	glTranslatef(0.0f, 0.0f, -3.0f);
	glScalef(1.7f, 2.0f, 1.5f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//flag
	glBegin(GL_QUADS);
	glColor3f(tiranga[0][0], tiranga[0][1], tiranga[0][2]);
	glVertex3f(1.0f, 1.0f, 0.0f);
	glVertex3f(-1.0f, 1.0f, 0.0f);
	glColor3f(tiranga[1][0], tiranga[1][1], tiranga[1][2]);
	glVertex3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.0f, 0.0f, 0.0f);

	glColor3f(tiranga[1][0], tiranga[1][1], tiranga[1][2]);
	glVertex3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-1.0f, 0.0f, 0.0f);
	glColor3f(tiranga[2][0], tiranga[2][1], tiranga[2][2]);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 0.0f);
	glEnd();

	//ashok chakra
	glPushMatrix();
	glRotatef(gbAngleChakra, 0.0f, 0.0f, 1.0f);
	glScalef(gbChakraScale, gbChakraScale, gbChakraScale);
	drawAshokChakra(0.0f, 0.0f);
	glPopMatrix();

	//draw AJJ
	glPushMatrix();
	glScalef(gbJyotScale, gbJyotScale, gbJyotScale);
	drawAmarJawanJyot();
	glPopMatrix();

	SwapBuffers(ghdc);
}

void drawAmarJawanJyot(void)
{
	glColor4f(0.0f, 0.0f, 0.0f, gbJyotScale);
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
	glColor4f(1.0f, 1.0f, 1.0f, gbChakraScale); // Setting color to white with transparency 
	glVertex3f(centerX, centerY, 0.0f);
	for (degree = 0.0f; degree <= 360.0f; degree++)
	{
		glVertex3f(centerX + radius * cos(degree * PI / 180), centerY + radius * sin(degree * PI / 180), 0.0f);
	} glEnd();

	glLineWidth(4.0f);
	glBegin(GL_LINE_LOOP);
	glColor4f(0.0f, 0.0f, 1.0f, gbChakraScale); // Blue color
	for (float degree = 0.0f; degree < 360.0f; degree++) {
		glVertex3f(centerX + radius * cos(degree * PI / 180),
			centerY + radius * sin(degree * PI / 180),
			0.0f);
	}
	glEnd();

	// Draw the spokes
	radius = 0.18f;
	glColor4f(0.0f, 0.0f, 1.0f, gbChakraScale); // blue color for spokes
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

//void update(void)
//{
//	float speed = 0.0001f;
//	if (gbChakraScale >= 0.0f) gbChakraScale -= speed;
//	if(gbJyotScale <= 1.0f) gbJyotScale += speed;
//}

void update(void)
{
	float speed = 0.0001f;
	gbAngleChakra += 0.01f;

	if (gbAngleChakra >= 360.0f) gbAngleChakra -= 360.0f;
	static int started = 0;
	static clock_t startTime;

	if (!started) {
		startTime = clock();
		started = 1;
		return;
	}

	double elapsedSeconds = (double)(clock() - startTime) / CLOCKS_PER_SEC;
	if (elapsedSeconds < 5.0) {
		return;
	}

	// Now do the updates
	if (gbChakraScale >= 0.0f) gbChakraScale -= speed;
	if (gbJyotScale <= 1.0f) gbJyotScale += speed;
}


void uninitialize(void)
{
	void toggleFullScreen(void);

	// code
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