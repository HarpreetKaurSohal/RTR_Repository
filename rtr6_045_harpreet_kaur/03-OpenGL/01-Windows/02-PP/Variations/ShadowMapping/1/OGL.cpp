// win32 headers
#include <windows.h>
// other headers
#include <stdio.h>
#include <stdlib.h>
// opengl related headers
#include <GL/glew.h> // this should be included above gl.h always
#include <gl/GL.h>
#include "vmath.h"
using namespace vmath;
// icon header
#include "OGL.h"

// opengl related libraries
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "opengl32.lib")

// macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define SHADOW_WIDTH 1024
#define SHADOW_HEIGHT 1024

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int initialize(void);
void resize(int, int);
void display(void);
void update(void);
void uninitialize(void);
void printGLInfo(void);
BOOL createAndPrepareFBOForDrawing(GLint, GLint);
GLuint compileShader(GLenum, const GLchar*, const char*);
GLuint linkShaderProgram(GLuint, GLuint, const char*);
void renderScene(GLuint, GLuint, GLuint);
void drawCube(void);
void drawGround(void);

// Global variable declarations
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

char gszLogFileName[] = "Log.txt";
FILE* gpFile = NULL;

BOOL gbActiveWindow = FALSE;
BOOL gbEscapeKeyIsPressed = FALSE;

HDC ghdc = NULL;
HGLRC ghrc = NULL;

// Shader objects for the final scene pass.
GLuint sceneShaderProgramObject = 0;
// Shader objects for the depth-only shadow-map pass.
GLuint depthShaderProgramObject = 0;

// Shadow map framebuffer objects.
GLuint shadowFBO = 0;
GLuint shadowDepthTexture = 0;

enum
{
	AMC_ATTRIBUTE_POSITION = 0,
	AMC_ATTRIBUTE_NORMAL
};

// Cube geometry.
GLuint vao_cube = 0;
GLuint vbo_position_cube = 0;
GLuint vbo_normal_cube = 0;

// Ground geometry that receives the visible shadow.
GLuint vao_ground = 0;
GLuint vbo_position_ground = 0;
GLuint vbo_normal_ground = 0;

// Uniforms for the lit scene pass.
GLuint sceneModelMatrixUniform = 0;
GLuint sceneViewMatrixUniform = 0;
GLuint sceneProjectionMatrixUniform = 0;
GLuint sceneLightSpaceMatrixUniform = 0;
GLuint sceneLightPositionUniform = 0;
GLuint sceneViewPositionUniform = 0;
GLuint sceneDiffuseColorUniform = 0;
GLuint sceneShadowMapUniform = 0;
GLuint sceneLKeyPressedUniform = 0;
GLuint sceneApplyShadowUniform = 0;

// Uniforms for the depth-only pass.
GLuint depthModelMatrixUniform = 0;
GLuint depthLightSpaceMatrixUniform = 0;

// Projection for the camera view rendered to the window.
mat4 perspectiveProjectionMatrix;

// Store the current window size so we can restore the viewport after the shadow pass.
GLint gWindowWidth = WIN_WIDTH;
GLint gWindowHeight = WIN_HEIGHT;

BOOL bAnimate = FALSE;
BOOL bLight = TRUE;

// The light is positioned high and to the side so the shadow is easy to see on the plane.
GLfloat lightPosition[] = { -2.0f, 4.0f, -1.0f };

// The camera position is reused for view matrix creation and for spec-free lighting calculations.
GLfloat cameraPosition[] = { 0.0f, 5.0f, 10.0f };

// Animate the cube slightly so we can confirm the depth map updates every frame.
GLfloat cubeAngle = 0.0f;

// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045");
	BOOL bDone = FALSE;
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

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

	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc;
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

	RegisterClassEx(&wndclass);

	hwnd = CreateWindowEx(
		WS_EX_APPWINDOW,
		szAppName,
		TEXT("Harpreet Kaur"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
		(screenWidth - WIN_WIDTH) / 2,
		(screenHeight - WIN_HEIGHT) / 2,
		WIN_WIDTH,
		WIN_HEIGHT,
		NULL,
		NULL,
		hInstance,
		NULL);

	if (hwnd == NULL)
	{
		fprintf(gpFile, "CreateWindowEx() failed!\n");
		exit(0);
	}

	ghwnd = hwnd;

	ShowWindow(hwnd, iCmdShow);
	UpdateWindow(hwnd);

	int result = initialize();
	if (result != 0)
	{
		fprintf(gpFile, "initialize() failed!\n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
		fprintf(gpFile, "initialize() successful!\n");
	}

	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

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

				if (bAnimate == TRUE)
				{
					update();
				}
			}
		}
	}

	uninitialize();
	return ((int)msg.wParam);
}

//callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	void toggleFullScreen(void);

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
		return 0;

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
			bLight = (bLight == FALSE) ? TRUE : FALSE;
			break;

		case 'A':
		case 'a':
			bAnimate = (bAnimate == FALSE) ? TRUE : FALSE;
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

	return DefWindowProc(hwnd, iMsg, wParam, lParam);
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

			if (GetWindowPlacement(ghwnd, &wpPrev) &&
				GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(
					ghwnd,
					HWND_TOP,
					mi.rcMonitor.left,
					mi.rcMonitor.top,
					mi.rcMonitor.right - mi.rcMonitor.left,
					mi.rcMonitor.bottom - mi.rcMonitor.top,
					SWP_NOZORDER | SWP_FRAMECHANGED);
				ShowCursor(FALSE);
			}
		}
	}
	else
	{
		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPos(
			ghwnd,
			HWND_TOP,
			0,
			0,
			0,
			0,
			SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
	}
}

int initialize(void)
{
	void uninitialize(void);

	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex = 0;
	GLenum glewResult;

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
	pfd.cDepthBits = 32;

	ghdc = GetDC(ghwnd);
	if (ghdc == NULL)
	{
		fprintf(gpFile, "GetDC() failed!\n");
		return -1;
	}

	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	if (iPixelFormatIndex == 0)
	{
		fprintf(gpFile, "ChoosePixelFormat() failed!\n");
		return -2;
	}

	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		fprintf(gpFile, "SetPixelFormat() failed!\n");
		return -3;
	}

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		fprintf(gpFile, "wglCreateContext() failed!\n");
		return -4;
	}

	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		fprintf(gpFile, "wglMakeCurrent() failed!\n");
		return -5;
	}

	glewResult = glewInit();
	if (glewResult != GLEW_OK)
	{
		fprintf(gpFile, "glewInit() failed!\n");
		return -6;
	}

	printGLInfo();

	const GLchar* depthVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uLightSpaceMatrix;\n"
		"void main(void)\n"
		"{\n"
		"    gl_Position = uLightSpaceMatrix * uModelMatrix * aPosition;\n"
		"}\n";

	const GLchar* depthFragmentShaderSourceCode =
		"#version 460 core\n"
		"void main(void)\n"
		"{\n"
		"}\n";

	GLuint depthVertexShaderObject = compileShader(GL_VERTEX_SHADER, depthVertexShaderSourceCode, "Depth Vertex Shader");
	if (depthVertexShaderObject == 0)
	{
		uninitialize();
		return -7;
	}

	GLuint depthFragmentShaderObject = compileShader(GL_FRAGMENT_SHADER, depthFragmentShaderSourceCode, "Depth Fragment Shader");
	if (depthFragmentShaderObject == 0)
	{
		glDeleteShader(depthVertexShaderObject);
		uninitialize();
		return -8;
	}

	depthShaderProgramObject = linkShaderProgram(depthVertexShaderObject, depthFragmentShaderObject, "Depth Shader Program");
	if (depthShaderProgramObject == 0)
	{
		uninitialize();
		return -9;
	}

	// Query uniforms once so we can update matrices every frame without repeated string lookups.
	depthModelMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uModelMatrix");
	depthLightSpaceMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uLightSpaceMatrix");

	const GLchar* sceneVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"in vec3 aNormal;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uViewMatrix;\n"
		"uniform mat4 uProjectionMatrix;\n"
		"uniform mat4 uLightSpaceMatrix;\n"
		"out vec3 outFragPos;\n"
		"out vec3 outNormal;\n"
		"out vec4 outFragPosLightSpace;\n"
		"void main(void)\n"
		"{\n"
		"    vec4 worldPosition = uModelMatrix * aPosition;\n"
		"    outFragPos = worldPosition.xyz;\n"
		"    outNormal = mat3(transpose(inverse(uModelMatrix))) * aNormal;\n"
		"    outFragPosLightSpace = uLightSpaceMatrix * worldPosition;\n"
		"    gl_Position = uProjectionMatrix * uViewMatrix * worldPosition;\n"
		"}\n";

	const GLchar* sceneFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec3 outFragPos;\n"
		"in vec3 outNormal;\n"
		"in vec4 outFragPosLightSpace;\n"
		"uniform vec3 uLightPosition;\n"
		"uniform vec3 uViewPosition;\n"
		"uniform vec3 uDiffuseColor;\n"
		"uniform sampler2D uShadowMap;\n"
		"uniform int uLKeyPress;\n"
		"uniform int uApplyShadow;\n"
		"out vec4 FragColor;\n"
		"float calculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDirection)\n"
		"{\n"
		"    vec3 projectedCoordinates = fragPosLightSpace.xyz / fragPosLightSpace.w;\n"
		"    projectedCoordinates = projectedCoordinates * 0.5 + 0.5;\n"
		"    if (projectedCoordinates.z > 1.0)\n"
		"    {\n"
		"        return 0.0;\n"
		"    }\n"
		"    if (projectedCoordinates.x < 0.0 || projectedCoordinates.x > 1.0 || projectedCoordinates.y < 0.0 || projectedCoordinates.y > 1.0)\n"
		"    {\n"
		"        return 0.0;\n"
		"    }\n"
		"    float bias = max(0.05 * (1.0 - dot(normal, lightDirection)), 0.005);\n"
		"    float shadow = 0.0;\n"
		"    vec2 texelSize = 1.0 / textureSize(uShadowMap, 0);\n"
		"    for (int x = -1; x <= 1; x++)\n"
		"    {\n"
		"        for (int y = -1; y <= 1; y++)\n"
		"        {\n"
		"            float closestDepth = texture(uShadowMap, projectedCoordinates.xy + vec2(x, y) * texelSize).r;\n"
		"            shadow += (projectedCoordinates.z - bias > closestDepth) ? 1.0 : 0.0;\n"
		"        }\n"
		"    }\n"
		"    return shadow / 9.0;\n"
		"}\n"
		"void main(void)\n"
		"{\n"
		"    vec3 baseColor = uDiffuseColor;\n"
		"	vec3 lightColor = vec3(0.3);\n"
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
		"    float shadow = (uApplyShadow == 1) ? calculateShadow(outFragPosLightSpace, normal, lightDirection) : 0.0;\n"
		"    vec3 ambient = 0.35 * lightColor;\n"
		"    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * baseColor;\n"
		"    FragColor = vec4(lighting, 1.0);\n"
		"}\n";

	GLuint sceneVertexShaderObject = compileShader(GL_VERTEX_SHADER, sceneVertexShaderSourceCode, "Scene Vertex Shader");
	if (sceneVertexShaderObject == 0)
	{
		uninitialize();
		return -10;
	}

	GLuint sceneFragmentShaderObject = compileShader(GL_FRAGMENT_SHADER, sceneFragmentShaderSourceCode, "Scene Fragment Shader");
	if (sceneFragmentShaderObject == 0)
	{
		glDeleteShader(sceneVertexShaderObject);
		uninitialize();
		return -11;
	}

	sceneShaderProgramObject = linkShaderProgram(sceneVertexShaderObject, sceneFragmentShaderObject, "Scene Shader Program");
	if (sceneShaderProgramObject == 0)
	{
		uninitialize();
		return -12;
	}

	// Cache all uniform locations needed during the second pass.
	sceneModelMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uModelMatrix");
	sceneViewMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewMatrix");
	sceneProjectionMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uProjectionMatrix");
	sceneLightSpaceMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightSpaceMatrix");
	sceneLightPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightPosition");
	sceneViewPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewPosition");
	sceneDiffuseColorUniform = glGetUniformLocation(sceneShaderProgramObject, "uDiffuseColor");
	sceneShadowMapUniform = glGetUniformLocation(sceneShaderProgramObject, "uShadowMap");
	sceneLKeyPressedUniform = glGetUniformLocation(sceneShaderProgramObject, "uLKeyPress");
	sceneApplyShadowUniform = glGetUniformLocation(sceneShaderProgramObject, "uApplyShadow");

	const GLfloat cube_position[] =
	{
		// front
		 1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,
		 1.0f, -1.0f,  1.0f,

		// right
		 1.0f,  1.0f, -1.0f,
		 1.0f,  1.0f,  1.0f,
		 1.0f, -1.0f,  1.0f,
		 1.0f, -1.0f, -1.0f,

		// back
		 1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,
		 1.0f, -1.0f, -1.0f,

		// left
		-1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f,  1.0f,

		// top
		 1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f,  1.0f,
		 1.0f,  1.0f,  1.0f,

		// bottom
		 1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f, -1.0f,
		 1.0f, -1.0f, -1.0f
	};

	const GLfloat cube_normal[] =
	{
		// front
		 0.0f,  0.0f,  1.0f,
		 0.0f,  0.0f,  1.0f,
		 0.0f,  0.0f,  1.0f,
		 0.0f,  0.0f,  1.0f,

		// right
		 1.0f,  0.0f,  0.0f,
		 1.0f,  0.0f,  0.0f,
		 1.0f,  0.0f,  0.0f,
		 1.0f,  0.0f,  0.0f,

		// back
		 0.0f,  0.0f, -1.0f,
		 0.0f,  0.0f, -1.0f,
		 0.0f,  0.0f, -1.0f,
		 0.0f,  0.0f, -1.0f,

		// left
		-1.0f,  0.0f,  0.0f,
		-1.0f,  0.0f,  0.0f,
		-1.0f,  0.0f,  0.0f,
		-1.0f,  0.0f,  0.0f,

		// top
		 0.0f,  1.0f,  0.0f,
		 0.0f,  1.0f,  0.0f,
		 0.0f,  1.0f,  0.0f,
		 0.0f,  1.0f,  0.0f,

		// bottom
		 0.0f, -1.0f,  0.0f,
		 0.0f, -1.0f,  0.0f,
		 0.0f, -1.0f,  0.0f,
		 0.0f, -1.0f,  0.0f
	};

	const GLfloat ground_position[] =
	{
		-25.0f, -0.5f, -25.0f,   // v2
		-25.0f, -0.5f,  25.0f,   // v1
		25.0f, -0.5f,  25.0f,   // v0  ← Triangle 1: CCW from above = FRONT FACE ✓

		-25.0f, -0.5f, -25.0f,   // v2
		25.0f, -0.5f,  25.0f,   // v0
		25.0f, -0.5f, -25.0f    // v3  ← Triangle 2: CCW from above = FRONT FACE ✓
	};

	const GLfloat ground_normal[] =
	{
		0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
		0.0f, 1.0f, 0.0f
	};

	// Create cube VAO/VBOs so both passes can render the caster geometry.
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

	// Create a separate ground plane so the shadow is visible in the final render.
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
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	// A slightly warm background makes the shadowed plane easier to read.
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

