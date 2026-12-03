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
GLuint shaderProgramObject_cube = 0;
GLuint shaderProgramObject_plane = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
	AMC_ATTRIBUTE_NORMAL,
};

GLuint vao_cube = 0;
GLuint vbo_position_cube = 0;
GLuint vao_plane = 0;
GLuint vbo_position_plane = 0;
GLuint vbo_normal_cube = 0;

GLuint mvpMatrixUniform = 0;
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
GLuint lightDirectionUniform = 0;
GLuint LKeyPressedUniform = 0;
BOOL bLight = TRUE;

GLfloat lightAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat lightDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat lightPosition[] = { 0.0f, 0.0f, 0.0f, 1.0f };

GLfloat materialAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat materialDiffused[] = { 1.0f, 1.0f, 0.0f, 1.0f };
GLfloat materialSpecular[] = { 1.0f, 1.0f, 0.0f, 1.0f };
GLfloat materialShininess = 50.0f;

GLfloat hk_lightAngle0 = 0.0f;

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
	//function declaration
	void printGLInfo(void);
	void resize(int, int);
	void uninitialize(void);
	GLuint createShaderObject(GLenum, const GLchar*, const char *);
	GLuint linkShaderObject(GLuint, GLuint, const char*);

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
	const GLchar* vertexShaderSourceCode_cube =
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

	const GLchar* vertexShaderSourceCode_plane =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"uniform mat4 uMVPMatrix;\n" \
		"void main(void)\n" \
		"{\n" \
		"gl_Position = uMVPMatrix*aPosition;\n" \
		"}\n";

	GLuint vertexShaderObject_cube = createShaderObject(GL_VERTEX_SHADER, vertexShaderSourceCode_cube, "Vertex");
	GLuint vertexShaderObject_plane = createShaderObject(GL_VERTEX_SHADER, vertexShaderSourceCode_plane, "Vertex");

	if(!vertexShaderObject_cube || !vertexShaderObject_plane) 
		return -7;

	// *******************************************

	//FRAGMENT SHADER
	// *******************************************
	const GLchar* fragmentShaderSourceCode_plane =
		"#version 460 core\n" \
		"out vec4 FragColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);\n" \
		"}\n";

	const GLchar* fragmentShaderSourceCode_cube =
		"#version 460 core\n" \
		"in vec3 out_transformedNormal;\n" \
		"in vec3 out_viewerVector;\n" \
		"in vec3 out_lightDirection;\n" \

		"uniform vec3 uLa;\n" \
		"uniform vec3 uLd;\n" \
		"uniform vec3 uLs;\n" \
		"uniform vec3 uKa;\n" \
		"uniform vec3 uKd;\n" \
		"uniform vec3 uKs;\n" \
		"uniform float uMaterialShininess;\n" \
		"uniform int uLKeyPress;\n" \

		"uniform vec3 uLightDirection;\n" \

		"out vec4 FragColor;\n" \

		"void main(void)\n" \
		"{\n" \
			"vec3 phong_ads_light;\n" \

			"if(uLKeyPress == 1)\n" \
			"{\n" \
				"vec3 N = normalize(out_transformedNormal);\n" \
				"vec3 V = normalize(out_viewerVector);\n" \
				"vec3 L = normalize(out_lightDirection);\n" \
				"vec3 spotDir = normalize(-uLightDirection);\n" \
				"float theta = dot(L, spotDir);\n" \
				"float cutoff = cos(radians(15.0));\n" \
				"float outerCutoff = cos(radians(20.0));\n" \

				"float intensity = clamp((theta - outerCutoff) / (cutoff - outerCutoff), 0.0, 1.0);\n" \

				"vec3 ambient = uLa * uKa;\n" \

				"float diff = max(dot(L, N), 0.0);\n" \
				"vec3 diffuse = uLd * uKd * diff;\n" \

				"vec3 R = reflect(-L, N);\n" \
				"vec3 specular = uLs * uKs * pow(max(dot(R, V), 0.0), uMaterialShininess);\n" \

				"phong_ads_light = ambient + intensity * (diffuse + specular);\n" \
			"}\n" \
			"else\n" \
			"{\n" \
				"phong_ads_light = vec3(1.0);\n" \
			"}\n" \

			"FragColor = vec4(phong_ads_light, 1.0);\n" \
		"}\n";

	GLuint fragmentShaderObject_cube = createShaderObject(GL_FRAGMENT_SHADER, fragmentShaderSourceCode_cube, "Fragment");
	GLuint fragmentShaderObject_plane = createShaderObject(GL_FRAGMENT_SHADER, fragmentShaderSourceCode_plane, "Fragment");

	if(!fragmentShaderObject_cube || !fragmentShaderObject_plane) 
		return -8;
	// *******************************************

	//CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	// *******************************************
	//cube
	shaderProgramObject_cube = linkShaderObject(vertexShaderObject_cube, fragmentShaderObject_cube, "cube");
	shaderProgramObject_plane = linkShaderObject(vertexShaderObject_plane, fragmentShaderObject_plane, "plane");
	
	if(!shaderProgramObject_cube || !shaderProgramObject_plane)
		return -9;

	//get the required uniform location from the shader
	modelMatrixUniform = glGetUniformLocation(shaderProgramObject_cube, "uModelMatrix");
	viewMatrixUniform = glGetUniformLocation(shaderProgramObject_cube, "uViewMatrix");
	projectionMatrixUniform = glGetUniformLocation(shaderProgramObject_cube, "uProjectionMatrix");
	laUniform = glGetUniformLocation(shaderProgramObject_cube, "uLa");
	ldUniform = glGetUniformLocation(shaderProgramObject_cube, "uLd");
	lsUniform = glGetUniformLocation(shaderProgramObject_cube, "uLs");
	kaUniform = glGetUniformLocation(shaderProgramObject_cube, "uKa");
	kdUniform = glGetUniformLocation(shaderProgramObject_cube, "uKd");
	ksUniform = glGetUniformLocation(shaderProgramObject_cube, "uKs");
	lightDirectionUniform = glGetUniformLocation(shaderProgramObject_cube, "uLightDirection");
	lightPositionUniform = glGetUniformLocation(shaderProgramObject_cube, "uLightPosition");
	materialShininessUniform = glGetUniformLocation(shaderProgramObject_cube, "uMaterialShininess");
	LKeyPressedUniform = glGetUniformLocation(shaderProgramObject_cube, "uLKeyPress");

	mvpMatrixUniform = glGetUniformLocation(shaderProgramObject_plane, "uMVPMatrix");
	//provide vertex position, color, normal, texcoord...
	const GLfloat cube_position[] =
	{
		// front
		 1.0f,  1.0f,  1.0f, // top-right of front
		-1.0f,  1.0f,  1.0f, // top-left of front
		-1.0f, -1.0f,  1.0f, // bottom-left of front
		 1.0f, -1.0f,  1.0f, // bottom-right of front

		 // right
		  1.0f,  1.0f, -1.0f, // top-right of right
		  1.0f,  1.0f,  1.0f, // top-left of right
		  1.0f, -1.0f,  1.0f, // bottom-left of right
		  1.0f, -1.0f, -1.0f, // bottom-right of right

		  // back
		   1.0f,  1.0f, -1.0f, // top-right of back
		  -1.0f,  1.0f, -1.0f, // top-left of back
		  -1.0f, -1.0f, -1.0f, // bottom-left of back
		   1.0f, -1.0f, -1.0f, // bottom-right of back

		   // left
		   -1.0f,  1.0f,  1.0f, // top-right of left
		   -1.0f,  1.0f, -1.0f, // top-left of left
		   -1.0f, -1.0f, -1.0f, // bottom-left of left
		   -1.0f, -1.0f,  1.0f, // bottom-right of left

		   // top
			1.0f,  1.0f, -1.0f, // top-right of top
		   -1.0f,  1.0f, -1.0f, // top-left of top
		   -1.0f,  1.0f,  1.0f, // bottom-left of top
			1.0f,  1.0f,  1.0f, // bottom-right of top

			// bottom
			 1.0f, -1.0f,  1.0f, // top-right of bottom
			-1.0f, -1.0f,  1.0f, // top-left of bottom
			-1.0f, -1.0f, -1.0f, // bottom-left of bottom
			 1.0f, -1.0f, -1.0f, // bottom-right of bottom
	};
	const GLfloat cube_normal[] =
	{
		// front surface
		0.0f,  0.0f,  1.0f, // top-right of front
		0.0f,  0.0f,  1.0f, // top-left of front
		0.0f,  0.0f,  1.0f, // bottom-left of front
		0.0f,  0.0f,  1.0f, // bottom-right of front

		// right surface
		1.0f,  0.0f,  0.0f, // top-right of right
		1.0f,  0.0f,  0.0f, // top-left of right
		1.0f,  0.0f,  0.0f, // bottom-left of right
		1.0f,  0.0f,  0.0f, // bottom-right of right

		// back surface
		0.0f,  0.0f, -1.0f, // top-right of back
		0.0f,  0.0f, -1.0f, // top-left of back
		0.0f,  0.0f, -1.0f, // bottom-left of back
		0.0f,  0.0f, -1.0f, // bottom-right of back

		// left surface
	   -1.0f,  0.0f,  0.0f, // top-right of left
	   -1.0f,  0.0f,  0.0f, // top-left of left
	   -1.0f,  0.0f,  0.0f, // bottom-left of left
	   -1.0f,  0.0f,  0.0f, // bottom-right of left

	   // top surface
	   0.0f,  1.0f,  0.0f, // top-right of top
	   0.0f,  1.0f,  0.0f, // top-left of top
	   0.0f,  1.0f,  0.0f, // bottom-left of top
	   0.0f,  1.0f,  0.0f, // bottom-right of top

	   // bottom surface
	   0.0f, -1.0f,  0.0f, // top-right of bottom
	   0.0f, -1.0f,  0.0f, // top-left of bottom
	   0.0f, -1.0f,  0.0f, // bottom-left of bottom
	   0.0f, -1.0f,  0.0f, // bottom-right of bottom
	};

	const GLfloat plane_position[] =
	{
		-5.0f, -1.0f, 5.0f,
		-5.0f, -1.0f, -5.0f,
		5.0f, -1.0f, -5.0f,
		5.0f, -1.0f, 5.0f,
	};

	//CUBE
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao_cube);
	glBindVertexArray(vao_cube);
	//position
	glGenBuffers(1, &vbo_position_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//color
	//color
	glGenBuffers(1, &vbo_normal_cube);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_cube);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_normal), cube_normal, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	//plane
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao_plane);
	glBindVertexArray(vao_plane);
	//position
	glGenBuffers(1, &vbo_position_plane);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_plane);
	glBufferData(GL_ARRAY_BUFFER, sizeof(plane_position), plane_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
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
	return 0;
}

