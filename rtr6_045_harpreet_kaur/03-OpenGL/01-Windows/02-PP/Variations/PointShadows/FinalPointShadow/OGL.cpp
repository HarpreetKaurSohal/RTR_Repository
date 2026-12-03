 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
//opengl related headers
#include<GL/glew.h> //this should be included above gl.h always
#include<gl/GL.h>
#include "vmath.h"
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

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define SHADOW_WIDTH 2048
#define SHADOW_HEIGHT 2048
#define INVALID_UNIFORM_LOCATION 0xFFFFFFFFu

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int initialize(void);
void resize(int, int);
void display(void);
void update(void);
void uninitialize(void);
void printGLInfo(void);
BOOL createAndPrepareFBOForDrawing(GLint, GLint);
GLuint createShaderObject(GLenum, const GLchar*, const char*);
GLuint linkShaderObject(GLuint, GLuint, const char*);
GLuint linkShaderObjectWithGS(GLuint, GLuint, GLuint, const char*);
void renderScene(GLuint, GLuint, GLuint);
void drawCube(void);
void drawGround(void);

// Global variable declarations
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

// Shader programs
GLuint sceneShaderProgramObject = 0;
GLuint depthShaderProgramObject = 0;

// Shadow map FBO
GLuint shadowFBO = 0;
GLuint depthCubemap = 0;

enum
{
	AMC_ATTRIBUTE_POSITION = 0,
	AMC_ATTRIBUTE_NORMAL,
};

// Cube geometry
GLuint vao_cube = 0;
GLuint vbo_position_cube = 0;
GLuint vbo_normal_cube = 0;

// Ground geometry
GLuint vao_ground = 0;
GLuint vbo_position_ground = 0;
GLuint vbo_normal_ground = 0;

// Depth shader uniforms
GLuint depthModelMatrixUniform = 0;
GLuint depthShadowMatricesUniform[6] = {0};
GLuint depthLightPosUniform = 0;
GLuint depthFarPlaneUniform = 0;

// Scene shader uniforms
GLuint sceneModelMatrixUniform = 0;
GLuint sceneViewMatrixUniform = 0;
GLuint sceneProjectionMatrixUniform = 0;
GLuint sceneLightPositionUniform = 0;
GLuint sceneViewPositionUniform = 0;
GLuint sceneDiffuseColorUniform = 0;
GLuint sceneDepthMapUniform = 0;
GLuint sceneLKeyPressedUniform = 0;
GLuint sceneFarPlaneUniform = 0;
GLuint sceneReverseNormalsUniform = 0;
GLuint sceneShadowsEnabledUniform = 0;

mat4 perspectiveProjectionMatrix;

GLint gWindowWidth = WIN_WIDTH;
GLint gWindowHeight = WIN_HEIGHT;

BOOL bLight = TRUE;

GLfloat lightPosition[] = { -1.5f, 1.5f, 1.5f };
GLfloat cameraPosition[] = { 0.0f, 0.8f, 4.2f };

GLfloat far_plane = 25.0f;
GLfloat hk_lightAngle0 = 0.0f;

// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//local function declaration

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

				display();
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
	void toggleFullScreen(void);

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
		fprintf(gpFile, "GetDC Failed!\n");
		return -1;
	}

	//get matching pixel format index using hdc and pfd
	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(gpFile, "ChoosePixelFormat Failed!\n");
		return -2;
	}

	//select the pixel format of found index
	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(gpFile, "SetPixelFormat Failed!\n");
		return -3;
	}

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		fprintf(gpFile, "wglCreateContext Failed!\n");
		return -4;
	}

	//make this rendering context as current context
	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		fprintf(gpFile, "wglMakeCurrent Failed!\n");
		return -5;
	}

	//initialize glew
	glewResult = glewInit();
	if (glewResult != GLEW_OK)
	{
		fprintf(gpFile, "glewInit Failed!\n");
		return -6;
	}

	//print opengl info
	printGLInfo();

	// ---- DEPTH SHADER (Pass 1: render depth cubemap from point light) ----
	const GLchar* depthVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"uniform mat4 uModelMatrix;\n"
		"out vec4 outWorldPosition;\n"
		"void main(void)\n"
		"{\n"
		"    outWorldPosition = uModelMatrix * aPosition;\n"
		"    gl_Position = outWorldPosition;\n"
		"}\n";

	const GLchar* depthGeometryShaderSourceCode =
		"#version 460 core\n"
		"layout (triangles) in;\n"
		"layout (triangle_strip, max_vertices=18) out;\n"
		"uniform mat4 shadowMatrices[6];\n"
		"in vec4 outWorldPosition[];\n"
		"out vec4 FragPos;\n"
		"void main()\n"
		"{\n"
		"    for(int face = 0; face < 6; ++face)\n"
		"    {\n"
		"        gl_Layer = face;\n"
		"        for(int i = 0; i < 3; ++i)\n"
		"        {\n"
		"            FragPos = outWorldPosition[i];\n"
		"            gl_Position = shadowMatrices[face] * FragPos;\n"
		"            EmitVertex();\n"
		"        }\n"
		"        EndPrimitive();\n"
		"    }\n"
		"}\n";

	const GLchar* depthFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec4 FragPos;\n"
		"uniform vec3 lightPos;\n"
		"uniform float far_plane;\n"
		"void main()\n"
		"{\n"
		"    float lightDistance = length(FragPos.xyz - lightPos);\n"
		"    lightDistance = lightDistance / far_plane;\n"
		"    gl_FragDepth = lightDistance;\n"
		"}\n";

	GLuint depthVS = createShaderObject(GL_VERTEX_SHADER, depthVertexShaderSourceCode, "Depth Vertex");
	GLuint depthGS = createShaderObject(GL_GEOMETRY_SHADER, depthGeometryShaderSourceCode, "Depth Geometry");
	GLuint depthFS = createShaderObject(GL_FRAGMENT_SHADER, depthFragmentShaderSourceCode, "Depth Fragment");
	if (!depthVS || !depthGS || !depthFS) return -7;

	depthShaderProgramObject = linkShaderObjectWithGS(depthVS, depthGS, depthFS, "depth");
	if (!depthShaderProgramObject) return -8;

	depthModelMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uModelMatrix");
	depthLightPosUniform = glGetUniformLocation(depthShaderProgramObject, "lightPos");
	depthFarPlaneUniform = glGetUniformLocation(depthShaderProgramObject, "far_plane");
	{
		char uname[64];
		for (int i = 0; i < 6; i++)
		{
			sprintf(uname, "shadowMatrices[%d]", i);
			depthShadowMatricesUniform[i] = glGetUniformLocation(depthShaderProgramObject, uname);
		}
	}

	// ---- SCENE SHADER (Pass 2: lit scene with point shadow sampling) ----
	const GLchar* sceneVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"in vec3 aNormal;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uViewMatrix;\n"
		"uniform mat4 uProjectionMatrix;\n"
		"uniform int uReverseNormals;\n"
		"out vec3 outFragPos;\n"
		"out vec3 outNormal;\n"
		"void main(void)\n"
		"{\n"
		"    vec4 worldPosition = uModelMatrix * aPosition;\n"
		"    outFragPos = worldPosition.xyz;\n"
		"    if(uReverseNormals == 1)\n"
		"        outNormal = transpose(inverse(mat3(uModelMatrix))) * (-1.0 * aNormal);\n"
		"    else\n"
		"        outNormal = transpose(inverse(mat3(uModelMatrix))) * aNormal;\n"
		"    gl_Position = uProjectionMatrix * uViewMatrix * worldPosition;\n"
		"}\n";

	const GLchar* sceneFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec3 outFragPos;\n"
		"in vec3 outNormal;\n"
		"uniform vec3 uLightPosition;\n"
		"uniform vec3 uViewPosition;\n"
		"uniform vec3 uDiffuseColor;\n"
		"uniform samplerCube uDepthMap;\n"
		"uniform int uLKeyPress;\n"
		"uniform float uFarPlane;\n"
		"uniform int uShadowsEnabled;\n"
		"out vec4 FragColor;\n"
		"vec3 gridSamplingDisk[20] = vec3[](\n"
		"   vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1),\n"
		"   vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),\n"
		"   vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),\n"
		"   vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),\n"
		"   vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 1, -1)\n"
		");\n"
		"float ShadowCalculation(vec3 fragPos, vec3 normal, vec3 lightDirection)\n"
		"{\n"
		"    vec3 fragToLight = fragPos - uLightPosition;\n"
		"    float currentDepth = length(fragToLight);\n"
		"    if(currentDepth >= uFarPlane)\n"
		"        return 0.0;\n"
		"    float shadow = 0.0;\n"
		"    float ndotl = max(dot(normal, lightDirection), 0.0);\n"
		"    float bias = max(0.03 * (1.0 - ndotl), 0.006);\n"
		"    int samples = 20;\n"
		"    float viewDistance = length(uViewPosition - fragPos);\n"
		"    float diskRadius = (0.5 + (viewDistance / uFarPlane)) / 75.0;\n"
		"    for(int i = 0; i < samples; ++i)\n"
		"    {\n"
		"        float closestDepth = texture(uDepthMap, fragToLight + gridSamplingDisk[i] * diskRadius).r;\n"
		"        if(closestDepth <= 0.0001)\n"
		"            continue;\n"
		"        closestDepth *= uFarPlane;\n"
		"        if(currentDepth - bias > closestDepth)\n"
		"            shadow += 1.0;\n"
		"    }\n"
		"    shadow /= float(samples);\n"
		"    return shadow;\n"
		"}\n"
		"void main(void)\n"
		"{\n"
		"    vec3 baseColor = uDiffuseColor;\n"
		"    vec3 lightColor = vec3(1.0);\n"
		"    if (uLKeyPress == 0)\n"
		"    {\n"
		"        FragColor = vec4(baseColor, 1.0);\n"
		"        return;\n"
		"    }\n"
		"    vec3 normal = normalize(outNormal);\n"
		"    vec3 lightDirection = normalize(uLightPosition - outFragPos);\n"
		"    vec3 viewDirection = normalize(uViewPosition - outFragPos);\n"
		"    float diff = max(dot(lightDirection, normal), 0.0);\n"
		"    vec3 diffuse = diff * lightColor;\n"
		"    vec3 halfwayDir = normalize(lightDirection + viewDirection);\n"
		"    float spec = pow(max(dot(normal, halfwayDir), 0.0), 64.0);\n"
		"    vec3 specular = spec * lightColor;\n"
		"    float shadow = (uShadowsEnabled == 1) ? ShadowCalculation(outFragPos, normal, lightDirection) : 0.0;\n"
		"    vec3 ambient = vec3(0.28);\n"
		"    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * baseColor;\n"
		"    lighting = max(lighting, baseColor * 0.18);\n"
		"    FragColor = vec4(lighting, 1.0);\n"
		"}\n";

	GLuint sceneVS = createShaderObject(GL_VERTEX_SHADER, sceneVertexShaderSourceCode, "Scene Vertex");
	GLuint sceneFS = createShaderObject(GL_FRAGMENT_SHADER, sceneFragmentShaderSourceCode, "Scene Fragment");
	if (!sceneVS || !sceneFS) return -9;

	sceneShaderProgramObject = linkShaderObject(sceneVS, sceneFS, "scene");
	if (!sceneShaderProgramObject) return -10;

	sceneModelMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uModelMatrix");
	sceneViewMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewMatrix");
	sceneProjectionMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uProjectionMatrix");
	sceneLightPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightPosition");
	sceneViewPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewPosition");
	sceneDiffuseColorUniform = glGetUniformLocation(sceneShaderProgramObject, "uDiffuseColor");
	sceneDepthMapUniform = glGetUniformLocation(sceneShaderProgramObject, "uDepthMap");
	sceneLKeyPressedUniform = glGetUniformLocation(sceneShaderProgramObject, "uLKeyPress");
	sceneFarPlaneUniform = glGetUniformLocation(sceneShaderProgramObject, "uFarPlane");
	sceneReverseNormalsUniform = glGetUniformLocation(sceneShaderProgramObject, "uReverseNormals");
	sceneShadowsEnabledUniform = glGetUniformLocation(sceneShaderProgramObject, "uShadowsEnabled");

	// ---- CUBE GEOMETRY ----
	const GLfloat cube_position[] =
	{
		 1.0f,  1.0f,  1.0f, -1.0f,  1.0f,  1.0f, -1.0f, -1.0f,  1.0f,  1.0f, -1.0f,  1.0f,
		 1.0f,  1.0f, -1.0f,  1.0f,  1.0f,  1.0f,  1.0f, -1.0f,  1.0f,  1.0f, -1.0f, -1.0f,
		 1.0f,  1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f,
		-1.0f,  1.0f,  1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f,
		 1.0f,  1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,
		 1.0f, -1.0f,  1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f
	};
	const GLfloat cube_normal[] =
	{
		 0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
		 1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,
		 0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,
		-1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
		 0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,
		 0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f
	};

	const GLfloat ground_position[] =
	{
		-25.0f, -1.0f, -25.0f,  -25.0f, -1.0f,  25.0f,   25.0f, -1.0f,  25.0f,
		-25.0f, -1.0f, -25.0f,   25.0f, -1.0f,  25.0f,   25.0f, -1.0f, -25.0f
	};
	const GLfloat ground_normal[] =
	{
		0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f
	};

	// Cube VAO
	glGenVertexArrays(1, &vao_cube);
	glBindVertexArray(vao_cube);
	glGenBuffers(1, &vbo_position_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glGenBuffers(1, &vbo_normal_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_normal), cube_normal, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// Ground VAO
	glGenVertexArrays(1, &vao_ground);
	glBindVertexArray(vao_ground);
	glGenBuffers(1, &vbo_position_ground);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_ground);
	glBufferData(GL_ARRAY_BUFFER, sizeof(ground_position), ground_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glGenBuffers(1, &vbo_normal_ground);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_ground);
	glBufferData(GL_ARRAY_BUFFER, sizeof(ground_normal), ground_normal, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

	perspectiveProjectionMatrix = mat4::identity();
	resize(WIN_WIDTH, WIN_HEIGHT);

	if (createAndPrepareFBOForDrawing(SHADOW_WIDTH, SHADOW_HEIGHT) == FALSE)
	{
		fprintf(gpFile, "createAndPrepareFBOForDrawing() failed!\n");
		return -13;
	}

	return 0;
}

