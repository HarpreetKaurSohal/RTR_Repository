#include<windows.h>
#include<stdio.h>
#include<vector>
#include<stdlib.h>
#include<stdbool.h>
#include<math.h>
#include<GL/glew.h>
#include<gl/GL.h>
#include "vmath.h"
using namespace vmath;
#include "OGL.h"

#pragma comment(lib,"glew32.lib")
#pragma comment(lib,"opengl32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define MAX_PARTICLES 1000
#define RAIN 0
#define SNOW 1
#define HAIL 2

// Forward declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variables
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

GLuint shaderProgramObject = 0;

enum 
{ 
	AMC_ATTRIBUTE_POSITION = 0 
};

GLuint vao_particles = 0;
GLuint vbo_particles = 0;
GLint mvpMatrixUniform = -1;
GLint colorUniform = -1;
mat4 perspectiveProjectionMatrix;

// Particle system
float slowdown = 2.0f;
float velocity = 0.0f;
float zoom = -40.0f;
float pan = 0.0f;
float tilt = 0.0f;
float hailsize = 4.0f; // for point size
int fall = RAIN;

typedef struct {
    bool alive;
    float life;
    float fade;
    float red, green, blue;
    float xpos, ypos, zpos;
    float vel;
    float gravity;
} particles;

particles par_sys[MAX_PARTICLES];

void initParticles(int i) {
    par_sys[i].alive = true;
    par_sys[i].life = 1.0f;
    par_sys[i].fade = (float)(rand() % 100) / 1000.0f + 0.003f;
	// continuous random positions to avoid grid-aligned origins
	par_sys[i].xpos = ((float)rand() / (float)RAND_MAX) * 20.0f - 10.0f; // -10..10
	par_sys[i].ypos = ((float)rand() / (float)RAND_MAX) * 10.0f + 5.0f;   // 5..15
	par_sys[i].zpos = ((float)rand() / (float)RAND_MAX) * 20.0f - 10.0f; // -10..10
    par_sys[i].red = 0.5f; par_sys[i].green = 0.5f; par_sys[i].blue = 1.0f;
    par_sys[i].vel = velocity;
    par_sys[i].gravity = -0.8f;
}