GLuint compileShader(GLenum shaderType, const GLchar* shaderSourceCode, const char* shaderName)
{
	GLuint shaderObject = glCreateShader(shaderType);
	glShaderSource(shaderObject, 1, &shaderSourceCode, NULL);
	glCompileShader(shaderObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(shaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "%s compilation log = %s\n", shaderName, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}

		glDeleteShader(shaderObject);
		shaderObject = 0;
	}

	return shaderObject;
}

GLuint linkShaderProgram(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* programName)
{
	GLuint programObject = glCreateProgram();
	glAttachShader(programObject, vertexShaderObject);
	glAttachShader(programObject, fragmentShaderObject);
	// Bind the attribute slots once so every VAO layout matches both programs.
	glBindAttribLocation(programObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(programObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
	glLinkProgram(programObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetProgramiv(programObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetProgramiv(programObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetProgramInfoLog(programObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "%s link log = %s\n", programName, szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}

		glDeleteProgram(programObject);
		programObject = 0;
	}

	glDeleteShader(vertexShaderObject);
	glDeleteShader(fragmentShaderObject);

	return programObject;
}

BOOL createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight)
{
	GLint maxTextureSize = 0;
	GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
	if (textureWidth > maxTextureSize || textureHeight > maxTextureSize)
	{
		fprintf(gpFile, "Shadow texture size exceeds GL_MAX_TEXTURE_SIZE!\n");
		return FALSE;
	}

	glGenFramebuffers(1, &shadowFBO);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);

	glGenTextures(1, &shadowDepthTexture);
	glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
	// Allocate a depth texture that stores the light-space depth values for the first pass.
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, textureWidth, textureHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	// Clamp to a white border so samples outside the map are treated as fully lit.
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_NONE);

	// Attach the depth texture as the only attachment because this FBO stores no color output.
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowDepthTexture, 0);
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
	for (i = 0; i < numExtensions; i++)
	{
		fprintf(gpFile, "%s\n", glGetStringi(GL_EXTENSIONS, i));
	}
	fprintf(gpFile, "*******************\n");
}