GLuint linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type)
{
	GLuint shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, fragmentShaderObject);
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program for %s link log = %s\n", type, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		glDeleteProgram(shaderProgramObject);
		return 0;
	}

	glDeleteShader(vertexShaderObject);
	glDeleteShader(fragmentShaderObject);
	return shaderProgramObject;
}

GLuint linkShaderObjectWithGS(GLuint vertexShaderObject, GLuint geometryShaderObject, GLuint fragmentShaderObject, const char* type)
{
	GLuint shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, geometryShaderObject);
	glAttachShader(shaderProgramObject, fragmentShaderObject);
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(shaderProgramObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program for %s link log = %s\n", type, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		glDeleteProgram(shaderProgramObject);
		return 0;
	}

	glDeleteShader(vertexShaderObject);
	glDeleteShader(geometryShaderObject);
	glDeleteShader(fragmentShaderObject);
	return shaderProgramObject;
}

GLuint createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char* type)
{
	GLuint shaderObject = glCreateShader(shaderType);
	glShaderSource(shaderObject, 1, (const GLchar**)&sourceCode, NULL);
	glCompileShader(shaderObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(shaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "%s Shader compilation log = %s\n", type, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		glDeleteShader(shaderObject);
		return 0;
	}

	return shaderObject;
}

BOOL createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight)
{
	GLint maxTextureSize = 0;


	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
	if (textureWidth > maxTextureSize || textureHeight > maxTextureSize)
	{
		fprintf(gpFile, "Shadow texture size exceeds GL_MAX_TEXTURE_SIZE!\n");
		return FALSE;
	}

	glGenFramebuffers(1, &shadowFBO);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);

	glGenTextures(1, &depthCubemap);
	glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubemap);
	for (GLuint i = 0; i < 6; ++i)
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT32F,
			textureWidth, textureHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthCubemap, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		fprintf(gpFile, "Shadow framebuffer is incomplete!\n");
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		return FALSE;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	return TRUE;
}



