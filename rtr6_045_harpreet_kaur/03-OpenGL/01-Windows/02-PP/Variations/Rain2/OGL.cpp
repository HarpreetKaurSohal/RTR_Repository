// win32 headers
#include <windows.h>
// other header
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
// opengl related headers
#include <GL/glew.h> //this should be included above gl.h always
#include <gl/GL.h>
#include "vmath.h"
using namespace vmath;
// icon header
#include "OGL.h"
// functions from library
// getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
// UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
// PostQuitMessage(), DefWindowProc()

// opengl realted libraries
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "opengl32.lib")

// macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define CUBEMAP_SIZE 512
#define PI 3.14159

// Rain particle configuration
#define NUM_RAINDROPS 4000
#define RAIN_RADIUS 50.0
#define RAIN_HEIGHT 30.0
#define RAIN_SPEED_MIN 15.0
#define RAIN_SPEED_MAX 25.0
#define RAIN_LENGTH 0.65

typedef struct
{
	float x, y, z;
	float speed;
} RainParticle;

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations
// variables for fullscreen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
// variables for File I/O
char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;
// active window related variable
BOOL gbActiveWindow = FALSE;
// exit keypress related
BOOL gbEscapeKeyIsPressed = FALSE;
// opengl related variables
HDC ghdc = NULL;
HGLRC ghrc = NULL;

// shader related variables
GLuint skyboxProgramObject = 0;
GLuint rainProgramObject = 0;

enum
{
	AMC_ATTRIBUTE_POSITION = 0,
};

GLuint skyboxVAO = 0;
GLuint skyboxVBO = 0;
GLuint rainVAO = 0;
GLuint rainVBO = 0;

GLuint skyboxViewUniform = 0;
GLuint skyboxProjectionUniform = 0;
GLuint skyboxTextureUniform = 0;
GLuint rainViewUniform = 0;
GLuint rainProjectionUniform = 0;
GLuint rainColorUniform = 0;

GLuint skyboxTexture = 0;

// Rain particle data
RainParticle rainParticles[NUM_RAINDROPS];
float rainVertexData[NUM_RAINDROPS * 6];
float lastTime = 0.0f;

mat4 perspectiveProjectionMatrix;

// Camera rotation
float cameraYaw = 0.0;
float cameraPitch = 0.0;
float rotationSpeed = 0.5f;

float skyboxVertices[] = {
	// Positions are kept the same, but we'll invert faces by reversing winding order
	-1.0,
	1.0,
	-1.0,
	-1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,

	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,

	1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,

	-1.0,
	-1.0,
	1.0,
	-1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,

	-1.0,
	1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
	-1.0,

	-1.0,
	-1.0,
	-1.0,
	-1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	-1.0,
	1.0,
	-1.0,
	-1.0,
	-1.0,
	-1.0,
	1.0,
	1.0,
	-1.0,
	1.0,
};

// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	// local function declaration
	int initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	// variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045");
	BOOL bDone = FALSE;
	// centering of window
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// create File and check if created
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

	// code
	// window class initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc; // function pointer
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH); // return value typecasted to hbrush type
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

	// registration of window class, same as glutInit()
	RegisterClassEx(&wndclass);

	// create window
	hwnd = CreateWindowEx(WS_EX_APPWINDOW,														// Window style extended application window above taskbar
						  szAppName,															// window class name
						  TEXT("Harpreet Kaur"),												// glutCreateWindow window name parameter
						  WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE, // type DWORD double word,
						  (screenWidth - WIN_WIDTH) / 2,										// glutInitWindowPosition() parameter
						  (screenHeight - WIN_HEIGHT) / 2,										// glutInitWindowPosition() parameter
						  WIN_WIDTH,															// width of window, glutInitWindowSize()
						  WIN_HEIGHT,															// height of window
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

	// show window
	ShowWindow(hwnd, iCmdShow);

	// paint the background of the window
	UpdateWindow(hwnd);

	// initialize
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

	// set this window as foreground and active window
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	// Game loop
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

				// render
				display();
				// update
				update();
			}
		}
	}

	// uninitialize
	uninitialize();

	return ((int)msg.wParam);
}

// callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	// function declaration
	void toggleFullScreen(void);
	void resize(int, int);
	void uninitialize(void);

	// code
	switch (iMsg)
	{
	// mesagehandler, messagelistener, eventlistener
	case WM_CREATE:
		ZeroMemory((void *)&wpPrev, sizeof(WINDOWPLACEMENT));
		wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		gbActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		gbActiveWindow = FALSE;
		break;
	case WM_ERASEBKGND:
		return (0);
	case WM_SIZE:
		resize(LOWORD(lParam), HIWORD(lParam));
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			gbEscapeKeyIsPressed = TRUE;
			break;
		case VK_LEFT: // Left arrow
			cameraYaw -= rotationSpeed * 2;
			break;
		case VK_RIGHT: // Right arrow
			cameraYaw += rotationSpeed * 2;
			break;
		case VK_UP: // Up arrow
			cameraPitch -= rotationSpeed * 2;
			break;
		default:
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'D': // Down 
		case 'd':
			cameraPitch += rotationSpeed * 2;
			break;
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
	case WM_DESTROY: // glutLeaveMainLoop()
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullScreen(void)
{
	// variable declaration
	MONITORINFO mi;

	if (gbFullScreen == FALSE)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			// initialize structure
			ZeroMemory((void *)&mi, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW); // remove ws_overlappedwindow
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

// stub functions
int initialize(void)
{
	// function declaration
	void printGLInfo(void);
	void resize(int, int);
	void uninitialize(void);
	void initializeRainParticles(void);
	void updateRainVertexBuffer(void);

	// variable declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex = 0;
	GLenum glewResult;

	// code
	// pixel format descriptor initialization
	ZeroMemory((void *)&pfd, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cRedBits = 8;
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;
	pfd.cDepthBits = 32; // for 3D depth

	// getDC
	ghdc = GetDC(ghwnd);
	if (ghdc == NULL)
	{
		fprintf(gpFile, "get DC Failed!\n");
		return -1;
	}

	// get matching pixel format index using hdc and pfd
	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(gpFile, "choosepixelformat Failed!\n");
		return -2;
	}

	// select the pixel format of found index
	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(gpFile, "setpixelformat Failed!\n");
		return -3;
	}

	// create rendering context using hdc, pfd, pixel format index and chosen pixel format index
	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		fprintf(gpFile, "wglCreateContext Failed!\n");
		return -4;
	}

	// make this rendering context as current context
	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		fprintf(gpFile, "wglmakecurrent Failed!\n");
		return -5;
	}

	// initialize glew
	glewResult = glewInit();
	if (glewResult != GLEW_OK)
	{
		fprintf(gpFile, "glew Init Failed!\n");
		return -6;
	}

	// print opengl info
	printGLInfo();

	// VERTEX SHADER
	//  *******************************************
	// GLSL version 4.60 * 100 = 460
	const GLchar *skybox_vertexShaderSourceCode =
		"#version 460 core\n"
		"in vec3 aPos;\n"
		"out vec3 TexCoords;\n"
		"uniform mat4 projection;\n"
		"uniform mat4 view;\n"
		"\n"
		"void main() {"
		"TexCoords = aPos;"
		"vec4 pos = projection * view * vec4(aPos, 1.0);"
		"gl_Position = pos.xyww;"
		"};\n";
	GLuint skybox_vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(skybox_vertexShaderObject, 1, (const GLchar **)&skybox_vertexShaderSourceCode, NULL);

	glCompileShader(skybox_vertexShaderObject);
	// using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar *szInfoLog = NULL;

	// get compilation status
	glGetShaderiv(skybox_vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(skybox_vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(skybox_vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}

	// rain vertex shader
	const GLchar *rain_vertexShaderSourceCode =
		"#version 460 core\n"
		"in vec3 aPosition;\n"
		"uniform mat4 view;\n"
		"uniform mat4 projection;\n"
		"\n"
		"void main() {\n"
		"gl_Position = projection * view * vec4(aPosition, 1.0);\n"
		"};\n";
	GLuint rain_vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(rain_vertexShaderObject, 1, (const GLchar **)&rain_vertexShaderSourceCode, NULL);

	glCompileShader(rain_vertexShaderObject);
	// using these three variables for error checking
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;

	// get compilation status
	glGetShaderiv(rain_vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(rain_vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(rain_vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Rain Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}
	// *******************************************

	// FRAGMENT SHADER
	//  *******************************************
	const GLchar *skybox_fragmentShaderSourceCode =
		"#version 460 core\n"
		"precision mediump float;\n"
		"out vec4 FragColor;\n"
		"in vec3 TexCoords;\n"
		"uniform samplerCube skybox;\n"
		"\n"
		"void main() {\n"
		"    FragColor = texture(skybox, TexCoords);\n"
		"}\n";

	GLuint skybox_fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(skybox_fragmentShaderObject, 1, (const GLchar **)&skybox_fragmentShaderSourceCode, NULL);

	glCompileShader(skybox_fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(skybox_fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(skybox_fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(skybox_fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}

	// rain fragment shader
	const GLchar *rain_fragmentShaderSourceCode =
		"#version 460 core\n"
		"precision mediump float;\n"
		"out vec4 FragColor;\n"
		"uniform vec4 rainColor;\n"
		"\n"
		"void main() {\n"
		"FragColor = rainColor;\n"
		"}\n";

	GLuint rain_fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(rain_fragmentShaderObject, 1, (const GLchar **)&rain_fragmentShaderSourceCode, NULL);

	glCompileShader(rain_fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(rain_fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(rain_fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(rain_fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Rain Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}
	// *******************************************

	// CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	//  *******************************************
	skyboxProgramObject = glCreateProgram();
	glAttachShader(skyboxProgramObject, skybox_vertexShaderObject);
	glAttachShader(skyboxProgramObject, skybox_fragmentShaderObject);

	// bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(skyboxProgramObject, AMC_ATTRIBUTE_POSITION, "aPos");
	glLinkProgram(skyboxProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(skyboxProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetProgramiv(skyboxProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetProgramInfoLog(skyboxProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	// rain shader program
	rainProgramObject = glCreateProgram();
	glAttachShader(rainProgramObject, rain_vertexShaderObject);
	glAttachShader(rainProgramObject, rain_fragmentShaderObject);

	// bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(rainProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glLinkProgram(rainProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(rainProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetProgramiv(rainProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetProgramInfoLog(rainProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	// get the required uniform location from the shader
	skyboxViewUniform = glGetUniformLocation(skyboxProgramObject, "view");
	skyboxProjectionUniform = glGetUniformLocation(skyboxProgramObject, "projection");
	rainViewUniform = glGetUniformLocation(rainProgramObject, "view");
	rainProjectionUniform = glGetUniformLocation(rainProgramObject, "projection");
	skyboxTextureUniform = glGetUniformLocation(skyboxProgramObject, "skybox");
	rainColorUniform = glGetUniformLocation(rainProgramObject, "rainColor");
	// provide vertex position, color, normal, texcoord...
	// vertex array object for array of vertex attributes
	glGenVertexArrays(1, &skyboxVAO);
	glBindVertexArray(skyboxVAO);
	// position
	glGenBuffers(1, &skyboxVBO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// rain VAO
	glGenVertexArrays(1, &rainVAO);
	glBindVertexArray(rainVAO);
	// position
	glGenBuffers(1, &rainVBO);
	glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(rainVertexData), rainVertexData, GL_DYNAMIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// cubemap texture
	GLenum targets[] = {
		GL_TEXTURE_CUBE_MAP_POSITIVE_X, // right
		GL_TEXTURE_CUBE_MAP_NEGATIVE_X, // left
		GL_TEXTURE_CUBE_MAP_POSITIVE_Y, // top
		GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, // bottom
		GL_TEXTURE_CUBE_MAP_POSITIVE_Z, // front
		GL_TEXTURE_CUBE_MAP_NEGATIVE_Z	// back
	};
	unsigned char faceColors[6][4] = {
		{100, 100, 100, 255}, // right - red
		{50, 50, 50, 255}, // left - green
		{100, 100, 100, 255}, // top - blue
		{50, 50, 50, 255}, // bottom - yellow
		{100, 100, 100, 255}, // front - magenta
		{50, 50, 50, 255}  // back - cyan
	};
	unsigned char *faceData = (unsigned char *)malloc(CUBEMAP_SIZE * CUBEMAP_SIZE * 4);
	glGenTextures(1, &skyboxTexture);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
	for (int i = 0; i < 6; i++)
	{
		for (int j = 0; j < CUBEMAP_SIZE * CUBEMAP_SIZE; j++) {
			faceData[j * 4 + 0] = faceColors[i][0];
			faceData[j * 4 + 1] = faceColors[i][1];
			faceData[j * 4 + 2] = faceColors[i][2];
			faceData[j * 4 + 3] = faceColors[i][3];
		}
		glTexImage2D(
			targets[i],
			0,
			GL_RGBA,
			CUBEMAP_SIZE,
			CUBEMAP_SIZE,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			faceData);
	}
	free(faceData);

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	// *******************************************

	// depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glDisable(GL_CULL_FACE);

	// from here onwards opengl code starts
	// tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	// analogous to glLoadIdentity() from resize
	perspectiveProjectionMatrix = mat4::identity();

	initializeRainParticles();
	updateRainVertexBuffer();  

	// warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
	return 0;
}

void initializeRainParticles(void)
{
	for (int i = 0; i < NUM_RAINDROPS; ++i)
	{
		rainParticles[i].x = ((float)rand() / RAND_MAX - 0.5f) * RAIN_RADIUS * 2.0f;
		rainParticles[i].y = ((float)rand() / RAND_MAX) * RAIN_HEIGHT;
		rainParticles[i].z = ((float)rand() / RAND_MAX - 0.5f) * RAIN_RADIUS * 2.0f;
		rainParticles[i].speed = RAIN_SPEED_MIN + ((float)rand() / RAND_MAX) * (RAIN_SPEED_MAX - RAIN_SPEED_MIN);
	}
}

void printGLInfo(void)
{
	// variable declaration
	GLint numExtensions, i;

	// code
	// print opengl information
	fprintf(gpFile, "OPENGL INFORMATION\n");
	fprintf(gpFile, "*******************\n");
	fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(gpFile, "GLSL Version : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	// get number of extensions
	glGetIntegerv(GL_NUM_EXTENSIONS, &numExtensions);
	// print opengl extensions
	for (i = 0; i < numExtensions; i++)
	{
		fprintf(gpFile, "%s\n", glGetStringi(GL_EXTENSIONS, i));
	}
	fprintf(gpFile, "*******************\n");
}

void resize(int width, int height)
{
	// code
	// if height by accident becomes 0 make it one
	if (height <= 0)
	{
		height = 1;
	}
	// set the viewport
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);

	// perspective projection, glMatrixMode
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
	// code
	// clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	mat4 rotateY = vmath::rotate(cameraYaw, 0.0f, 1.0f, 0.0f);
	mat4 rotateX = vmath::rotate(cameraPitch, 1.0f, 0.0f, 0.0f);
	
	mat4 skyboxView = rotateX * rotateY;

	// use shader program object- skybox
	glDepthFunc(GL_LEQUAL);
	glUseProgram(skyboxProgramObject);

	glUniformMatrix4fv(skyboxViewUniform, 1, GL_FALSE, skyboxView);
	glUniformMatrix4fv(skyboxProjectionUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
	glUniform1i(skyboxTextureUniform, 0);

	glBindVertexArray(skyboxVAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
	glUseProgram(0);

	// use shader program object- rain
	mat4 rainView = skyboxView;

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);

	glUseProgram(rainProgramObject);
	glUniformMatrix4fv(rainViewUniform, 1, GL_FALSE, rainView);
	glUniformMatrix4fv(rainProjectionUniform, 1, GL_FALSE, perspectiveProjectionMatrix);
	glUniform4f(rainColorUniform, 0.7, 0.8, 0.9, 0.6);

	glBindVertexArray(rainVAO);
	glDrawArrays(GL_LINES, 0, NUM_RAINDROPS * 2);
	glBindVertexArray(0);

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glUseProgram(0);

	// swap the buffers
	SwapBuffers(ghdc);
}

void updateRainParticles(float deltaTime)
{
	float bottomY = -RAIN_HEIGHT / 2.0f;
	float topY = RAIN_HEIGHT / 2.0f;

	for (int i = 0; i < NUM_RAINDROPS; ++i)
	{
		// Move particle downward
		rainParticles[i].y -= rainParticles[i].speed * deltaTime;

		// Respawn at top if fallen below bottom
		if (rainParticles[i].y < bottomY)
		{
			rainParticles[i].y = topY;
			rainParticles[i].x = ((float)rand() / RAND_MAX - 0.5f) * RAIN_RADIUS * 2.0f;
			rainParticles[i].z = ((float)rand() / RAND_MAX - 0.5f) * RAIN_RADIUS * 2.0f;
			rainParticles[i].speed = RAIN_SPEED_MIN + ((float)rand() / RAND_MAX) * (RAIN_SPEED_MAX - RAIN_SPEED_MIN);
		}
	}
}

void updateRainVertexBuffer(void)
{
	for (int i = 0; i < NUM_RAINDROPS; ++i)
	{
		int index = i * 6;
		// Start point (top of raindrop)
		rainVertexData[index + 0] = rainParticles[i].x;
		rainVertexData[index + 1] = rainParticles[i].y;
		rainVertexData[index + 2] = rainParticles[i].z;
		// End point (bottom of raindrop streak)
		rainVertexData[index + 3] = rainParticles[i].x;
		rainVertexData[index + 4] = rainParticles[i].y - RAIN_LENGTH;
		rainVertexData[index + 5] = rainParticles[i].z;
	}

	// Upload to GPU
	glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * NUM_RAINDROPS * 6, rainVertexData);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void update(void)
{
	// code
	static double start = 0.0;
	if (start == 0.0)
		start = (double)clock() / (double)CLOCKS_PER_SEC;
	double now = (double)clock() / (double)CLOCKS_PER_SEC;
	float currentTime = (float)(now - start);
	float deltaTime = (lastTime == 0.0f) ? 0.016f : (currentTime - lastTime); // ~60fps default
	lastTime = currentTime;
	updateRainParticles(deltaTime);
	updateRainVertexBuffer();
}

void uninitialize(void)
{
	// function declaration
	void toggleFullScreen(void);

	// code
	// if fullscreen restore to normal before exiting
	if (gbFullScreen == TRUE)
	{
		toggleFullScreen();
		gbFullScreen = FALSE;
	}
	if (skyboxTexture)
	{
		glDeleteTextures(1, &skyboxTexture);
		skyboxTexture = 0;
	}
	// free vbo of position
	if (rainVBO)
	{
		glDeleteBuffers(1, &rainVBO);
		rainVBO = 0;
	}
	// free rainVAO
	if (rainVAO)
	{
		glDeleteVertexArrays(1, &rainVAO);
		rainVAO = 0;
	}
	// free vbo of position
	if (skyboxVBO)
	{
		glDeleteBuffers(1, &skyboxVBO);
		skyboxVBO = 0;
	}
	// free skyboxVAO
	if (skyboxVAO)
	{
		glDeleteVertexArrays(1, &skyboxVAO);
		skyboxVAO = 0;
	}

	// delete/detach shader objects and delete shader program object
	if (skyboxProgramObject)
	{
		glUseProgram(skyboxProgramObject);
		GLint numShaders;
		glGetProgramiv(skyboxProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0)
		{
			GLuint *pShaders = (GLuint *)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL)
			{
				glGetAttachedShaders(skyboxProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++)
				{
					glDetachShader(skyboxProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(skyboxProgramObject);
		skyboxProgramObject = 0;
	}
	if (rainProgramObject)
	{
		glUseProgram(rainProgramObject);
		GLint numShaders;
		glGetProgramiv(rainProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0)
		{
			GLuint *pShaders = (GLuint *)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL)
			{
				glGetAttachedShaders(rainProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++)
				{
					glDetachShader(rainProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(rainProgramObject);
		rainProgramObject = 0;
	}
	// make hdc as current context by releasing rendering context as current context
	if (wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}
	// delete the rendering context
	if (ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}
	// release the dc
	if (ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}
	// destroy window
	if (ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}
	// close the file
	if (gpFile)
	{
		fprintf(gpFile, "Program terminated successfully!");
		fclose(gpFile);
		gpFile = NULL;
	}
}
