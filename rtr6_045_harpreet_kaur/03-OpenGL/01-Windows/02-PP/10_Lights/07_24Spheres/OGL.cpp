 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
//opengl related headers
#include<GL/glew.h> //this should be included above gl.h always
#include<gl/GL.h>
#include "vmath.h"
#include "Sphere.h"
using namespace vmath;
//icon header
#include "OGL.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

//opengl realted libraries
#pragma comment(lib,"glew32.lib")
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib,"Sphere.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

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

//shader related variables
GLuint shaderProgramObject_pv = 0;
GLuint shaderProgramObject_pf = 0;

float sphere_vertices[1146];
float sphere_normals[1146];
float sphere_textures[764];
unsigned short sphere_elements[2280];
int gNumVertices = 0;
int gNumElements = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
	AMC_ATTRIBUTE_NORMAL
};

GLuint vao[24];
GLuint vbo_position[24];
GLuint vbo_normal[24];
GLuint vbo_element[24];

GLuint modelMatrixUniform = 0;
GLuint viewMatrixUniform = 0;
GLuint projectionMatrixUniform = 0;

mat4 perspectiveProjectionMatrix;

//light variables
GLuint laUniform = 0;
GLuint ldUniform = 0;
GLuint lsUniform = 0;
GLuint kaUniform = 0;
GLuint kdUniform = 0;
GLuint ksUniform = 0;
GLuint materialShininessUniform = 0;
GLuint lightPositionUniform = 0;
GLuint LKeyPressedUniform = 0;

BOOL bLight = FALSE;
GLuint pv_pfToggle = 0;

struct Light {
	vec4 ambient;
	vec4 diffused;
	vec4 specular;
	vec4 position;
};
struct Light light;

//MATERIALS
// Ambient colors
GLfloat materialAmbient[24][4] = {
	{0.0215f, 0.1745f, 0.0215f, 1.0f},   // Emerald
	{0.135f, 0.2225f, 0.1575f, 1.0f},    // Jade
	{0.05375f, 0.05f, 0.06625f, 1.0f},   // Obsidian
	{0.25f, 0.20725f, 0.20725f, 1.0f},   // Pearl
	{0.1745f, 0.01175f, 0.01175f, 1.0f}, // Ruby
	{0.1f, 0.18725f, 0.1745f, 1.0f},     // Turquoise
	{0.329412f, 0.223529f, 0.027451f, 1.0f}, // Brass
	{0.2125f, 0.1275f, 0.054f, 1.0f},    // Bronze
	{0.25f, 0.25f, 0.25f, 1.0f},         // Chrome
	{0.19125f, 0.0735f, 0.0225f, 1.0f},  // Copper
	{0.24725f, 0.1995f, 0.0745f, 1.0f},  // Gold
	{0.19225f, 0.19225f, 0.19225f, 1.0f},// Silver
	{0.0f, 0.0f, 0.0f, 1.0f},            // Black plastic
	{0.0f, 0.1f, 0.06f, 1.0f},           // Cyan plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Green plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Red plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // White plastic
	{0.0f, 0.0f, 0.0f, 1.0f},            // Yellow plastic
	{0.02f, 0.02f, 0.02f, 1.0f},         // Black rubber
	{0.0f, 0.05f, 0.05f, 1.0f},          // Cyan rubber
	{0.0f, 0.05f, 0.0f, 1.0f},           // Green rubber
	{0.05f, 0.0f, 0.0f, 1.0f},           // Red rubber
	{0.05f, 0.05f, 0.05f, 1.0f},         // White rubber
	{0.05f, 0.05f, 0.0f, 1.0f}           // Yellow rubber
};