void resize(int width, int height)
{
	if (height <= 0)
	{
		height = 1;
	}

	gWindowWidth = width;
	gWindowHeight = height;

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	// Use a perspective camera for the visible pass so the cube and its ground shadow read naturally.
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void drawCube(void)
{
	glBindVertexArray(vao_cube);
	glDisable(GL_CULL_FACE);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
	glEnable(GL_CULL_FACE);
	glBindVertexArray(0);
}

void drawGround(void)
{
	glBindVertexArray(vao_ground);
	// Draw the receiver as two triangles so its winding stays explicit and robust with culling enabled.
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);
}

void renderScene(GLuint shaderProgramObject, GLuint modelMatrixUniform, GLuint diffuseColorUniform)
{
	mat4 modelMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();
	mat4 rotationMatrix = mat4::identity();
	mat4 scaleMatrix = mat4::identity();

	// Position the cube above the receiver plane so its projected shadow is clearly separated.
	translationMatrix = vmath::translate(0.0f, 1.0f, 0.0f);
	rotationMatrix = vmath::rotate(cubeAngle, 0.0f, 1.0f, 0.0f);
	scaleMatrix = vmath::scale(1.0f, 1.0f, 1.0f);
	modelMatrix = translationMatrix * rotationMatrix * scaleMatrix;
	glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
	if (diffuseColorUniform != 0)
	{
		// Leave the cube lit without self-shadowing so the floor silhouette stays easy to read.
		glUniform1i(sceneApplyShadowUniform, 0);
		glUniform3f(diffuseColorUniform, 0.88f, 0.48f, 0.22f);
	}
	drawCube();

	// Move the plane slightly below the cube, matching the reference scene layout more closely.
	modelMatrix =  mat4::identity();
	glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
	if (diffuseColorUniform != 0)
	{
		// Apply the shadow map to the receiver so the silhouette is visible on the floor.
		glUniform1i(sceneApplyShadowUniform, 1);
		glUniform3f(diffuseColorUniform, 1.0f, 1.0f, 1.0f);
	}
	drawGround();
}

