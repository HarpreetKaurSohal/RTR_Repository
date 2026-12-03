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

GLuint vao = 0;
GLuint vbo_position = 0;
GLuint vbo_normal = 0;
GLuint vbo_element = 0;

GLuint modelMatrixUniform = 0;
GLuint viewMatrixUniform = 0;
GLuint projectionMatrixUniform = 0;

mat4 perspectiveProjectionMatrix;

//light variables
GLuint laUniform[3];
GLuint ldUniform[3];
GLuint lsUniform[3];
GLuint kaUniform = 0;
GLuint kdUniform = 0;
GLuint ksUniform = 0;
GLuint materialShininessUniform = 0;
GLuint lightPositionUniform[3];
GLuint LKeyPressedUniform = 0;

BOOL bLight = FALSE;
GLuint pv_pfToggle = 0;

struct Light {
	vec4 ambient;
	vec4 diffused;
	vec4 specular;
	vec4 position;
};
struct Light light[3];

GLfloat materialAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat materialDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialShininess = 50.0f;

GLfloat hk_lightAngle0 = 0.0f;
GLfloat hk_lightAngle1 = 0.0f;
GLfloat hk_lightAngle2 = 0.0f;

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
		"uniform vec3 uLa[3];\n" \
		"uniform vec3 uLd[3];\n" \
		"uniform vec3 uLs[3];\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform vec4 uLightPosition[3];\n" \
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
		"vec3 lightDirection[3];\n" \
		"vec3 ambientLight[3];\n" \
		"vec3 diffusedLight[3];\n" \
		"vec3 reflectionVector[3];\n" \
		"vec3 specularLight[3];\n" \
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"lightDirection[i] = normalize(vec3(uLightPosition[i] - eyeCoordinates));\n" \
		"ambientLight[i] = uLa[i]*uKa;\n" \
		"diffusedLight[i] = uLd[i]*uKd*max(dot(lightDirection[i], transformedNormal), 0.0f);\n" \
		"reflectionVector[i] = reflect(-lightDirection[i], transformedNormal);\n" \
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], viewerVector), 0.0f), uMaterialShininess);\n" \
		"out_phong_ads_light = out_phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n" \
		"}\n" \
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
		"uniform vec4 uLightPosition[3];\n" \
		"uniform int uLKeyPress;\n" \
		"out vec3 out_viewerVector;\n" \
		"out vec3 out_transformedNormal;\n" \
		"out vec3 out_lightDirection[3];\n" \
		"void main(void) {\n" \
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n" \
		"if(uLKeyPress == 1)\n" \
		"{\n" \
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n" \
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n" \
		"out_transformedNormal = normalMatrix*aNormal;\n" \
		"out_viewerVector = -eyeCoordinates.xyz;\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"out_lightDirection[i] = vec3(uLightPosition[i] - eyeCoordinates);\n" \
		"}\n" \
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
		"in vec3 out_lightDirection[3];\n" \
		"in vec3 out_transformedNormal;\n" \
		"in vec3 out_viewerVector;\n" \
		"uniform vec3 uLa[3];\n" \
		"uniform vec3 uLd[3];\n" \
		"uniform vec3 uLs[3];\n" \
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
		"vec3 ambientLight[3];\n" \
		"vec3 diffusedLight[3];\n" \
		"vec3 reflectionVector[3];\n" \
		"vec3 specularLight[3];\n" \
		"vec3 normalisedLightDirection[3];\n" \
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n" \
		"for(int i = 0; i < 3; i++) {\n" \
		"normalisedLightDirection[i] = normalize(out_lightDirection[i]);\n" \
		"ambientLight[i] = uLa[i]*uKa;\n" \
		"diffusedLight[i] = uLd[i]*uKd*max(dot(normalisedLightDirection[i], normalisedTransformedNormals), 0.0f);\n" \
		"reflectionVector[i] = reflect(-normalisedLightDirection[i], normalisedTransformedNormals);\n" \
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], normalisedViewerVector), 0.0f), uMaterialShininess);\n" \
		"phong_ads_light = phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n" \
		"}\n" \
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
	laUniform[0] = glGetUniformLocation(shaderProgramObject_pv, "uLa[0]");
	ldUniform[0] = glGetUniformLocation(shaderProgramObject_pv, "uLd[0]");
	lsUniform[0] = glGetUniformLocation(shaderProgramObject_pv, "uLs[0]");
	laUniform[1] = glGetUniformLocation(shaderProgramObject_pv, "uLa[1]");
	ldUniform[1] = glGetUniformLocation(shaderProgramObject_pv, "uLd[1]");
	lsUniform[1] = glGetUniformLocation(shaderProgramObject_pv, "uLs[1]");
	laUniform[2] = glGetUniformLocation(shaderProgramObject_pv, "uLa[2]");
	ldUniform[2] = glGetUniformLocation(shaderProgramObject_pv, "uLd[2]");
	lsUniform[2] = glGetUniformLocation(shaderProgramObject_pv, "uLs[2]");
	kaUniform = glGetUniformLocation(shaderProgramObject_pv, "uKa");
	kdUniform = glGetUniformLocation(shaderProgramObject_pv, "uKd");
	ksUniform = glGetUniformLocation(shaderProgramObject_pv, "uKs");
	lightPositionUniform[0] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[0]");
	lightPositionUniform[1] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[1]");
	lightPositionUniform[2] = glGetUniformLocation(shaderProgramObject_pv, "uLightPosition[2]");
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
	laUniform[0] = glGetUniformLocation(shaderProgramObject_pf, "uLa[0]");
	ldUniform[0] = glGetUniformLocation(shaderProgramObject_pf, "uLd[0]");
	lsUniform[0] = glGetUniformLocation(shaderProgramObject_pf, "uLs[0]");
	laUniform[1] = glGetUniformLocation(shaderProgramObject_pf, "uLa[1]");
	ldUniform[1] = glGetUniformLocation(shaderProgramObject_pf, "uLd[1]");
	lsUniform[1] = glGetUniformLocation(shaderProgramObject_pf, "uLs[1]");
	laUniform[2] = glGetUniformLocation(shaderProgramObject_pf, "uLa[2]");
	ldUniform[2] = glGetUniformLocation(shaderProgramObject_pf, "uLd[2]");
	lsUniform[2] = glGetUniformLocation(shaderProgramObject_pf, "uLs[2]");
	kaUniform = glGetUniformLocation(shaderProgramObject_pf, "uKa");
	kdUniform = glGetUniformLocation(shaderProgramObject_pf, "uKd");
	ksUniform = glGetUniformLocation(shaderProgramObject_pf, "uKs");
	lightPositionUniform[0] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[0]");
	lightPositionUniform[1] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[1]");
	lightPositionUniform[2] = glGetUniformLocation(shaderProgramObject_pf, "uLightPosition[2]");
	materialShininessUniform = glGetUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
	LKeyPressedUniform = glGetUniformLocation(shaderProgramObject_pf, "uLKeyPress");

	//provide vertex position, color, normal, texcoord...
	getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
	gNumVertices = getNumberOfSphereVertices();
	gNumElements = getNumberOfSphereElements();

	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	//position
	glGenBuffers(1, &vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//normals
	glGenBuffers(1, &vbo_normal);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_normal);
	glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	// element vbo
	glGenBuffers(1, &vbo_element);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements), sphere_elements, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	// unbind vao
	glBindVertexArray(0);

	// *******************************************

	//depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	//analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);

	//initialization of three lights
	light[0].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[0].diffused = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	light[0].specular = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	light[0].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[1].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[1].diffused = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	light[1].specular = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	light[1].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[2].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
	light[2].diffused = vec4(0.0f, 0.0f, 1.0f, 1.0f);
	light[2].specular = vec4(0.0f, 0.0f, 1.0f, 1.0f);
	light[2].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);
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

	//glTranslatef()
	translationMatrix = vmath::translate(0.0f, 0.0f, -3.0f);
	modelMatrix = translationMatrix;
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

	//light movements
	float lightRadius = 5.0f; 

	mat4 rotationMatrixLight1 = mat4::identity();
	mat4 rotationMatrixLight2 = mat4::identity();
	mat4 rotationMatrixLight3 = mat4::identity();

	rotationMatrixLight1 = vmath::rotate(hk_lightAngle0, 1.0f, 0.0f, 0.0f);
	vec4 light1InitialPos = vec4(0.0f, 0.0f, lightRadius, 1.0f);
	vec4 light1FinalPos = vec4(light1InitialPos * rotationMatrixLight1);
	light[0].position[0] = light1FinalPos[0];
	light[0].position[1] = light1FinalPos[1];
	light[0].position[2] = light1FinalPos[2];
	light[0].position[3] = 1.0f; 

	rotationMatrixLight2 = vmath::rotate(hk_lightAngle1, 0.0f, 1.0f, 0.0f);
	vec4 light2InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
	vec4 light2FinalPos = vec4(light2InitialPos * rotationMatrixLight2);
	light[1].position[0] = light2FinalPos[0];
	light[1].position[1] = light2FinalPos[1];
	light[1].position[2] = light2FinalPos[2];
	light[1].position[3] = 1.0f; 

	rotationMatrixLight3 = vmath::rotate(hk_lightAngle2, 0.0f, 0.0f, 1.0f);
	vec4 light3InitialPos = vec4(lightRadius, 0.0f, 0.0f, 1.0f);
	vec4 light3FinalPos = vec4(light3InitialPos * rotationMatrixLight3);
	light[2].position[0] = light3FinalPos[0];
	light[2].position[1] = light3FinalPos[1];
	light[2].position[2] = light3FinalPos[2];
	light[2].position[3] = 1.0f; 

	if (bLight == TRUE) {
		glUniform3fv(laUniform[0], 1, light[0].ambient);
		glUniform3fv(ldUniform[0], 1, light[0].diffused);
		glUniform3fv(lsUniform[0], 1, light[0].specular);
		glUniform3fv(laUniform[1], 1, light[1].ambient);
		glUniform3fv(ldUniform[1], 1, light[1].diffused);
		glUniform3fv(lsUniform[1], 1, light[1].specular);
		glUniform3fv(laUniform[2], 1, light[2].ambient);
		glUniform3fv(ldUniform[2], 1, light[2].diffused);
		glUniform3fv(lsUniform[2], 1, light[2].specular);
		glUniform3fv(kaUniform, 1, materialAmbient);
		glUniform3fv(kdUniform, 1, materialDiffused);
		glUniform3fv(ksUniform, 1, materialSpecular);
		glUniform1f(materialShininessUniform, materialShininess);
		glUniform4fv(lightPositionUniform[0], 1, light[0].position);
		glUniform4fv(lightPositionUniform[1], 1, light[1].position);
		glUniform4fv(lightPositionUniform[2], 1, light[2].position);
		glUniform1i(LKeyPressedUniform, 1);
	}
	else {
		glUniform1i(LKeyPressedUniform, 0);
	}

	//bind with vao
	glBindVertexArray(vao);
	//draw the vertex arrays
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
	glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
	//unbind with vao
	glBindVertexArray(0);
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
		//update red light position
		hk_lightAngle0 = hk_lightAngle0 + 0.05f;
		if (hk_lightAngle0 >= 360.0f) hk_lightAngle0 -= 360.0f;

		//update green light position
		hk_lightAngle1 = hk_lightAngle1 + 0.05f;
		if (hk_lightAngle1 >= 360.0f) hk_lightAngle1 -= 360.0f;

		//update blue light position
		hk_lightAngle2 = hk_lightAngle2 + 0.05f;
		if (hk_lightAngle2 >= 360.0f) hk_lightAngle2 -= 360.0f;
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
	//free vbo of element
	if (vbo_element) {
		glDeleteBuffers(1, &vbo_element);
		vbo_element = 0;
	}
	//free vbo of normal
	if (vbo_normal) {
		glDeleteBuffers(1, &vbo_normal);
		vbo_normal = 0;
	}
	//free vbo of position
	if (vbo_position) {
		glDeleteBuffers(1, &vbo_position);
		vbo_position = 0;
	}
	//free vao
	if (vao) {
		glDeleteVertexArrays(1, &vao);
		vao = 0;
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