// Diffuse colors
GLfloat materialDiffused[24][4] = {
	{0.07568f, 0.61424f, 0.07568f, 1.0f}, // Emerald
	{0.54f, 0.89f, 0.63f, 1.0f},          // Jade
	{0.18275f, 0.17f, 0.22525f, 1.0f},    // Obsidian
	{1.0f, 0.829f, 0.829f, 1.0f},         // Pearl
	{0.61424f, 0.04136f, 0.04136f, 1.0f}, // Ruby
	{0.396f, 0.74151f, 0.69102f, 1.0f},   // Turquoise
	{0.780392f, 0.568627f, 0.113725f, 1.0f}, // Brass
	{0.714f, 0.4284f, 0.18144f, 1.0f},    // Bronze
	{0.4f, 0.4f, 0.4f, 1.0f},             // Chrome
	{0.7038f, 0.27048f, 0.0828f, 1.0f},   // Copper
	{0.75164f, 0.60648f, 0.22648f, 1.0f}, // Gold
	{0.50754f, 0.50754f, 0.50754f, 1.0f}, // Silver
	{0.01f, 0.01f, 0.01f, 1.0f},          // Black plastic
	{0.0f, 0.50980392f, 0.50980392f, 1.0f}, // Cyan plastic
	{0.1f, 0.35f, 0.1f, 1.0f},            // Green plastic
	{0.5f, 0.0f, 0.0f, 1.0f},             // Red plastic
	{0.55f, 0.55f, 0.55f, 1.0f},          // White plastic
	{0.5f, 0.5f, 0.0f, 1.0f},             // Yellow plastic
	{0.01f, 0.01f, 0.01f, 1.0f},          // Black rubber
	{0.4f, 0.5f, 0.5f, 1.0f},             // Cyan rubber
	{0.4f, 0.5f, 0.4f, 1.0f},             // Green rubber
	{0.5f, 0.4f, 0.4f, 1.0f},             // Red rubber
	{0.5f, 0.5f, 0.5f, 1.0f},             // White rubber
	{0.5f, 0.5f, 0.4f, 1.0f}              // Yellow rubber
};

// Specular colors
GLfloat materialSpecular[24][4] = {
	{0.633f, 0.727811f, 0.633f, 1.0f},     // Emerald
	{0.316228f, 0.316228f, 0.316228f, 1.0f}, // Jade
	{0.332741f, 0.328634f, 0.346435f, 1.0f}, // Obsidian
	{0.296648f, 0.296648f, 0.296648f, 1.0f}, // Pearl
	{0.727811f, 0.626959f, 0.626959f, 1.0f}, // Ruby
	{0.297254f, 0.30829f, 0.306678f, 1.0f},  // Turquoise
	{0.992157f, 0.941176f, 0.807843f, 1.0f}, // Brass
	{0.393548f, 0.271906f, 0.166721f, 1.0f}, // Bronze
	{0.774597f, 0.774597f, 0.774597f, 1.0f}, // Chrome
	{0.256777f, 0.137622f, 0.086014f, 1.0f}, // Copper
	{0.628281f, 0.555802f, 0.366065f, 1.0f}, // Gold
	{0.508273f, 0.508273f, 0.508273f, 1.0f}, // Silver
	{0.50f, 0.50f, 0.50f, 1.0f},             // Black plastic
	{0.50196078f, 0.50196078f, 0.50196078f, 1.0f}, // Cyan plastic
	{0.45f, 0.55f, 0.45f, 1.0f},             // Green plastic
	{0.7f, 0.6f, 0.6f, 1.0f},                // Red plastic
	{0.70f, 0.70f, 0.70f, 1.0f},             // White plastic
	{0.60f, 0.60f, 0.50f, 1.0f},             // Yellow plastic
	{0.4f, 0.4f, 0.4f, 1.0f},                // Black rubber
	{0.04f, 0.7f, 0.7f, 1.0f},               // Cyan rubber
	{0.04f, 0.7f, 0.04f, 1.0f},              // Green rubber
	{0.7f, 0.04f, 0.04f, 1.0f},              // Red rubber
	{0.7f, 0.7f, 0.7f, 1.0f},                // White rubber
	{0.7f, 0.7f, 0.04f, 1.0f}                // Yellow rubber
};

// Shininess values (multiplied by 128 as OpenGL expects)
GLfloat materialShininess[24] = {
	0.6f * 128, 0.1f * 128, 0.3f * 128, 0.088f * 128, 0.6f * 128, 0.1f * 128,
	0.21794872f * 128, 0.2f * 128, 0.6f * 128, 0.1f * 128, 0.4f * 128, 0.4f * 128,
	0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128, 0.25f * 128,
	0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128, 0.078125f * 128
};