GLuint linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type) 
{
	void uninitialize(void);

	GLuint shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	if(strcmp(type, "cube") == 0) {
		glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
		glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
	}
	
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
		uninitialize();
		return 0;
	}

	return shaderProgramObject;
}

GLuint createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char * type) 
{
	void uninitialize(void);

	GLuint shaderObject = glCreateShader(shaderType);

	glShaderSource(shaderObject, 1, (const GLchar**)&sourceCode, NULL);

	glCompileShader(shaderObject);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status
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
		uninitialize();
		return 0;
	}

	return shaderObject;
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

	//CUBE
	//use shader program object
	glUseProgram(shaderProgramObject_cube);

	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix = mat4::identity();
	mat4 scaleMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();

	//light movements
	float lightRadius = 4.0f;
	const GLfloat cubeCenterX = 0.0f;
	const GLfloat cubeCenterY = 0.0f;
	const GLfloat cubeCenterZ = -3.0f;
	GLfloat lightDirection[3];
	float angle = vmath::radians(hk_lightAngle0); 

	// Revolve the spotlight around the cube's actual world-space center instead of the origin.
	lightPosition[0] = cubeCenterX + lightRadius * cos(angle);
	// Keep the spotlight clearly above the cube so the light falls from a top angle.
	lightPosition[1] = cubeCenterY + 4.5f;
	lightPosition[2] = cubeCenterZ + lightRadius * sin(angle);
	lightPosition[3] = 1.0f;

	// Aim the spotlight back at the translated cube center so the beam stays locked on the object.
	lightDirection[0] = cubeCenterX - lightPosition[0];
	lightDirection[1] = cubeCenterY - lightPosition[1];
	lightDirection[2] = cubeCenterZ - lightPosition[2];

	//CUBE
	//transformations
	scaleMatrix = vmath::scale(0.75f, 0.75f, 0.75f);
	translationMatrix = vmath::translate(0.0f, 0.0f, -6.0f);
	modelMatrix = translationMatrix * scaleMatrix;
	// Place the camera at a left-top angle and look toward the translated cube.
	viewMatrix = vmath::lookat(vec3(1.0f, 3.0f, -3.0f), vec3(0.0f, 0.0f, -6.0f), vec3(0.0f, 1.0f, 0.0f));
	//order of multiplication is important
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

	if (bLight == TRUE) {
		glUniform3fv(laUniform, 1, lightAmbient);
		glUniform3fv(ldUniform, 1, lightDiffused);
		glUniform3fv(lsUniform, 1, lightSpecular);
		glUniform3fv(kaUniform, 1, materialAmbient);
		glUniform3fv(kdUniform, 1, materialDiffused);
		glUniform3fv(ksUniform, 1, materialSpecular);
		glUniform1f(materialShininessUniform, materialShininess);
		glUniform4fv(lightPositionUniform, 1, lightPosition);		
		glUniform3fv(lightDirectionUniform, 1, lightDirection);
		glUniform1i(LKeyPressedUniform, 1);
	}
	else {
		glUniform1i(LKeyPressedUniform, 0);
	}

	//bind with vao_pyramid
	glBindVertexArray(vao_cube);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4); 
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
	//unbind with vao_pyramid
	glBindVertexArray(0);

	//un-use shader program object
	glUseProgram(0);

	//PLANE
	//use shader program object
	glUseProgram(shaderProgramObject_plane);

	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelViewMatrix = mat4::identity();
	translationMatrix = mat4::identity();
	mat4 modelViewProjectionMatrix = mat4::identity();
	//glTranslatef()
	translationMatrix = vmath::translate(0.0f, 0.0f, -6.0f);
	// Use the same camera for the plane so both objects stay in the same scene view.
	modelViewMatrix = viewMatrix * translationMatrix;
	//order of multiplication is important
	modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
	//bind with vao
	glBindVertexArray(vao_plane);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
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
		//update white light position
		hk_lightAngle0 = hk_lightAngle0 + 0.05f;
		if (hk_lightAngle0 >= 360.0f) hk_lightAngle0 -= 360.0f;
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
	//free vbo of position
	if (vbo_position_plane) {
		glDeleteBuffers(1, &vbo_position_plane);
		vbo_position_plane = 0;
	}
	//free vao_plane
	if (vao_plane) {
		glDeleteVertexArrays(1, &vao_plane);
		vao_plane = 0;
	}
	//free vbo of normal
	if (vbo_normal_cube) {
		glDeleteBuffers(1, &vbo_normal_cube);
		vbo_normal_cube = 0;
	}
	//free vbo of position
	if (vbo_position_cube) {
		glDeleteBuffers(1, &vbo_position_cube);
		vbo_position_cube = 0;
	}
	//free vao_cube
	if (vao_cube) {
		glDeleteVertexArrays(1, &vao_cube);
		vao_cube = 0;
	}

	// delete/detach shader objects and delete shader program object
	if (shaderProgramObject_plane) {
		glUseProgram(shaderProgramObject_plane);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_plane, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_plane, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_plane, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_plane);
		shaderProgramObject_plane = 0;
	}

	if (shaderProgramObject_cube) {
		glUseProgram(shaderProgramObject_cube);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject_cube, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject_cube, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject_cube, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject_cube);
		shaderProgramObject_cube = 0;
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