void display(void)
{
	// Build the light-space matrix once per frame because both passes depend on the same light transform.
	mat4 lightProjectionMatrix = vmath::ortho(-5.0f, 5.0f, -5.0f, 5.0f, 1.0f, 15.0f);
	mat4 lightViewMatrix = vmath::lookat(
		vec3(lightPosition[0], lightPosition[1], lightPosition[2]),
		vec3(0.0f, 0.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f));
	mat4 lightSpaceMatrix = lightProjectionMatrix * lightViewMatrix;

	// The view matrix defines the camera used for the final on-screen render.
	mat4 viewMatrix = vmath::lookat(
		vec3(cameraPosition[0], cameraPosition[1], cameraPosition[2]),
		vec3(0.0f, 0.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f));

	// First pass: render scene depth from the light's point of view into the shadow map.
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	glUseProgram(depthShaderProgramObject);
	glUniformMatrix4fv(depthLightSpaceMatrixUniform, 1, GL_FALSE, lightSpaceMatrix);
	// Cull front faces during the shadow pass to reduce common shadow acne artifacts.
	renderScene(depthShaderProgramObject, depthModelMatrixUniform, 0);
	glUseProgram(0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// Second pass: render the normal scene and sample the previously generated shadow map.
	glViewport(0, 0, gWindowWidth, gWindowHeight);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(sceneShaderProgramObject);
	glUniformMatrix4fv(sceneViewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(sceneProjectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);
	glUniformMatrix4fv(sceneLightSpaceMatrixUniform, 1, GL_FALSE, lightSpaceMatrix);
	glUniform3f(sceneLightPositionUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	glUniform3f(sceneViewPositionUniform, cameraPosition[0], cameraPosition[1], cameraPosition[2]);
	glUniform1i(sceneLKeyPressedUniform, (bLight == TRUE) ? 1 : 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
	glUniform1i(sceneShadowMapUniform, 0);
	renderScene(sceneShaderProgramObject, sceneModelMatrixUniform, sceneDiffuseColorUniform);
	glBindTexture(GL_TEXTURE_2D, 0);
	glUseProgram(0);

	SwapBuffers(ghdc);
}

void update(void)
{
	cubeAngle = cubeAngle + 0.05f;
	if (cubeAngle >= 360.0f)
	{
		cubeAngle = cubeAngle - 360.0f;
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

	if (shadowDepthTexture)
	{
		glDeleteTextures(1, &shadowDepthTexture);
		shadowDepthTexture = 0;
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
