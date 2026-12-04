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
GLuint shaderProgramObject = 0;

enum
{
	AMC_ATTRIBUTE_POSITION= 0,
	AMC_ATTRIBUTE_COLOR,
	AMC_ATTRIBUTE_TEXCOORD,
	AMC_ATTRIBUTE_NORMAL
};

GLuint vao_cube = 0;
GLuint vbo = 0;

GLuint modelMatrixUniform = 0;
GLuint viewMatrixUniform = 0;
GLuint projectionMatrixUniform = 0;

mat4 perspectiveProjectionMatrix;

//Rotation angles
GLfloat angleCube = 0.0f;

//Texture variable
GLuint textureMarble;
GLuint textureSamplerUniform = 0;

//lights (PBR - physically based)
GLuint lightPositionUniform = 0;
GLuint lightColorUniform = 0;
GLuint lightIntensityUniform = 0;
GLuint LKeyPressedUniform = 0;
BOOL bLight = FALSE;
BOOL bAnimate = FALSE;

//PBR material (metallic / roughness workflow)
GLuint roughnessUniform = 0;
GLuint metallicUniform = 0;
GLuint albedoColorUniform = 0;
GLuint useTextureAsAlbedoUniform = 0;

GLfloat lightPosition[] = { 100.0f, 100.0f, 100.0f, 1.0f };
GLfloat lightColor[] = { 1.0f, 1.0f, 1.0f };
GLfloat lightIntensity = 3.0f;