//sphere translation vals
GLfloat sphereTranslations[24][3] = {
	{-1.0f,  1.0f, -6.0f}, {-1.0f,  0.6f, -6.0f}, {-1.0f,  0.2f, -6.0f}, {-1.0f, -0.2f, -6.0f},
	{-1.0f, -0.6f, -6.0f}, {-1.0f, -1.0f, -6.0f},

	{-0.33f,  1.0f, -6.0f}, {-0.33f,  0.6f, -6.0f}, {-0.33f,  0.2f, -6.0f}, {-0.33f, -0.2f, -6.0f},
	{-0.33f, -0.6f, -6.0f}, {-0.33f, -1.0f, -6.0f},

	{0.33f,  1.0f, -6.0f}, {0.33f,  0.6f, -6.0f}, {0.33f,  0.2f, -6.0f}, {0.33f, -0.2f, -6.0f},
	{0.33f, -0.6f, -6.0f}, {0.33f, -1.0f, -6.0f},

	{1.0f,  1.0f, -6.0f}, {1.0f,  0.6f, -6.0f}, {1.0f,  0.2f, -6.0f}, {1.0f, -0.2f, -6.0f},
	{1.0f, -0.6f, -6.0f}, {1.0f, -1.0f, -6.0f}
};

GLfloat hk_angleForXRotation = 0.0f;
GLfloat hk_angleForYRotation = 0.0f;
GLfloat hk_angleForZRotation = 0.0f;
GLint hk_keyPressed = -1;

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
	case WM_CHAR:
		switch (wParam)
		{
		case 'Q':
		case 'q': 
			gbEscapeKeyIsPressed = TRUE;
			break;
		case 'F':
		case 'f':
			pv_pfToggle = 1;
			break;
		case 'V':
		case 'v':
			pv_pfToggle = 0;
			break;
		case 'L':
		case 'l':
			if (bLight == FALSE)
			{
				bLight = TRUE;
			}
			else {
				bLight = FALSE;
			}
			break;
		case 'X':
		case 'x':
			hk_keyPressed = 1;
			hk_angleForXRotation = 0.0f;
			break;
		case 'Y':
		case 'y':
			hk_keyPressed = 2;
			hk_angleForYRotation = 0.0f;
			break;
		case 'Z':
		case 'z':
			hk_keyPressed = 3;
			hk_angleForZRotation = 0.0f;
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
	void resize(int, int);
	void uninitialize(void);

	//variable declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex = 0;
	GLenum glewResult;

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

	//initialize glew
	glewResult = glewInit();
	if (glewResult != GLEW_OK) {
		fprintf(gpFile, "glew Init Failed!\n");
		return -6;
	}

	//print opengl info
	printGLInfo();

	//VERTEX SHADER
	// *******************************************
	//GLSL version 4.60 * 100 = 460
	const GLchar* vertexShaderSourceCode_pv =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"in vec3 aNormal;\n" \
		"uniform mat4 uModelMatrix;\n" \
		"uniform mat4 uViewMatrix;\n" \
		"uniform mat4 uProjectionMatrix;\n" \
		"uniform vec3 uLa;\n" \
		"uniform vec3 uLd;\n" \
		"uniform vec3 uLs;\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform vec4 uLightPosition;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_phong_ads_light;\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"vec3 transformedNormal = normalize(normalMatrix*aNormal);\n" \
		"vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n" \
		"vec3 lightDirection;\n" \
		"vec3 ambientLight;\n" \
		"vec3 diffusedLight;\n" \
		"vec3 reflectionVector;\n" \
		"vec3 specularLight;\n" \
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n" \
		"ambientLight = uLa*uKa;\n" \
		"diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), 0.0f);\n" \
		"reflectionVector = reflect(-lightDirection, transformedNormal);\n" \
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), 0.0f), uMaterialShininess);\n" \
		"out_phong_ads_light = out_phong_ads_light + ambientLight + diffusedLight + specularLight;\n" \
		"} else {\n" \
		"out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n" \
		"}\n" \
		"}\n";

	const GLchar* vertexShaderSourceCode_pf =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"in vec3 aNormal;\n" \
		"uniform mat4 uModelMatrix;\n" \
		"uniform mat4 uViewMatrix;\n" \
		"uniform mat4 uProjectionMatrix;\n" \
		"uniform vec4 uLightPosition;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_viewerVector;\n" \
		"out vec3 out_transformedNormal;\n" \
		"out vec3 out_lightDirection;\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"out_transformedNormal = normalMatrix*aNormal;\n" \
		"out_viewerVector = -eyeCoordinates.xyz;\n" \
		"out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n" \
		"}\n" \
		"}\n";

	GLuint vertexShaderObject_pv = glCreateShader(GL_VERTEX_SHADER);
	GLuint vertexShaderObject_pf = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShaderObject_pv, 1, (const GLchar**)&vertexShaderSourceCode_pv, NULL);
	glShaderSource(vertexShaderObject_pf, 1, (const GLchar**)&vertexShaderSourceCode_pf, NULL);

	glCompileShader(vertexShaderObject_pv);
	glCompileShader(vertexShaderObject_pf);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status-pv
	glGetShaderiv(vertexShaderObject_pv, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "pv-Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}
	//get compilation status-pf
	glGetShaderiv(vertexShaderObject_pf, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "pf-Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}
	// *******************************************

	//FRAGMENT SHADER
	// *******************************************
	const GLchar* fragmentShaderSourceCode_pv =
		"#version 460 core\n" \
		"in vec3 out_phong_ads_light;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = vec4(out_phong_ads_light, 1.0f);\n" \
		"}\n";

	const GLchar* fragmentShaderSourceCode_pf =
		"#version 460 core\n" \
		"vec3 phong_ads_light;\n" \
		"in vec3 out_lightDirection;\n" \
		"in vec3 out_transformedNormal;\n" \
		"in vec3 out_viewerVector;\n" \
		"uniform vec3 uLa;\n" \
		"uniform vec3 uLd;\n" \
		"uniform vec3 uLs;\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform int uLKeyPress;\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n" \
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n" \
		"vec3 ambientLight;\n" \
		"vec3 diffusedLight;\n" \
		"vec3 reflectionVector;\n" \
		"vec3 specularLight;\n" \
		"vec3 normalisedLightDirection;\n" \
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"normalisedLightDirection = normalize(out_lightDirection);\n" \
		"ambientLight = uLa*uKa;\n" \
		"diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n" \
		"reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n" \
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n" \
		"phong_ads_light = phong_ads_light + ambientLight + diffusedLight + specularLight;\n" \
		"} else {\n" \
		"phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n" \
		"}\n" \
		"FragColor = vec4(phong_ads_light, 1.0f);\n" \
		"}\n";

	GLuint fragmentShaderObject_pv = glCreateShader(GL_FRAGMENT_SHADER);
	GLuint fragmentShaderObject_pf = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShaderObject_pv, 1, (const GLchar**)&fragmentShaderSourceCode_pv, NULL);
	glShaderSource(fragmentShaderObject_pf, 1, (const GLchar**)&fragmentShaderSourceCode_pf, NULL);

	glCompileShader(fragmentShaderObject_pv);
	glCompileShader(fragmentShaderObject_pf);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;

	glGetShaderiv(fragmentShaderObject_pv, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "pv-Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	glGetShaderiv(fragmentShaderObject_pf, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "pf-Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -10;
	}
	// *******************************************

	//CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	// *******************************************
	//per-vertex
	shaderProgramObject_pv = glCreateProgram();
	glAttachShader(shaderProgramObject_pv, vertexShaderObject_pv);
	glAttachShader(shaderProgramObject_pv, fragmentShaderObject_pv);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject_pv);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(shaderProgramObject_pv, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject_pv, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject_pv, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform = glGetUniformLocation(shaderProgramObject_pv, "uModelMatrix");
	viewMatrixUniform = glGetUniformLocation(shaderProgramObject_pv, "uViewMatrix");
	projectionMatrixUniform = glGetUniformLocation(shaderProgramObject_pv, "uProjectionMatrix");
	laUniform = glGetUniformLocation(shaderProgramObject_pv, "uLa");
	ldUniform = glGetUniformLocation(shaderProgramObject_pv, "uLd");
	lsUniform = glGetUniformLocation(shaderProgramObject_pv, "uLs");
	kaUniform = glGetUniformLocation(shaderProgramObject_pv, "uKa");
	kdUniform = glGetUniformLocation(shaderProgramObject_pv, "uKd");
	ksUniform = glGetUniformLocation(shaderProgramObject_pv, "uKs");
	lightPositionUniform = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition");
	materialShininessUniform = glGetUniformLocation(shaderProgramObject_pv, "uMaterialShininess");
	LKeyPressedUniform = glGetUniformLocation(shaderProgramObject_pv, "uLKeyPress");

	//per-fragment
	shaderProgramObject_pf = glCreateProgram();
	glAttachShader(shaderProgramObject_pf, vertexShaderObject_pf);
	glAttachShader(shaderProgramObject_pf, fragmentShaderObject_pf);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject_pf);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(shaderProgramObject_pf, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject_pf, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject_pf, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	modelMatrixUniform = glGetUniformLocation(shaderProgramObject_pf, "uModelMatrix");
	viewMatrixUniform = glGetUniformLocation(shaderProgramObject_pf, "uViewMatrix");
	projectionMatrixUniform = glGetUniformLocation(shaderProgramObject_pf, "uProjectionMatrix");
	laUniform = glGetUniformLocation(shaderProgramObject_pf, "uLa");
	ldUniform = glGetUniformLocation(shaderProgramObject_pf, "uLd");
	lsUniform = glGetUniformLocation(shaderProgramObject_pf, "uLs");
	kaUniform = glGetUniformLocation(shaderProgramObject_pf, "uKa");
	kdUniform = glGetUniformLocation(shaderProgramObject_pf, "uKd");
	ksUniform = glGetUniformLocation(shaderProgramObject_pf, "uKs");
	lightPositionUniform = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition");
	materialShininessUniform = glGetUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
	LKeyPressedUniform = glGetUniformLocation(shaderProgramObject_pf, "uLKeyPress");

	//provide vertex position, color, normal, texcoord...
	getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
	gNumVertices = getNumberOfSphereVertices();
	gNumElements = getNumberOfSphereElements();

	for (int i = 0; i < 24; i++) {
		//vertex array object for array of vertex attributes
		glGenVertexArrays(1, &vao[i]);
		glBindVertexArray(vao[i]);
		//position
		glGenBuffers(1, &vbo_position[i]);
		glBindBuffer(GL_ARRAY_BUFFER, vbo_position[i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices, GL_STATIC_DRAW);
		glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
		glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		//normals
		glGenBuffers(1, &vbo_normal[i]);
		glBindBuffer(GL_ARRAY_BUFFER, vbo_normal[i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals, GL_STATIC_DRAW);
		glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
		glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		// element vbo
		glGenBuffers(1, &vbo_element[i]);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements), sphere_elements, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		// unbind vao
		glBindVertexArray(0);
	}

	// *******************************************

	//depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.5f, 0.5f, 0.5f, 1.0f);

	//analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);

	//initialization of light
	light.ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light.diffused = vec4(1.0f, 1.0f, 1.0f, 1.0f);
	light.specular = vec4(1.0f, 1.0f, 1.0f, 1.0f);
	light.position = vec4(0.0f, 0.0f, -5.0f, 1.0f);
	return 0;
}

void printGLInfo(void)
{
	//variable declaration
	GLint numExtensions, i;
	 
	//code
	//print opengl information
	fprintf(gpFile, "OPENGL INFORMATION\n");
	fprintf(gpFile, "*******************\n");
	fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(gpFile, "GLSL Version : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	//get number of extensions
	glGetIntegerv(GL_NUM_EXTENSIONS, &numExtensions);
	//print opengl extensions
	for (i = 0; i < numExtensions; i++) {
		fprintf(gpFile, "%s\n", glGetStringi(GL_EXTENSIONS, i));
	}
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

	//perspective projection, glMatrixMode
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
	//code
	//clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//use shader program object
	if (pv_pfToggle == 0) {
		glUseProgram(shaderProgramObject_pv);
	}
	else {
		glUseProgram(shaderProgramObject_pf);
	}

	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();
	mat4 rotationMatrixLight = mat4::identity();

	//light movements
	float lightRadius = 10.0f;

	for (int i = 0; i < 24; i++) {
		//glTranslatef()
		translationMatrix = vmath::translate(
			sphereTranslations[i][0],
			sphereTranslations[i][1],
			sphereTranslations[i][2]
		);
		modelMatrix = translationMatrix;
		modelMatrix = modelMatrix * vmath::scale(0.4f, 0.4f, 0.4f);
		//send this matrix to the shader in uniform
		glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
		glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
		glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

		if (hk_keyPressed == 1)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForXRotation, 1.0f, 0.0f, 0.0f);
			vec4 light1InitialPos = vec4(0.0f, 0.0f, lightRadius, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}
		else if (hk_keyPressed == 2)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForYRotation, 0.0f, 1.0f, 0.0f);
			vec4 light1InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}
		else if (hk_keyPressed == 3)
		{
			rotationMatrixLight = vmath::rotate(hk_angleForZRotation, 0.0f, 0.0f, 1.0f);
			vec4 light1InitialPos = vec4(0.0f, lightRadius, 0.0f, 1.0f);
			vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight);
			light.position[0] = light1FinalPos[0];
			light.position[1] = light1FinalPos[1];
			light.position[2] = light1FinalPos[2];
			light.position[3] = 1.0f;
		}

		if (bLight == TRUE) {
			glUniform3fv(laUniform, 1, light.ambient);
			glUniform3fv(ldUniform, 1, light.diffused);
			glUniform3fv(lsUniform, 1, light.specular);
			glUniform3fv(kaUniform, 1, materialAmbient[i]);
			glUniform3fv(kdUniform, 1, materialDiffused[i]);
			glUniform3fv(ksUniform, 1, materialSpecular[i]);
			glUniform1f(materialShininessUniform, materialShininess[i]);
			glUniform4fv(lightPositionUniform, 1, light.position);
			glUniform1i(LKeyPressedUniform, 1);
		}
		else {
			glUniform1i(LKeyPressedUniform, 0);
		}

		//bind with vao
		glBindVertexArray(vao[i]);
		//draw the vertex arrays
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
		glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
		//unbind with vao
		glBindVertexArray(0);
	}
	//un-use shader program object
	glUseProgram(0);
	//swap the buffers
	SwapBuffers(ghdc);
}

