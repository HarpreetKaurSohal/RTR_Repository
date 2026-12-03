 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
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
#define MAX_LIMIT_CUBE_TRANSLATE_X 8.0f
#define MIN_LIMIT_CUBE_TRANSLATE_X 0.0f
#define MAX_LIMIT_CUBE_TRANSLATE_Y 4.0f
#define MIN_LIMIT_CUBE_TRANSLATE_Y -4.0f
#define CLOSEST_LIMIT_CUBE_TRANSLATE_Z 5.0f
#define FARTHEST_LIMIT_CUBE_TRANSLATE_Z -20.0f
#define INCREMENT 0.1f
#define DECREMENT 0.1f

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
GLfloat hk_translateCubeX = 1.0f;
GLfloat hk_translateCubeY = 0.0f;
GLfloat hk_translateCubeZ = 0.0f;
GLfloat hk_cubeScale = 0.25f;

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
		case VK_RIGHT:
			//to translate cube right
			if (hk_translateCubeX < MAX_LIMIT_CUBE_TRANSLATE_X)
			{
				hk_translateCubeX += INCREMENT;
			}
			break;
		case VK_LEFT:
			//to translate cube left
			if (hk_translateCubeX > MIN_LIMIT_CUBE_TRANSLATE_X)
			{
				hk_translateCubeX -= DECREMENT;
			}
			break;
		case VK_UP:
			//to translate cube up
			if (hk_translateCubeY < MAX_LIMIT_CUBE_TRANSLATE_Y)
			{
				hk_translateCubeY += INCREMENT;
			}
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
	BOOL loadGLTexture(GLuint*, TCHAR[]);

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
	pfd.cDepthBits = 32; //for 3D depth
	pfd.cStencilBits = 32; //without this line stencil buffer wont work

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

	//depth related function calls
	glShadeModel(GL_SMOOTH); 
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//loadTexture
	if (loadGLTexture(&hk_textureMarble, MAKEINTRESOURCE(IDBITMAP_MARBLE)) == FALSE)
	{
		fprintf(hk_gpFile, "Failed to create marble texture!");
		return -6;
	}

	//enable texturing
	glEnable(GL_TEXTURE_2D);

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

BOOL loadGLTexture(GLuint* texture, TCHAR imageResourceId[])
{
	//variable declaration
	HBITMAP hBitmap = NULL;
	BITMAP bmp;
	BOOL bResult = FALSE;

	//code
	//Load the bitmap as image
	hBitmap = (HBITMAP)LoadImageA(GetModuleHandleA(NULL), imageResourceId, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	if (hBitmap)
	{
		bResult = TRUE;

		//get bitmap structure from the loaded bitmap image
		GetObjectA(hBitmap, sizeof(BITMAP), &bmp);

		//Generate OpenGl texture object
		glGenTextures(1, texture);

		//bind to the newly created empty structure object
		glBindTexture(GL_TEXTURE_2D, *texture);

		//unpack the image in memory for faster loading
		glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

		//mipmapping functions
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, bmp.bmWidth, bmp.bmHeight, GL_BGR_EXT, GL_UNSIGNED_BYTE, bmp.bmBits); //3=rgb

		glBindTexture(GL_TEXTURE_2D, 0);

		DeleteObject(hBitmap);
		hBitmap = NULL;
	}

	return bResult;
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
	gluLookAt(5.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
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
	glScalef(0.0f, 1.0f, 1.0f);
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
	SwapBuffers(hk_ghdc);
}

void loadFloor(void)
{
	//code
	//translate triangle backwards by z
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -2.0f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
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
	hk_angleCube += 0.05f;
	if (hk_angleCube >= 360.0f)
	{
		hk_angleCube -= 360.0f;
	}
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

	//clear textures
	if (hk_textureMarble) {
		glDeleteTextures(1, &hk_textureMarble);
		hk_textureMarble = 0;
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