void initParticleSystem() {
    for (int i = 0; i < MAX_PARTICLES; ++i) initParticles(i);
}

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

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam) {
    void toggleFullScreen(void);
    void resize(int, int);
	void uninitialize(void);

    switch (iMsg) 
	{
    case WM_CREATE: 
		ZeroMemory(&wpPrev, sizeof(WINDOWPLACEMENT)); 
		wpPrev.length = sizeof(WINDOWPLACEMENT); 
		break;
    case WM_SETFOCUS: 
		gbActiveWindow = TRUE; 
		break;
    case WM_KILLFOCUS: 
		gbActiveWindow = FALSE; 
		break;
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
        switch (wParam) {
        case 'r': 
        case 'R': 
			fall = RAIN; 
			break;
        case 's': 
        case 'S': 
			fall = SNOW; 
			break;
        case 'h': 
        case 'H': 
			fall = HAIL; 
			break;
        case 'f': 
		case 'F': 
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

    return DefWindowProc(hwnd, iMsg, wParam, lParam);
}

void toggleFullScreen(void) {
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

int initialize(void) {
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

	//VERTEX SHADER
	// *******************************************
	//GLSL version 4.60 * 100 = 460
	const GLchar* vertexShaderSourceCode =
		"#version 460 core\n" \
		"in vec4 aPosition;\n" \
		"uniform mat4 uMVPMatrix;\n" \
		"void main(void)\n" \
		"{\n" \
		"gl_Position = uMVPMatrix*aPosition;\n" \
		"}\n";

	GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSourceCode, NULL);

	glCompileShader(vertexShaderObject);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status
	glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}
	// *******************************************

	//FRAGMENT SHADER
	// *******************************************
	const GLchar* fragmentShaderSourceCode =
		"#version 460 core\n" \
		"out vec4 FragColor;\n" \
		"uniform vec4 uColor;\n" \
		"void main(void) \n" \
		"{\n" \
		"FragColor = uColor;\n" \
		"}\n";

    GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSourceCode, NULL);

	glCompileShader(fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}
	// *******************************************

	//CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
	// *******************************************
	shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
	glLinkProgram(shaderProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//get the required uniform location from the shader
	mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
    colorUniform = glGetUniformLocation(shaderProgramObject, "uColor");

    // Setup particle VAO/VBO
    glGenVertexArrays(1, &vao_particles); 
	glBindVertexArray(vao_particles);

    glGenBuffers(1, &vbo_particles); 
	glBindBuffer(GL_ARRAY_BUFFER, vbo_particles);
    glBufferData(GL_ARRAY_BUFFER, MAX_PARTICLES * 3 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL); 
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
	glBindVertexArray(0);

	//depth related function calls
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    perspectiveProjectionMatrix = mat4::identity();

    // init particles
    srand((unsigned int) GetTickCount());
    initParticleSystem();

    // warmup resize
    resize(WIN_WIDTH, WIN_HEIGHT);
    return 0;
}

void resize(int width, int height) {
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

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgramObject);

    // build MVP (camera)
    mat4 modelView = vmath::translate(0.0f, 0.0f, -1.0f) * vmath::rotate(pan, 0.0f, 1.0f, 0.0f) * vmath::rotate(tilt, 1.0f, 0.0f, 0.0f);
    mat4 mvp = perspectiveProjectionMatrix * modelView;
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, mvp);

    // prepare CPU buffer of particle positions
    // For rain we duplicate positions to create short lines (start and end)
    static std::vector<GLfloat> positions;
    positions.clear(); 
	positions.reserve(MAX_PARTICLES * 6);

    if (fall == RAIN) {
		// Use every particle and create a short line segment per particle
		const float rainLength = 0.5f;
		for (int i = 0; i < MAX_PARTICLES; ++i) {
			float x = par_sys[i].xpos;
			float y = par_sys[i].ypos;
			float z = par_sys[i].zpos + zoom;
			positions.push_back(x);
			positions.push_back(y);
			positions.push_back(z);
			positions.push_back(x);
			positions.push_back(y + rainLength);
			positions.push_back(z);
        }
        glBindVertexArray(vao_particles);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_particles);
        glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(GLfloat), positions.data(), GL_DYNAMIC_DRAW);
        glUniform4f(colorUniform, 0.5f, 0.5f, 1.0f, 1.0f);
        glDrawArrays(GL_LINES, 0, (GLsizei)(positions.size() / 3));
        glBindBuffer(GL_ARRAY_BUFFER, 0); glBindVertexArray(0);
    } else if (fall == HAIL) {
        for (int i = 0; i < MAX_PARTICLES; ++i) {
            positions.push_back(par_sys[i].xpos);
            positions.push_back(par_sys[i].ypos);
            positions.push_back(par_sys[i].zpos + zoom);
        }
        glPointSize(hailsize);
        glBindVertexArray(vao_particles);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_particles);
        glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(GLfloat), positions.data(), GL_DYNAMIC_DRAW);
        glUniform4f(colorUniform, 0.8f, 0.8f, 0.9f, 1.0f);
        glDrawArrays(GL_POINTS, 0, MAX_PARTICLES);
        glBindBuffer(GL_ARRAY_BUFFER, 0); glBindVertexArray(0);
    } else { // SNOW
        for (int i = 0; i < MAX_PARTICLES; ++i) {
            positions.push_back(par_sys[i].xpos);
            positions.push_back(par_sys[i].ypos);
            positions.push_back(par_sys[i].zpos + zoom);
        }
        glPointSize(3.0f);
        glBindVertexArray(vao_particles);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_particles);
        glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(GLfloat), positions.data(), GL_DYNAMIC_DRAW);
        glUniform4f(colorUniform, 1.0f, 1.0f, 1.0f, 1.0f);
        glDrawArrays(GL_POINTS, 0, MAX_PARTICLES);
        glBindBuffer(GL_ARRAY_BUFFER, 0); glBindVertexArray(0);
    }

    glUseProgram(0);
    SwapBuffers(ghdc);
}

void update(void) {
    // update particle physics
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        if (!par_sys[i].alive) continue;
        par_sys[i].ypos += par_sys[i].vel / (slowdown * 1000.0f);
        par_sys[i].vel += par_sys[i].gravity;
        par_sys[i].life -= par_sys[i].fade;
        if (par_sys[i].ypos <= -10.0f) {
            if (fall == HAIL) par_sys[i].vel *= -1.0f; else par_sys[i].life = -1.0f;
        }
        if (par_sys[i].life < 0.0f) initParticles(i);
    }
}

void uninitialize(void) {
    //function declaration
	void toggleFullScreen(void);

	// code
	// if fullscreen restore to normal before exiting
	if (gbFullScreen == TRUE)
	{
		toggleFullScreen();
		gbFullScreen = FALSE;
	}

    if (vbo_particles) { 
		glDeleteBuffers(1, &vbo_particles); 
		vbo_particles = 0; 
	}
    if (vao_particles) { 
		glDeleteVertexArrays(1, &vao_particles); 
		vao_particles = 0; 
	}
    // delete/detach shader objects and delete shader program object
	if (shaderProgramObject) {
		glUseProgram(shaderProgramObject);
		GLint numShaders;
		glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(shaderProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(shaderProgramObject);
		shaderProgramObject = 0;
	}
    if (wglGetCurrentContext() == ghrc) 
		wglMakeCurrent(NULL, NULL);
    if (ghrc) { 
		wglDeleteContext(ghrc); 
		ghrc = NULL; 
	}
    if (ghdc) { 
		ReleaseDC(ghwnd, ghdc); 
		ghdc = NULL; 
	}
    if (ghwnd) { 
		DestroyWindow(ghwnd); 
		ghwnd = NULL; 
	}
    if (gpFile) { 
		fprintf(gpFile, "Program terminated\n"); 
		fclose(gpFile); 
		gpFile = NULL; 
	}
}