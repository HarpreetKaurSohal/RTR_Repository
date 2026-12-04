 // win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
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
#define CUBEMAP_SIZE 1024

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
GLuint skyCubemap = 0;
GLuint captureFBO = 0;
GLuint captureRBO = 0;

GLuint cloud_shaderProgramObject = 0;
GLuint grey_shaderProgramObject = 0;
GLuint cube_shaderProgramObject = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
	AMC_ATTRIBUTE_UV
};

GLuint cloud_vao = 0;
GLuint cloud_vbo_position = 0;
GLuint cube_vao = 0;
GLuint cube_vbo_position = 0;

// noise texture
GLuint noiseTexture = 0;

// uniform locations
GLint uni_uTime = -1;
GLint uni_uResolution = -1; 
GLint uni_uNoise = -1;
GLint uni_cubemap = -1; 
GLint uni_vp = -1; 

mat4 perspectiveProjectionMatrix;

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

double Log2( double n )  
{  
    // log(n)/log(2) is log2.  
    return log( n ) / log( 2 );  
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
	// pfd.cDepthBits = 32; //for 3D depth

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
	const GLchar* cloud_vertexShaderSourceCode =
		"#version 460 core\n" \
		"layout(location = 0) in vec3 aPos;\n"
		"layout(location = 1) in vec2 aUV;\n"
		"out vec2 vUv;\n"
		"void main()\n"
		"{\n"
		"vUv = aUV;\n"
		"gl_Position = vec4(aPos, 1.0);\n"
		"}\n";

	GLuint cloud_vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(cloud_vertexShaderObject, 1, (const GLchar**)&cloud_vertexShaderSourceCode, NULL);

	glCompileShader(cloud_vertexShaderObject);

	//using these three variables for error checking
	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	//get compilation status
	glGetShaderiv(cloud_vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(cloud_vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(cloud_vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Cloud Vertex Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -7;
	}

	//grey shader - simple vertex shader
	const GLchar* grey_vertexShaderSourceCode =
		"#version 460 core\n" \
		"layout(location = 0) in vec2 aPos;\n"
		"void main()\n"
		"{\n"
		"gl_Position = vec4(aPos, 0.0, 1.0);\n"
		"}\n";

	GLuint grey_vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(grey_vertexShaderObject, 1, (const GLchar**)&grey_vertexShaderSourceCode, NULL);
	glCompileShader(grey_vertexShaderObject);
	
	//get compilation status
	glGetShaderiv(grey_vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(grey_vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
		szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
		if (szInfoLog != NULL) {
			glGetShaderInfoLog(grey_vertexShaderObject, infoLogLength, NULL, szInfoLog);
			fprintf(gpFile, "Grey Vertex Shader compilation log = %s\n", szInfoLog);
			free(szInfoLog);
			szInfoLog = NULL;
		}
		}
		uninitialize();
		return -7;
	}

	//cubemap 
	const GLchar* cube_vertexShaderSourceCode =
		"#version 460 core\n" \
		"layout(location = 0) in vec3 aPos;\n"
		"out vec3 vDir;\n"
		"uniform mat4 vp;\n"
		"void main()\n"
		"{\n"
		"vDir = aPos;\n"
		"vec4 pos = vp * vec4(aPos,1.0);\n"
		"gl_Position = pos.xyww;\n"
		"}\n";

	GLuint cube_vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(cube_vertexShaderObject, 1, (const GLchar**)&cube_vertexShaderSourceCode, NULL);

	glCompileShader(cube_vertexShaderObject);

	//get compilation status
	glGetShaderiv(cube_vertexShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(cube_vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(cube_vertexShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Cube Vertex Shader compilation log = %s\n", szInfoLog);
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
	const GLchar* cloud_fragmentShaderSourceCode =
		"#version 460 core\n" \
		"precision highp float;\n"\
        "precision mediump int;\n"\
        "precision highp sampler2D;\n"\
		"uniform float uTime;\n"\
		"uniform vec2 uResolution;\n"\
		"uniform sampler2D uNoise;\n"\

		"in vec2 vUv;\n"\
		"out vec4 FragColor;\n"\

		"#define MAX_STEPS 100\n"\
		"#define MARCH_SIZE 0.08\n"\

		"vec3 SUN_POSITION = vec3(1.0, 0.2, 0.0);\n"\

        "const float CLOUD_DENSITY = 1.1;\n" //0.1-1.5-bigger number more dense clouds
        "const float CLOUD_COVER = 0.6;\n" //0.4-0.6-bigger number less clouds

		"float noise( in vec3 x ) {\n"\
			"vec3 p = floor(x);\n"\
			"vec3 f = fract(x);\n"\
			"f = f*f*(3.0-2.0*f);\n"\

			"vec2 uv = (p.xy + vec2(37.0,239.0) * p.z) + f.xy;\n"\
			"vec2 tex = textureLod(uNoise, (uv+0.5)/256.0, 0.0).yx;\n"\

			"return mix(tex.x, tex.y, f.z) * 2.0 - 1.0;\n"\
		"}\n"\

		"float fbm(vec3 p) {\n"\
			"vec3 q = p + uTime * 0.5 * vec3(1.0, -0.2, -1.0);\n"\
			"float g = noise(q);\n"\

			"float f = 0.0;\n"\
			"float scale = 0.5;\n"\
			"float factor = 2.02;\n"\

			"for (int i = 0; i < 6; i++) {\n"\
				"f += scale * noise(q);\n"\
				"q *= factor;\n"\
				"factor += 0.21;\n"\
				"scale *= 0.5;\n"\
			"}\n"\

			"return f;\n"\
		"}\n"\

		"float scene(vec3 p)\n"\
		"{\n"\
			"const float CLOUD_BASE = 11.0;  // bottom of clouds\n"\
			"const float CLOUD_TOP  = 30.0;  // top of clouds\n"\

			"if (p.y < CLOUD_BASE || p.y > CLOUD_TOP) return 0.0;\n"\

			"vec3 q = p * 0.12;\n"\
			"q.xz += vec2(0.0, uTime * 0.25);   // wind\n"\
			"q.y  += uTime * 0.05;\n"\

			"float n = fbm(q);                  // ~[-1,1] shaped by fbm\n"\

			"float d = smoothstep(CLOUD_COVER - 0.45, CLOUD_COVER + 0.05, n);       // grow big masses\n"\
			"d *= CLOUD_DENSITY;                                  // overall stronger density\n"\

			"float h = (p.y - CLOUD_BASE) / (CLOUD_TOP - CLOUD_BASE);   // 0..1\n"\
			"float verticalMask = smoothstep(0.02, 0.20, h) * (1.0 - smoothstep(0.70, 0.98, h));\n"\

			"return clamp(d * verticalMask, 0.0, 1.0);\n"\
		"}\n"\

		"vec4 raymarch(vec3 rayOrigin, vec3 rayDirection)\n"\
		"{\n"\
			"if (rayDirection.y <= 0.02) return vec4(0.0);\n"\

			"const float CLOUD_BASE = 11.0;  // bottom of clouds\n"\
			"const float CLOUD_TOP  = 30.0;  // top of clouds\n"\

			// intersection with planes y = CLOUD_BASE / CLOUD_TOP
			"float tEnter = (CLOUD_BASE - rayOrigin.y) / rayDirection.y;\n"\
			"float tExit  = (CLOUD_TOP  - rayOrigin.y) / rayDirection.y;\n"\

			"if (tExit <= 0.0) return vec4(0.0);\n"\
			"if (tEnter < 0.0) tEnter = 0.0;\n"\

			"float depth = tEnter;\n"\
			"vec3  sunDirection = normalize(SUN_POSITION);\n"\
			"vec4  res = vec4(0.0);\n"\

			"const float STEP = 0.10;  // smaller step → smoother, fluffier\n"\

			"for (int i = 0; i < 160; i++) {     // more steps allowed\n"\
				"if (depth > tExit) break;\n"\

				"vec3 p = rayOrigin + depth * rayDirection;\n"\
				"float density = scene(p);\n"\

				"if (density > 0.002) {\n"\
					"float diffuse = clamp( (density - scene(p + 0.25 * sunDirection)) / 0.25, 0.0, 1.0 );\n"\

            		// WHITE CLOUDS - Pure white base with subtle shading
                    "vec3 cloudBase1 = vec3(1.0, 1.0, 1.0);\n"  // Pure white
                    "vec3 cloudShadow1 = vec3(0.9, 0.95, 1.0);\n"  // Slight blue-gray in shadows
                    "vec3 cloudBase2 = vec3(0.60, 0.60, 0.80);\n"  // sunset
                    "vec3 cloudShadow2 = vec3(1.0, 0.7, 0.4);\n"\
                    "vec3 lin = (cloudBase2 * 1.0 +"\
                       "0.7 * cloudShadow2 * diffuse);\n"\

                    //mixing white with darker gray for more structured white clouds 
					"vec4 color = vec4(mix(vec3(1.0), vec3(0.5), density), density);\n"\
					// "vec4 color = vec4(mix(vec3(1.0), vec3(0.75), density), density);\n"
					"color.rgb *= lin;\n"\
					"color.rgb *= color.a;\n"\
					"res += color * (1.0 - res.a);\n"\
				"}\n"\
				"depth += STEP;\n"\
				"if (res.a > 0.995) break;\n"\
			"}\n"\
			"return res;\n"\
		"}\n"\

		"void main(void)\n"\
		"{\n"\
			"vec2 uv = vUv * 2.0 - 1.0;\n"\
			"uv.x *= uResolution.x / uResolution.y;\n"\
			"vec3 ro = vec3(0.0, 1.8, 0.0);\n"\
			"vec3 rd = normalize(vec3(uv.x, 1.0, uv.y));\n"\
			"vec4 clouds = raymarch(ro, rd);\n"\
            "vec3 skyCol2 = vec3(0.65, 0.65, 0.95);\n" //dark 
            "vec3 skyCol1 = vec3(0.4, 0.6, 0.9);\n" // plain
			"vec3 color  = skyCol2 * (1.0 - clouds.a) + clouds.rgb;\n"\
			"FragColor = vec4(color, 1.0);\n"\
		"}\n";

	GLuint cloud_fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(cloud_fragmentShaderObject, 1, (const GLchar**)&cloud_fragmentShaderSourceCode, NULL);

	glCompileShader(cloud_fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(cloud_fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(cloud_fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(cloud_fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Cloud Fragment Shader compilation log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -8;
	}

	//grey fragment shader
	const GLchar* grey_fragmentShaderSourceCode =
		"#version 460 core\n"
		"out vec4 FragColor;\n"
		"void main(){\n"
		"FragColor = vec4(0.35, 0.38, 0.40, 1.0);\n"  //grey
		"}\n";

	GLuint grey_fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(grey_fragmentShaderObject, 1, (const GLchar**)&grey_fragmentShaderSourceCode, NULL);
	glCompileShader(grey_fragmentShaderObject);
	
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(grey_fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(grey_fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
		szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
		if (szInfoLog != NULL) {
			glGetShaderInfoLog(grey_fragmentShaderObject, infoLogLength, NULL, szInfoLog);
			fprintf(gpFile, "Grey Fragment Shader compilation log = %s\n", szInfoLog);
			free(szInfoLog);
			szInfoLog = NULL;
		}
		}
		uninitialize();
		return -8;
	}

	//cubemap 
	const GLchar* cube_fragmentShaderSourceCode =
	"#version 460 core\n"
	"precision highp float;\n"
	"in vec3 vDir;\n"
	"out vec4 FragColor;\n"
	"uniform samplerCube sky;\n"
	"void main(){\n"
	"FragColor=texture(sky,vDir);\n"
	"}\n";
	GLuint cube_fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(cube_fragmentShaderObject, 1, (const GLchar**)&cube_fragmentShaderSourceCode, NULL);

	glCompileShader(cube_fragmentShaderObject);

	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetShaderiv(cube_fragmentShaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		glGetShaderiv(cube_fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetShaderInfoLog(cube_fragmentShaderObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Cube Fragment Shader compilation log = %s\n", szInfoLog);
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
	cloud_shaderProgramObject = glCreateProgram();
	glAttachShader(cloud_shaderProgramObject, cloud_vertexShaderObject);
	glAttachShader(cloud_shaderProgramObject, cloud_fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(cloud_shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPos");
	glBindAttribLocation(cloud_shaderProgramObject, AMC_ATTRIBUTE_UV, "aUV");
	glLinkProgram(cloud_shaderProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(cloud_shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(cloud_shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(cloud_shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//grey shader
	grey_shaderProgramObject = glCreateProgram();
	glAttachShader(grey_shaderProgramObject, grey_vertexShaderObject);
	glAttachShader(grey_shaderProgramObject, grey_fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(grey_shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPos");
	glLinkProgram(grey_shaderProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(grey_shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(grey_shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(grey_shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Grey Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	//cubemap
	cube_shaderProgramObject = glCreateProgram();
	glAttachShader(cube_shaderProgramObject, cube_vertexShaderObject);
	glAttachShader(cube_shaderProgramObject, cube_fragmentShaderObject);

	//bind shader attribute at a certain index in shader to same index in host program
	glBindAttribLocation(cube_shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPos");
	glLinkProgram(cube_shaderProgramObject);
	status = 0;
	infoLogLength = 0;
	szInfoLog = NULL;
	glGetProgramiv(cube_shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		glGetProgramiv(cube_shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0) {
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL) {
				glGetProgramInfoLog(cube_shaderProgramObject, infoLogLength, NULL, szInfoLog);
				fprintf(gpFile, "Shader program link log = %s\n", szInfoLog);
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		uninitialize();
		return -9;
	}

	 // get uniform locations
    uni_uTime = glGetUniformLocation(cloud_shaderProgramObject, "uTime");
    uni_uResolution = glGetUniformLocation(cloud_shaderProgramObject, "uResolution");
    uni_uNoise = glGetUniformLocation(cloud_shaderProgramObject, "uNoise");
	uni_cubemap = glGetUniformLocation(cube_shaderProgramObject, "sky");
	uni_vp = glGetUniformLocation(cube_shaderProgramObject, "vp");

	//get the required uniform location from the shader
	float quad_position[] = {
		// positions     // UV
		-1.0f, -1.0f, 0.0f,   0.0f, 0.0f,
		1.0f, -1.0f, 0.0f,   1.0f, 0.0f,
		-1.0f,  1.0f, 0.0f,   0.0f, 1.0f,
		1.0f,  1.0f, 0.0f,   1.0f, 1.0f,
	};

	// Cube vertices facing inward (for skybox viewing from inside)
	// Winding order reversed so normals point inward
	float cubeVertices[] =
	{
		// Front face (z = -1, facing inward means we reverse winding)
		-1.0f,-1.0f,-1.0f,  -1.0f, 1.0f,-1.0f,  1.0f, 1.0f,-1.0f,  1.0f, 1.0f,-1.0f,  1.0f,-1.0f,-1.0f,  -1.0f,-1.0f,-1.0f,
		// Back face (z = 1)
		-1.0f,-1.0f, 1.0f,   1.0f,-1.0f, 1.0f,   1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f,  -1.0f, 1.0f, 1.0f,  -1.0f,-1.0f, 1.0f,
		// Left face (x = -1)
		-1.0f,-1.0f,-1.0f,  -1.0f,-1.0f, 1.0f,  -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f,  -1.0f, 1.0f,-1.0f,  -1.0f,-1.0f,-1.0f,
		// Right face (x = 1)
		 1.0f,-1.0f,-1.0f,   1.0f, 1.0f,-1.0f,   1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f,   1.0f,-1.0f, 1.0f,   1.0f,-1.0f,-1.0f,
		// Bottom face (y = -1)
		-1.0f,-1.0f,-1.0f,   1.0f,-1.0f,-1.0f,   1.0f,-1.0f, 1.0f,  1.0f,-1.0f, 1.0f,  -1.0f,-1.0f, 1.0f,  -1.0f,-1.0f,-1.0f,
		// Top face (y = 1) - this is the sky
		-1.0f, 1.0f,-1.0f,  -1.0f, 1.0f, 1.0f,   1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f,   1.0f, 1.0f,-1.0f,  -1.0f, 1.0f,-1.0f
	};
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &cloud_vao);
	glBindVertexArray(cloud_vao);
	//position
	glGenBuffers(1, &cloud_vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, cloud_vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quad_position), quad_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE,  5 * sizeof(float), (const void*)0);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glVertexAttribPointer(AMC_ATTRIBUTE_UV, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (const void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_UV);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	//cubemap
	glGenVertexArrays(1, &cube_vao);
	glBindVertexArray(cube_vao);
	//position
	glGenBuffers(1, &cube_vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, cube_vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	 // ---------- create noise texture 256x256 RG8 (two channels) ----------
    {
        const int N = 256;
        unsigned char* data = (unsigned char*)malloc(N * N * 2);
        if (!data) {
            fprintf(gpFile, "Failed to allocate noise data\n");
            return -10;
        }

        // seeded deterministic noise
        srand(12345);

        for (int y = 0; y < N; ++y) {
            for (int x = 0; x < N; ++x) {
                int idx = (y * N + x) * 2;
                data[idx + 0] = (unsigned char)(rand() & 0xFF); // R channel
                data[idx + 1] = (unsigned char)(rand() & 0xFF); // G channel
            }
        }

        glGenTextures(1, &noiseTexture);
        glBindTexture(GL_TEXTURE_2D, noiseTexture);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, N, N, 0, GL_RG, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
		GLint maxLevel = (GLint)floor(Log2((double)N));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, maxLevel);
        glBindTexture(GL_TEXTURE_2D, 0);

        free(data);
    }

	//cubemap texture
	glGenTextures(1,&skyCubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP,skyCubemap);
    for(int i=0;i<6;i++)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+i,0,GL_RGBA16F,
                     CUBEMAP_SIZE,CUBEMAP_SIZE,0,GL_RGBA,GL_FLOAT,NULL);

    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);

	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    // FBO
    glGenFramebuffers(1,&captureFBO);
    glGenRenderbuffers(1,&captureRBO);
    glBindFramebuffer(GL_FRAMEBUFFER,captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER,captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT24,CUBEMAP_SIZE,CUBEMAP_SIZE);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,captureRBO);
    glBindFramebuffer(GL_FRAMEBUFFER,0);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	// *******************************************


	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	// Enable depth test for cubemap rendering
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	// Ensure proper blending if needed
	glDisable(GL_BLEND);

	//analogous to glLoadIdentity() from resize 
	perspectiveProjectionMatrix = mat4::identity();

	//warmup resize
	resize(WIN_WIDTH, WIN_HEIGHT);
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

	// Get window dimensions for viewport restoration
	RECT rc;
	GetClientRect(ghwnd, &rc);
	int windowWidth = rc.right - rc.left;
	int windowHeight = rc.bottom - rc.top;

	static double start = 0.0;
	if (start == 0.0) start = (double)clock() / (double)CLOCKS_PER_SEC;
	double now = (double)clock() / (double)CLOCKS_PER_SEC;
	float t = (float)(now - start);

	// Render to cubemap faces
	// Top face (index 2 = GL_TEXTURE_CUBE_MAP_POSITIVE_Y) gets cloud texture
	// Other 5 faces get grey color
	glDisable(GL_DEPTH_TEST);
    glViewport(0, 0, CUBEMAP_SIZE, CUBEMAP_SIZE);
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);

    for(int i = 0; i < 6; i++){
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, skyCubemap, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		if(i == 2) {  // Top face - use cloud shader
            glUseProgram(cloud_shaderProgramObject);
            if (uni_uTime >= 0) glUniform1f(uni_uTime, t);
            if (uni_uResolution >= 0) glUniform2f(uni_uResolution, (GLfloat)CUBEMAP_SIZE, (GLfloat)CUBEMAP_SIZE);

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, noiseTexture);
			if (uni_uNoise >= 0) glUniform1i(uni_uNoise, 0);
        } else {  // Other faces - use grey shader
            glUseProgram(grey_shaderProgramObject);
        }
        glBindVertexArray(cloud_vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    	glBindVertexArray(0);
		glBindTexture(GL_TEXTURE_2D, 0);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glUseProgram(0);

	// Restore viewport to window size
	glViewport(0, 0, windowWidth, windowHeight);

	// Render cubemap to screen (skybox viewed from inside)
	glDisable(GL_CULL_FACE);  // Disable culling so we can see from inside
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glDepthMask(GL_FALSE);
    glUseProgram(cube_shaderProgramObject);

    // Scale the cube larger and keep camera at center
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix = rotate(-45.0f, 1.0f, 0.0f, 0.0f);
    mat4 viewPerspMatrix = perspectiveProjectionMatrix * viewMatrix * modelMatrix;

    glUniformMatrix4fv(uni_vp, 1, GL_FALSE, viewPerspMatrix);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyCubemap);
    glUniform1i(uni_cubemap, 0);

    glBindVertexArray(cube_vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
	glDepthMask(GL_TRUE);
	glEnable(GL_CULL_FACE);  // Re-enable culling
    glUseProgram(0);

	//swap the buffers
	SwapBuffers(ghdc);
}

void update(void)
{
	//code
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
	if(skyCubemap){
		glDeleteTextures(1,&skyCubemap);
		skyCubemap = 0;
	}
	//free vbo of position
	if (cube_vbo_position) {
		glDeleteBuffers(1, &cube_vbo_position);
		cube_vbo_position = 0;
	}
	//free cloud_vao
	if (cube_vao) {
		glDeleteVertexArrays(1, &cube_vao);
		cube_vao = 0;
	}
	//free vbo of position
	if (cloud_vbo_position) {
		glDeleteBuffers(1, &cloud_vbo_position);
		cloud_vbo_position = 0;
	}
	//free cloud_vao
	if (cloud_vao) {
		glDeleteVertexArrays(1, &cloud_vao);
		cloud_vao = 0;
	}
	if(captureFBO){
		glDeleteFramebuffers(1,&captureFBO);
		captureFBO = 0;
	}
	if(captureRBO){
		glDeleteRenderbuffers(1,&captureRBO);
		captureRBO = 0;
	}
	// delete/detach shader objects and delete shader program object
	if (grey_shaderProgramObject) {
		glUseProgram(grey_shaderProgramObject);
		GLint numShaders;
		glGetProgramiv(grey_shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(grey_shaderProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(grey_shaderProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(grey_shaderProgramObject);
		grey_shaderProgramObject = 0;
	}
	// delete/detach shader objects and delete shader program object
	if (cloud_shaderProgramObject) {
		glUseProgram(cloud_shaderProgramObject);
		GLint numShaders;
		glGetProgramiv(cloud_shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(cloud_shaderProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(cloud_shaderProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(cloud_shaderProgramObject);
		cloud_shaderProgramObject = 0;
	}
	if (cube_shaderProgramObject) {
		glUseProgram(cube_shaderProgramObject);
		GLint numShaders;
		glGetProgramiv(cube_shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
		if (numShaders > 0) {
			GLuint* pShaders = (GLuint*)malloc(numShaders * sizeof(GLuint));
			if (pShaders != NULL) {
				glGetAttachedShaders(cube_shaderProgramObject, numShaders, NULL, pShaders);
				for (int i = 0; i < numShaders; i++) {
					glDetachShader(cube_shaderProgramObject, pShaders[i]);
					glDeleteShader(pShaders[i]);
					pShaders[i] = 0;
				}
			}
			free(pShaders);
			pShaders = 0;
		}
		glUseProgram(0);
		glDeleteProgram(cube_shaderProgramObject);
		cube_shaderProgramObject = 0;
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