void printGLInfo(void)
{
	GLint numExtensions, i;
	fprintf(gpFile, "OPENGL INFORMATION\n");
	fprintf(gpFile, "*******************\n");
	fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
	fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
	fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
	fprintf(gpFile, "GLSL Version : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	glGetIntegerv(GL_NUM_EXTENSIONS, &numExtensions);
	for (i = 0; i < numExtensions; i++) {
		fprintf(gpFile, "%s\n", glGetStringi(GL_EXTENSIONS, i));
	}
	fprintf(gpFile, "*******************\n");
}

void resize(int width, int height)
{
	if (height <= 0)
		height = 1;
	gWindowWidth = width;
	gWindowHeight = height;
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void drawCube(void)
{
	glBindVertexArray(vao_cube);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
	glBindVertexArray(0);
}

void drawGround(void)
{
	glBindVertexArray(vao_ground);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);
}

void renderScene(GLuint shaderProgram, GLuint modelUniform, GLuint diffuseUniform)
{
	mat4 modelMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();
	mat4 scaleMatrix = mat4::identity();

	// Room cube rendered from inside so shadows appear on walls, floor, and ceiling.
	scaleMatrix = vmath::scale(5.0f, 5.0f, 5.0f);
	modelMatrix = translationMatrix * scaleMatrix;
	glUniformMatrix4fv(modelUniform, 1, GL_FALSE, modelMatrix);
	glDisable(GL_CULL_FACE);
	if (diffuseUniform != INVALID_UNIFORM_LOCATION)
	{
		glUniform1i(sceneShadowsEnabledUniform, 1);
		glUniform1i(sceneReverseNormalsUniform, 1);
		glUniform3f(diffuseUniform, 0.72f, 0.72f, 0.72f);
	}
	drawCube();
	if (diffuseUniform != INVALID_UNIFORM_LOCATION)
	{
		glUniform1i(sceneReverseNormalsUniform, 0);
	}
	glEnable(GL_CULL_FACE);

	// Main cube inside the room, moved away from the light so it casts onto walls/floor.
	// translationMatrix = vmath::translate(0.0f, -1.2f, 0.0f);
	// scaleMatrix = vmath::scale(0.9f, 0.9f, 0.9f);
	// modelMatrix = translationMatrix * vmath::rotate(35.0f, 0.0f, 1.0f, 0.0f) * scaleMatrix;
	// glUniformMatrix4fv(modelUniform, 1, GL_FALSE, modelMatrix);
	// if (diffuseUniform != INVALID_UNIFORM_LOCATION)
	// {
	// 	glUniform1i(sceneShadowsEnabledUniform, 0);
	// 	glUniform1i(sceneReverseNormalsUniform, 0);
	// 	glUniform3f(diffuseUniform, 0.85f, 0.35f, 0.35f);
	// }
	// drawCube();

	// Small secondary cube helps the room shadow read more clearly.
	translationMatrix = vmath::translate(1.6f, -0.6f, -1.4f);
	scaleMatrix = vmath::scale(0.55f, 0.55f, 0.55f);
	modelMatrix = translationMatrix * vmath::rotate(-20.0f, 1.0f, 0.0f, 1.0f) * scaleMatrix;
	glUniformMatrix4fv(modelUniform, 1, GL_FALSE, modelMatrix);
	if (diffuseUniform != INVALID_UNIFORM_LOCATION)
	{
		glUniform1i(sceneShadowsEnabledUniform, 0);
		glUniform1i(sceneReverseNormalsUniform, 0);
		glUniform3f(diffuseUniform, 0.35f, 0.55f, 0.85f);
	}
	drawCube();
}

void display(void)
{
	lightPosition[0] = -1.5f;
	lightPosition[1] = 1.5f;
	lightPosition[2] = 1.5f + (float)(sin(GetTickCount64() * 0.001 * 0.35) * 0.75f);

	vec3 lightPos = vec3(lightPosition[0], lightPosition[1], lightPosition[2]);

	// Camera view matrix
	mat4 viewMatrix = vmath::lookat(
		vec3(cameraPosition[0], cameraPosition[1], cameraPosition[2]),
		vec3(0.0f, -0.6f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f));

	glClearColor(0.12f, 0.12f, 0.16f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// === Create 6 shadow cubemap view-projection matrices ===
	float near_plane = 1.0f;
	mat4 shadowProj = vmath::perspective(90.0f, (float)SHADOW_WIDTH / (float)SHADOW_HEIGHT, near_plane, far_plane);
	mat4 shadowTransforms[6];
	shadowTransforms[0] = shadowProj * vmath::lookat(lightPos, lightPos + vec3( 1.0f, 0.0f, 0.0f), vec3(0.0f,-1.0f, 0.0f));
	shadowTransforms[1] = shadowProj * vmath::lookat(lightPos, lightPos + vec3(-1.0f, 0.0f, 0.0f), vec3(0.0f,-1.0f, 0.0f));
	shadowTransforms[2] = shadowProj * vmath::lookat(lightPos, lightPos + vec3( 0.0f, 1.0f, 0.0f), vec3(0.0f, 0.0f, 1.0f));
	shadowTransforms[3] = shadowProj * vmath::lookat(lightPos, lightPos + vec3( 0.0f,-1.0f, 0.0f), vec3(0.0f, 0.0f,-1.0f));
	shadowTransforms[4] = shadowProj * vmath::lookat(lightPos, lightPos + vec3( 0.0f, 0.0f, 1.0f), vec3(0.0f,-1.0f, 0.0f));
	shadowTransforms[5] = shadowProj * vmath::lookat(lightPos, lightPos + vec3( 0.0f, 0.0f,-1.0f), vec3(0.0f,-1.0f, 0.0f));

	// === PASS 1: Render scene to depth cubemap ===
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(2.0f, 4.0f);
	glUseProgram(depthShaderProgramObject);
	for (unsigned int i = 0; i < 6; ++i)
		glUniformMatrix4fv(depthShadowMatricesUniform[i], 1, GL_FALSE, shadowTransforms[i]);
	glUniform1f(depthFarPlaneUniform, far_plane);
	glUniform3f(depthLightPosUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	renderScene(depthShaderProgramObject, depthModelMatrixUniform, INVALID_UNIFORM_LOCATION);
	glUseProgram(0);
	glDisable(GL_POLYGON_OFFSET_FILL);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// === PASS 2: Render lit scene with point shadow sampling ===
	glViewport(0, 0, gWindowWidth, gWindowHeight);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(sceneShaderProgramObject);
	glUniformMatrix4fv(sceneViewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(sceneProjectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);
	glUniform3f(sceneLightPositionUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	glUniform3f(sceneViewPositionUniform, cameraPosition[0], cameraPosition[1], cameraPosition[2]);
	glUniform1i(sceneLKeyPressedUniform, (bLight == TRUE) ? 1 : 0);
	glUniform1f(sceneFarPlaneUniform, far_plane);
	glUniform1i(sceneShadowsEnabledUniform, 0);
	glActiveTexture(GL_TEXTURE0);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubemap);
	glUniform1i(sceneDepthMapUniform, 1);
	renderScene(sceneShaderProgramObject, sceneModelMatrixUniform, sceneDiffuseColorUniform);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	glUseProgram(0);

	SwapBuffers(ghdc);
}

void update(void)
{
	hk_lightAngle0 = hk_lightAngle0 + 0.05f;
	if (hk_lightAngle0 >= 360.0f)
	{
		hk_lightAngle0 = hk_lightAngle0 - 360.0f;
	}
}

void uninitialize(void)
{
	void toggleFullScreen(void);

	if (gbFullScreen == TRUE)
	{
		toggleFullScreen();
		gbFullScreen = FALSE;
	}

	if (depthCubemap)
	{
		glDeleteTextures(1, &depthCubemap);
		depthCubemap = 0;
	}

	if (shadowFBO)
	{
		glDeleteFramebuffers(1, &shadowFBO);
		shadowFBO = 0;
	}

	if (vbo_normal_ground)
	{
		glDeleteBuffers(1, &vbo_normal_ground);
		vbo_normal_ground = 0;
	}

	if (vbo_position_ground)
	{
		glDeleteBuffers(1, &vbo_position_ground);
		vbo_position_ground = 0;
	}

	if (vao_ground)
	{
		glDeleteVertexArrays(1, &vao_ground);
		vao_ground = 0;
	}

	if (vbo_normal_cube)
	{
		glDeleteBuffers(1, &vbo_normal_cube);
		vbo_normal_cube = 0;
	}

	if (vbo_position_cube)
	{
		glDeleteBuffers(1, &vbo_position_cube);
		vbo_position_cube = 0;
	}

	if (vao_cube)
	{
		glDeleteVertexArrays(1, &vao_cube);
		vao_cube = 0;
	}

	if (sceneShaderProgramObject)
	{
		glDeleteProgram(sceneShaderProgramObject);
		sceneShaderProgramObject = 0;
	}

	if (depthShaderProgramObject)
	{
		glDeleteProgram(depthShaderProgramObject);
		depthShaderProgramObject = 0;
	}

	if (wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}

	if (ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}

	if (ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}

	if (ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}

	if (gpFile)
	{
		fprintf(gpFile, "Program terminated successfully!");
		fclose(gpFile);
		gpFile = NULL;
	}
}
