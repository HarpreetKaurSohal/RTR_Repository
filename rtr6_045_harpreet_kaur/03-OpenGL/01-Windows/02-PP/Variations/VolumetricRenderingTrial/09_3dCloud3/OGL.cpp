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
GLuint shaderProgramObject = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
	AMC_ATTRIBUTE_UV
};

GLuint vao = 0;
GLuint vbo_position = 0;

// noise texture
GLuint noiseTexture = 0;

// uniform locations
GLint uni_uTime = -1;
GLint uni_uResolution = -1;
GLint uni_uNoise = -1;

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
	const GLchar* vertexShaderSourceCode =
		"#version 460 core\n" \
		"layout(location = 0) in vec3 aPos;\n"
		"layout(location = 1) in vec2 aUV;\n"
		"out vec2 vUv;\n"
		"void main()\n"
		"{\n"
		"vUv = aUV;\n"
		"gl_Position = vec4(aPos, 1.0);\n"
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
		"in vec2 vUv;\n"\
		"out vec4 FragColor;\n" \

		"uniform float uTime;\n"\
		"uniform vec2 uResolution;\n"\
		"uniform sampler2D uNoise;\n"\

		"#define MAX_STEPS 100\n"\
		"#define MARCH_SIZE 0.08\n"\

		"vec3 SUN_POSITION = vec3(1.0, 0.2, 0.0);\n"\
		"const float CAMERA_HEIGHT = 1.8;  \n"\
		"const float GROUND_Y      = 0.0; \n"\

		"float sdSphere(vec3 p, float r)\n" \
		"{\n"\
		"    return length(p) - r;\n"\
		"}\n"\
		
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

			"float d = smoothstep(0.05, 0.55, n);       // grow big masses\n"\
			"d *= 1.1;                                  // overall stronger density\n"\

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

            		"vec3 lin = vec3(0.60, 0.60, 0.80) * 1.0 +"\
                       "0.7 * vec3(1.0, 0.7, 0.4) * diffuse;\n"\

					"vec4 color = vec4(mix(vec3(1.0), vec3(0.0), density), density);\n"\
					"color.rgb *= lin;\n"\
					"color.rgb *= color.a;\n"\
					"res += color * (1.0 - res.a);\n"\
				"}\n"\
				"depth += STEP;\n"\
				"if (res.a > 0.995) break;\n"\
			"}\n"\
			"return res;\n"\
		"}\n"\

		"float intersectGround(vec3 ro, vec3 rd)\n"\
		"{\n"\
			"if (rd.y >= 0.0) return -1.0;\n"\
			"return (GROUND_Y - ro.y) / rd.y; \n"\
		"}\n"\

		"vec3 shadeGround(vec3 pos)\n"\
		"{\n"\
			"float dist = length(pos.xz);\n"\

			"vec3 nearCol = vec3(0.25, 0.30, 0.22);\n"\
			"vec3 farCol  = vec3(0.35, 0.38, 0.40);\n"\

			"float h = clamp(dist / 60.0, 0.0, 1.0);\n"\
			"vec3 col = mix(nearCol, farCol, h);\n"\

			"float stripe = sin(pos.x * 0.15) * sin(pos.z * 0.15);\n"\
			"stripe = stripe * 0.15 + 0.85;\n"\
			"col *= stripe;\n"\

			"float fog = 1.0 - exp(-dist * 0.02);  // 0 near, 1 far\n"\
			"vec3 fogCol = vec3(0.65, 0.70, 0.85);\n"\
			"col = mix(col, fogCol, fog);\n"\

			"return col;\n"\
		"}\n"\

		"vec3 shadeSkyNoClouds(vec3 rd)\n"\
		"{\n"\
			"vec3 sunDir = normalize(SUN_POSITION);\n"\
			"float sun   = clamp(dot(sunDir, rd), 0.0, 1.0);\n"\
			
			"vec3 topCol    = vec3(0.40, 0.55, 0.95);\n"\
			"vec3 horizonCol= vec3(0.90, 0.78, 0.95);\n"\
			"float h        = clamp(rd.y * 0.5 + 0.5, 0.0, 1.0);\n"\
			"vec3 color     = mix(horizonCol, topCol, h);\n"\

			"color += 0.6 * vec3(1.0, 0.6, 0.3) * pow(sun, 35.0);\n"\
			"return color;\n"\
		"}\n"\

		"void main(void)\n"\
		"{\n"\
			"vec2 uv = gl_FragCoord.xy / uResolution.xy;\n"\
			"uv = uv * 2.0 - 1.0;\n"\
			"uv.x *= uResolution.x / uResolution.y;\n"\

			"vec3 ro = vec3(0.0, CAMERA_HEIGHT, 0.0);\n"\
			"vec3 rd = normalize(vec3(uv.x, uv.y * 0.8, -1.5));\n"\

			"float tGround = intersectGround(ro, rd);\n"\
			"vec3 baseColor;\n"\

			"vec3 skyCol = shadeSkyNoClouds(rd);\n"\

			"if (tGround > 0.0) {\n"\
				"vec3 pGround = ro + rd * tGround;\n"\
				"vec3 gCol    = shadeGround(pGround);\n"\
		
				"float fog = 1.0 - exp(-tGround * 0.02);\n"\
				"baseColor = mix(gCol, skyCol, fog);\n"\
			"} else {\n"\
				"baseColor = skyCol;\n"\
			"}\n"\

			"vec4 clouds = raymarch(ro, rd);\n"\
			"vec3 color  = baseColor * (1.0 - clouds.a) + clouds.rgb;\n"\
			"FragColor = vec4(color, 1.0);\n"\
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
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPos");
	 glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_UV, "aUV");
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

	 // get uniform locations
    uni_uTime = glGetUniformLocation(shaderProgramObject, "uTime");
    uni_uResolution = glGetUniformLocation(shaderProgramObject, "uResolution");
    uni_uNoise = glGetUniformLocation(shaderProgramObject, "uNoise");

	//get the required uniform location from the shader
	float quadVertices[] = {
		// positions     // UV
		-1.0f, -1.0f, 0.0f,   0.0f, 0.0f,
		1.0f, -1.0f, 0.0f,   1.0f, 0.0f,
		-1.0f,  1.0f, 0.0f,   0.0f, 1.0f,
		1.0f,  1.0f, 0.0f,   1.0f, 1.0f,
	};
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	//position
	glGenBuffers(1, &vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glVertexAttribPointer(AMC_ATTRIBUTE_UV, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_UV);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	// *******************************************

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
        glBindTexture(GL_TEXTURE_2D, 0);

        free(data);
    }

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	glDisable(GL_DEPTH_TEST);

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
	glClear(GL_COLOR_BUFFER_BIT);

	//use shader program object
	glUseProgram(shaderProgramObject);

	 // time
    static double start = 0.0;
    if (start == 0.0) start = (double)clock() / (double)CLOCKS_PER_SEC;
    double now = (double)clock() / (double)CLOCKS_PER_SEC;
    float t = (float)(now - start);
    if (uni_uTime >= 0) glUniform1f(uni_uTime, t);

    // resolution
    RECT rc;
    GetClientRect(ghwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (uni_uResolution >= 0) glUniform2f(uni_uResolution, (GLfloat)w, (GLfloat)h);

    // bind noise texture to unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    if (uni_uNoise >= 0) glUniform1i(uni_uNoise, 0);

	//bind with vao
	glBindVertexArray(vao);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	//unbind with vao
	glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_2D, 0);
	//un-use shader program object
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
	 if (noiseTexture) {
        glDeleteTextures(1, &noiseTexture);
        noiseTexture = 0;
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