GLfloat materialRoughness = 0.35f;	//0.05 (mirror-like) - 1.0 (fully rough)
GLfloat materialMetallic = 0.0f;	//0.0 (dielectric) - 1.0 (metal)
GLfloat albedoColor[] = { 1.0f, 1.0f, 1.0f };
GLint useTextureAsAlbedo = 1;		//1 = sample uTextureSampler as albedo, 0 = use uAlbedoColor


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
				if (bAnimate == TRUE) {
					update();
				}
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
		case 'A':
		case 'a':
			if (bAnimate == FALSE)
			{
				bAnimate = TRUE;
			}
			else {
				bAnimate = FALSE;
			}
			break;
		case 'R': //increase roughness (rougher surface, broader/dimmer highlight)
			materialRoughness += 0.05f;
			if (materialRoughness > 1.0f)
				materialRoughness = 1.0f;
			break;
		case 'r': //decrease roughness (smoother surface, tighter/brighter highlight)
			materialRoughness -= 0.05f;
			if (materialRoughness < 0.05f)
				materialRoughness = 0.05f;
			break;
		case 'M': //toggle metallic / dielectric workflow
		case 'm':
			materialMetallic = (materialMetallic == 0.0f) ? 1.0f : 0.0f;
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
	BOOL loadGLTexture(GLuint*, TCHAR[]);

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
	const GLchar* vertexShaderSourceCode = R"(
		#version 460 core

		in vec4 aPosition;
		in vec3 aNormal;
		in vec4 aColor;
		in vec2 aTexCoord;

		uniform mat4 uModelMatrix;
		uniform mat4 uViewMatrix;
		uniform mat4 uProjectionMatrix;
		uniform vec4 uLightPosition;

		out vec3 out_transformedNormal;
		out vec3 out_lightDirection;
		out vec3 out_viewerVector;
		out vec2 out_texcoord;
		out vec4 out_color;

		void main(void)
		{
			//eye-space position : view * model * position
			vec4 eyeCoordinates = uViewMatrix * uModelMatrix * aPosition;

			//inverse-transpose so normals stay correct under non-uniform scale/rotation
			mat3 normalMatrix = mat3(transpose(inverse(uViewMatrix * uModelMatrix)));

			out_transformedNormal = normalMatrix * aNormal;
			out_lightDirection = uLightPosition.xyz - eyeCoordinates.xyz;
			out_viewerVector = -eyeCoordinates.xyz;	//camera sits at eye-space origin
			out_texcoord = aTexCoord;
			out_color = aColor;

			gl_Position = uProjectionMatrix * eyeCoordinates;
		}
	)";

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
	//Cook-Torrance physically based lighting (GGX distribution + Smith geometry + Schlick Fresnel),
	//adapted from the reference PBR functions (schlickFresnel / geomSmith / ggxDistribution / CalcPBRLighting)
	const GLchar* fragmentShaderSourceCode = R"(
		#version 460 core

		in vec3 out_transformedNormal;
		in vec3 out_lightDirection;
		in vec3 out_viewerVector;
		in vec2 out_texcoord;
		in vec4 out_color;

		uniform sampler2D uTextureSampler;

		//light
		uniform vec3 uLightColor;
		uniform float uLightIntensity;

		//PBR material (metallic / roughness workflow)
		uniform float uRoughness;
		uniform float uMetallic;
		uniform vec3 uAlbedoColor;
		uniform int uUseTextureAsAlbedo;

		uniform int uLKeyPress;

		out vec4 FragColor;

		#define PI 3.1415926535897932384626433832795

		//Fresnel-Schlick approximation: reflectance rises towards grazing angles
		vec3 schlickFresnel(float vDotH, vec3 baseReflectivity)
		{
			return baseReflectivity + (1.0 - baseReflectivity) * pow(clamp(1.0 - vDotH, 0.0, 1.0), 5.0);
		}

		//Smith geometry/shadow-masking term (Schlick-GGX form)
		float geomSmith(float dp, float roughness)
		{
			float k = (roughness + 1.0) * (roughness + 1.0) / 8.0;
			float denom = dp * (1.0 - k) + k;
			return dp / denom;
		}

		//Trowbridge-Reitz / GGX normal distribution function
		float ggxDistribution(float nDotH, float roughness)
		{
			float alpha2 = roughness * roughness * roughness * roughness;
			float d = nDotH * nDotH * (alpha2 - 1.0) + 1.0;
			return alpha2 / (PI * d * d + 0.0001);
		}

		void main(void)
		{
			vec4 texColor = texture(uTextureSampler, out_texcoord);

			if (uLKeyPress == 1)
			{
				//albedo : either the diffuse texture (gamma-decoded to linear) or a flat material color
				vec3 albedo = (uUseTextureAsAlbedo == 1) ? pow(texColor.rgb, vec3(2.2)) : uAlbedoColor;

				vec3 N = normalize(out_transformedNormal);
				vec3 V = normalize(out_viewerVector);
				vec3 L = normalize(out_lightDirection);
				vec3 H = normalize(V + L);

				float nDotH = max(dot(N, H), 0.0);
				float vDotH = max(dot(V, H), 0.0);
				float nDotL = max(dot(N, L), 0.0);
				float nDotV = max(dot(N, V), 0.0);

				//dielectrics start near 4% reflectance, metals tint Fresnel with their own albedo
				vec3 F0 = mix(vec3(0.04), albedo, uMetallic);
				vec3 F = schlickFresnel(vDotH, F0);

				vec3 kS = F;					//specular contribution ratio
				vec3 kD = (1.0 - kS) * (1.0 - uMetallic);	//metals have no diffuse term

				float D = ggxDistribution(nDotH, uRoughness);
				float G = geomSmith(nDotL, uRoughness) * geomSmith(nDotV, uRoughness);

				vec3 specularBRDF = (D * F * G) / max(4.0 * nDotV * nDotL, 0.0001);
				vec3 diffuseBRDF = kD * albedo / PI;

				vec3 radiance = uLightColor * uLightIntensity;
				vec3 outgoingLight = (diffuseBRDF + specularBRDF) * radiance * nDotL;

				//small constant ambient term so the unlit side of the cube isn't pure black
				outgoingLight += albedo * 0.03;

				//Reinhard tone mapping + gamma correction back to sRGB
				outgoingLight = outgoingLight / (outgoingLight + vec3(1.0));
				outgoingLight = pow(outgoingLight, vec3(1.0 / 2.2));

				FragColor = vec4(outgoingLight, 1.0) * out_color;
			}
			else
			{
				FragColor = texColor * out_color;
			}
		}
	)";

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
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_COLOR, "aColor");
	glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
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
	modelMatrixUniform = glGetUniformLocation(shaderProgramObject, "uModelMatrix");
	viewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
	projectionMatrixUniform = glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
	lightPositionUniform = glGetUniformLocation(shaderProgramObject, "uLightPosition");
	lightColorUniform = glGetUniformLocation(shaderProgramObject, "uLightColor");
	lightIntensityUniform = glGetUniformLocation(shaderProgramObject, "uLightIntensity");
	roughnessUniform = glGetUniformLocation(shaderProgramObject, "uRoughness");
	metallicUniform = glGetUniformLocation(shaderProgramObject, "uMetallic");
	albedoColorUniform = glGetUniformLocation(shaderProgramObject, "uAlbedoColor");
	useTextureAsAlbedoUniform = glGetUniformLocation(shaderProgramObject, "uUseTextureAsAlbedo");
	LKeyPressedUniform = glGetUniformLocation(shaderProgramObject, "uLKeyPress");
	textureSamplerUniform = glGetUniformLocation(shaderProgramObject, "uTextureSampler");

	//provide vertex position, color, normal, texcoord...
	// GLfloat cube_PCNT[] =
	// {
	// 	// front
	// 	// position				// color			 // normals				// texcoords
	// 	 1.0f,  1.0f,  1.0f,	1.0f, 0.0f, 0.0f,	 0.0f,  0.0f,  1.0f,	1.0f, 1.0f,
	// 	-1.0f,  1.0f,  1.0f,	1.0f, 0.0f, 0.0f,	 0.0f,  0.0f,  1.0f,	0.0f, 1.0f,
	// 	-1.0f, -1.0f,  1.0f,	1.0f, 0.0f, 0.0f,	 0.0f,  0.0f,  1.0f,	0.0f, 0.0f,
	// 	 1.0f, -1.0f,  1.0f,	1.0f, 0.0f, 0.0f,	 0.0f,  0.0f,  1.0f,	1.0f, 0.0f,

	// 	 // right			 
	// 	 // position				// color			 // normals				// texcoords
	// 	  1.0f,  1.0f, -1.0f,	0.0f, 0.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	1.0f, 1.0f,
	// 	  1.0f,  1.0f,  1.0f,	0.0f, 0.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	0.0f, 1.0f,
	// 	  1.0f, -1.0f,  1.0f,	0.0f, 0.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	0.0f, 0.0f,
	// 	  1.0f, -1.0f, -1.0f,	0.0f, 0.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	1.0f, 0.0f,

	// 	  // back				 
	// 	  // position				// color			 // normals				// texcoords
	// 	   1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 0.0f,	 0.0f,  0.0f, -1.0f,	1.0f, 1.0f,
	// 	  -1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 0.0f,	 0.0f,  0.0f, -1.0f,	0.0f, 1.0f,
	// 	  -1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 0.0f,	 0.0f,  0.0f, -1.0f,	0.0f, 0.0f,
	// 	   1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 0.0f,	 0.0f,  0.0f, -1.0f,	1.0f, 0.0f,

	// 	   // left				 
	// 	   // position				// color			 // normals				// texcoords
	// 	   -1.0f,  1.0f,  1.0f,	1.0f, 0.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	1.0f, 1.0f,
	// 	   -1.0f,  1.0f, -1.0f,	1.0f, 0.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	0.0f, 1.0f,
	// 	   -1.0f, -1.0f, -1.0f,	1.0f, 0.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	0.0f, 0.0f,
	// 	   -1.0f, -1.0f,  1.0f,	1.0f, 0.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	1.0f, 0.0f,

	// 	   // top				 
	// 	   // position				// color			 // normals				// texcoords
	// 		1.0f,  1.0f, -1.0f,	0.0f, 1.0f, 0.0f,	 0.0f,  1.0f,  0.0f,	1.0f, 1.0f,
	// 	   -1.0f,  1.0f, -1.0f,	0.0f, 1.0f, 0.0f,	 0.0f,  1.0f,  0.0f,	0.0f, 1.0f,
	// 	   -1.0f,  1.0f,  1.0f,	0.0f, 1.0f, 0.0f,	 0.0f,  1.0f,  0.0f,	0.0f, 0.0f,
	// 		1.0f,  1.0f,  1.0f,	0.0f, 1.0f, 0.0f,	 0.0f,  1.0f,  0.0f,	1.0f, 0.0f,

	// 		// bottom			 
	// 		// position				// color			 // normals				// texcoords
	// 		 1.0f, -1.0f,  1.0f,	1.0f, 0.5f, 0.0f,	 0.0f, -1.0f,  0.0f,	1.0f, 1.0f,
	// 		-1.0f, -1.0f,  1.0f,	1.0f, 0.5f, 0.0f,	 0.0f, -1.0f,  0.0f,	0.0f, 1.0f,
	// 		-1.0f, -1.0f, -1.0f,	1.0f, 0.5f, 0.0f,	 0.0f, -1.0f,  0.0f,	0.0f, 0.0f,
	// 		 1.0f, -1.0f, -1.0f,	1.0f, 0.5f, 0.0f,	 0.0f, -1.0f,  0.0f,	1.0f, 0.0f,
	// };

	//white color
	GLfloat cube_PCNT[] =
	{
		// front
		// position				// color			 // normals				// texcoords
		 1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f,  1.0f,	1.0f, 1.0f,
		-1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f,  1.0f,	0.0f, 1.0f,
		-1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f,  1.0f,	0.0f, 0.0f,
		 1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f,  1.0f,	1.0f, 0.0f,

		 // right			 
		 // position				// color			 // normals				// texcoords
		  1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	1.0f, 1.0f,
		  1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	0.0f, 1.0f,
		  1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	0.0f, 0.0f,
		  1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 1.0f,  0.0f,  0.0f,	1.0f, 0.0f,

		  // back				 
		  // position				// color			 // normals				// texcoords
		   1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f, -1.0f,	1.0f, 1.0f,
		  -1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f, -1.0f,	0.0f, 1.0f,
		  -1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f, -1.0f,	0.0f, 0.0f,
		   1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  0.0f, -1.0f,	1.0f, 0.0f,

		   // left				 
		   // position				// color			 // normals				// texcoords
		   -1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	1.0f, 1.0f,
		   -1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	0.0f, 1.0f,
		   -1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	0.0f, 0.0f,
		   -1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	-1.0f,  0.0f,  0.0f,	1.0f, 0.0f,

		   // top				 
		   // position				// color			 // normals				// texcoords
			1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  1.0f,  0.0f,	1.0f, 1.0f,
		   -1.0f,  1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  1.0f,  0.0f,	0.0f, 1.0f,
		   -1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  1.0f,  0.0f,	0.0f, 0.0f,
			1.0f,  1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f,  1.0f,  0.0f,	1.0f, 0.0f,

			// bottom			 
			// position				// color			 // normals				// texcoords
			 1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f, -1.0f,  0.0f,	1.0f, 1.0f,
			-1.0f, -1.0f,  1.0f,	1.0f, 1.0f, 1.0f,	 0.0f, -1.0f,  0.0f,	0.0f, 1.0f,
			-1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f, -1.0f,  0.0f,	0.0f, 0.0f,
			 1.0f, -1.0f, -1.0f,	1.0f, 1.0f, 1.0f,	 0.0f, -1.0f,  0.0f,	1.0f, 0.0f,
	};
	
	//CUBE
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao_cube);
	glBindVertexArray(vao_cube);
	//create a common vbo for P,C,N,T
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	//in android give 24*11*4 in place of sizeof
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_PCNT), cube_PCNT, GL_STATIC_DRAW);
	//for position
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(0*sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	//for color
	glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
	//for normals
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
	//for texcoord
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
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

	//loadTextures
	if (loadGLTexture(&textureMarble, MAKEINTRESOURCE(IDBITMAP_MARBLE)) == FALSE)
	{
		fprintf(gpFile, "Failed to create marble texture!");
		return -7;
	}

	//enable texturing
	glEnable(GL_TEXTURE_2D);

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
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bmp.bmWidth, bmp.bmHeight, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, bmp.bmBits);
		glGenerateMipmap(GL_TEXTURE_2D);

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

	//perspective projection, glMatrixMode
	perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void display(void)
{
	//code
	//clear opengl buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//use shader program object
	glUseProgram(shaderProgramObject);

	//transformations
	//analogous to glLoadIdentity() in display for model view matrix
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix = mat4::identity();
	//mat4 scaleMatrix = mat4::identity();
	mat4 translationMatrix = mat4::identity();
	mat4 cubeRotationMatrix1 = mat4::identity();
	mat4 cubeRotationMatrix2 = mat4::identity();
	mat4 cubeRotationMatrix3 = mat4::identity();

	//CUBE
	//transformations
	//scaleMatrix = vmath::scale(0.75f, 0.75f, 0.75f);
	translationMatrix = vmath::translate(0.0f, 0.0f, -6.0f);
	cubeRotationMatrix1 = vmath::rotate(angleCube, 1.0f, 0.0f, 0.0f);
	cubeRotationMatrix2 = vmath::rotate(angleCube, 0.0f, 1.0f, 0.0f);
	cubeRotationMatrix3 = vmath::rotate(angleCube, 0.0f, 0.0f, 1.0f);
	modelMatrix = translationMatrix * cubeRotationMatrix1 * cubeRotationMatrix2 * cubeRotationMatrix3;
	//send this matrix to the shader in uniform
	glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, perspectiveProjectionMatrix);

	if (bLight == TRUE) {
		glUniform4fv(lightPositionUniform, 1, lightPosition);
		glUniform3fv(lightColorUniform, 1, lightColor);
		glUniform1f(lightIntensityUniform, lightIntensity);
		glUniform1f(roughnessUniform, materialRoughness);
		glUniform1f(metallicUniform, materialMetallic);
		glUniform3fv(albedoColorUniform, 1, albedoColor);
		glUniform1i(useTextureAsAlbedoUniform, useTextureAsAlbedo);
		glUniform1i(LKeyPressedUniform, 1);
	}
	else {
		glUniform1i(LKeyPressedUniform, 0);
	}

	//for texture
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureMarble);
	glUniform1i(textureSamplerUniform, 0);
	//bind with vao_pyramid
	glBindVertexArray(vao_cube);
	//draw the vertex arrays
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4); 
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
	//unbind texture
	glBindTexture(GL_TEXTURE_2D, 0);
	//unbind with vao_pyramid
	glBindVertexArray(0);

	//un-use shader program object
	glUseProgram(0);
	//swap the buffers
	SwapBuffers(ghdc);
}

void update(void)
{
	//code
	angleCube -= 0.01f;
	if (angleCube <= 0.0f)
	{
		angleCube += 360.0f;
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

	//clear textures
	if (textureMarble) {
		glDeleteTextures(1, &textureMarble);
		textureMarble = 0;
	}
	//free vbo
	if (vbo) {
		glDeleteBuffers(1, &vbo);
		vbo = 0;
	}
	//free vao_cube
	if (vao_cube) {
		glDeleteVertexArrays(1, &vao_cube);
		vao_cube = 0;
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