void update(void)
{
	//code
	if (bLight)
	{
		if (hk_keyPressed == 1)
			hk_angleForXRotation += 0.05f;
		else if (hk_keyPressed == 2)
			hk_angleForYRotation += 0.05f;
		else if (hk_keyPressed == 3)
			hk_angleForZRotation += 0.05f;

		if (hk_angleForXRotation >= 360.0f) hk_angleForXRotation -= 360.0f;
		if (hk_angleForYRotation >= 360.0f) hk_angleForYRotation -= 360.0f;
		if (hk_angleForZRotation >= 360.0f) hk_angleForZRotation -= 360.0f;
	}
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
	for (int i = 0; i < 24; i++) {
		//free vbo of element
		if (vbo_element[i]) {
			glDeleteBuffers(1, &vbo_element[i]);
			vbo_element[i] = 0;
		}
		//free vbo of normal
		if (vbo_normal[i]) {
			glDeleteBuffers(1, &vbo_normal[i]);
			vbo_normal[i] = 0;
		}
		//free vbo of position
		if (vbo_position[i]) {
			glDeleteBuffers(1, &vbo_position[i]);
			vbo_position[i] = 0;
		}
		//free vao
		if (vao[i]) {
			glDeleteVertexArrays(1, &vao[i]);
			vao[i] = 0;
		}
	}
	// delete/detach shader objects and delete shader program object
	if (shaderProgramObject_pv) {
		glUseProgram(shaderProgramObject_pv);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_pv, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_pv, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_pv, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_pv);
		shaderProgramObject_pv = 0;
	}
	// delete/detach shader objects and delete shader program object
	if (shaderProgramObject_pf) {
		glUseProgram(shaderProgramObject_pf);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_pf, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_pf, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_pf, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_pf);
		shaderProgramObject_pf = 0;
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

