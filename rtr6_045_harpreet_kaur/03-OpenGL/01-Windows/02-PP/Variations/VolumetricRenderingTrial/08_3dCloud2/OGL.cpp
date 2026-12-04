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
};

GLuint vao = 0;
GLuint vbo_position = 0;

GLuint mvpMatrixUniform = 0;

// noise texture
GLuint worleyTexture3D = 0;
GLuint perlinTexture3D = 0;
const int TEXTURE_3D_SIZE = 128; // 128x128x128 resolution

// Cloud parameters (adjustable)
float cloudScale = 1.0f;
float cloudSpeed = 0.02f;
float cloudCoverage = 0.45f;
float cloudDensity = 1.2f;
float lightAbsorption = 0.3f;

// Add these uniform locations after your existing uniforms:
GLint uni_uWorley = -1;
GLint uni_uPerlin = -1;
GLint uni_uCloudScale = -1;
GLint uni_uCloudCoverage = -1;
GLint uni_uCloudDensity = -1;

// uniform locations
GLint uni_uTime = -1;
GLint uni_uResolution = -1;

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
		case '1':
			cloudScale += 0.1f;
			fprintf(gpFile, "Cloud Scale: %.2f\n", cloudScale);
			break;
		case '2':
			cloudScale = max(0.1f, cloudScale - 0.1f);
			fprintf(gpFile, "Cloud Scale: %.2f\n", cloudScale);
			break;
		case '3':
			cloudCoverage = min(1.0f, cloudCoverage + 0.05f);
			fprintf(gpFile, "Cloud Coverage: %.2f\n", cloudCoverage);
			break;
		case '4':
			cloudCoverage = max(0.0f, cloudCoverage - 0.05f);
			fprintf(gpFile, "Cloud Coverage: %.2f\n", cloudCoverage);
			break;
		case '5':
			cloudDensity = min(2.0f, cloudDensity + 0.1f);
			fprintf(gpFile, "Cloud Density: %.2f\n", cloudDensity);
			break;
		case '6':
			cloudDensity = max(0.1f, cloudDensity - 0.1f);
			fprintf(gpFile, "Cloud Density: %.2f\n", cloudDensity);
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

// ============================================================================
// 3D TEXTURE GENERATION FUNCTIONS
// ============================================================================

// 3D Perlin noise generation
float fade(float t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float lerp3D(float a, float b, float t) {
    return a + t * (b - a);
}

float grad3D(int hash, float x, float y, float z) {
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

int p[512];

void initPerlinPermutation() {
    int permutation[256] = {
        151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,
        8,99,37,240,21,10,23,190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,
        35,11,32,57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,74,165,71,
        134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,230,220,105,92,41,
        55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,
        18,169,200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,
        250,124,123,5,202,38,147,118,126,255,82,85,212,207,206,59,227,47,16,58,17,182,
        189,28,42,223,183,170,213,119,248,152,2,44,154,163,70,221,153,101,155,167,43,
        172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,218,246,97,
        228,251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,
        107,49,192,214,31,181,199,106,157,184,84,204,176,115,121,50,45,127,4,150,254,
        138,236,205,93,222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180
    };
    
    for (int i = 0; i < 256; i++) {
        p[i] = permutation[i];
        p[256 + i] = permutation[i];
    }
}

float perlin3D(float x, float y, float z) {
    int X = (int)floor(x) & 255;
    int Y = (int)floor(y) & 255;
    int Z = (int)floor(z) & 255;
    
    x -= floor(x);
    y -= floor(y);
    z -= floor(z);
    
    float u = fade(x);
    float v = fade(y);
    float w = fade(z);
    
    int A = p[X] + Y;
    int AA = p[A] + Z;
    int AB = p[A + 1] + Z;
    int B = p[X + 1] + Y;
    int BA = p[B] + Z;
    int BB = p[B + 1] + Z;
    
    return lerp3D(
        lerp3D(
            lerp3D(grad3D(p[AA], x, y, z), grad3D(p[BA], x - 1, y, z), u),
            lerp3D(grad3D(p[AB], x, y - 1, z), grad3D(p[BB], x - 1, y - 1, z), u),
            v),
        lerp3D(
            lerp3D(grad3D(p[AA + 1], x, y, z - 1), grad3D(p[BA + 1], x - 1, y, z - 1), u),
            lerp3D(grad3D(p[AB + 1], x, y - 1, z - 1), grad3D(p[BB + 1], x - 1, y - 1, z - 1), u),
            v),
        w);
}

float perlinOctaves(float x, float y, float z, int octaves) {
    float value = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    float maxValue = 0.0f;
    
    for (int i = 0; i < octaves; i++) {
        value += perlin3D(x * frequency, y * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= 0.5f;
        frequency *= 2.0f;
    }
    
    return value / maxValue;
}

// 3D Worley noise (cellular/voronoi)
float worley3D(float x, float y, float z) {
    int xi = (int)floor(x);
    int yi = (int)floor(y);
    int zi = (int)floor(z);
    
    float xf = x - xi;
    float yf = y - yi;
    float zf = z - zi;
    
    float minDist = 10.0f;
    
    for (int z_off = -1; z_off <= 1; z_off++) {
        for (int y_off = -1; y_off <= 1; y_off++) {
            for (int x_off = -1; x_off <= 1; x_off++) {
                int x_cell = xi + x_off;
                int y_cell = yi + y_off;
                int z_cell = zi + z_off;
                
                // Hash to get cell point
                int n = x_cell + y_cell * 57 + z_cell * 113;
                n = (n << 13) ^ n;
                n = (n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff;
                
                float px = (float)(n & 0xFF) / 255.0f;
                n >>= 8;
                float py = (float)(n & 0xFF) / 255.0f;
                n >>= 8;
                float pz = (float)(n & 0xFF) / 255.0f;
                
                float dx = x_off + px - xf;
                float dy = y_off + py - yf;
                float dz = z_off + pz - zf;
                
                float dist = sqrtf(dx * dx + dy * dy + dz * dz);
                minDist = min(minDist, dist);
            }
        }
    }
    
    return minDist;
}

float worleyOctaves(float x, float y, float z, int octaves) {
    float value = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    float maxValue = 0.0f;
    
    for (int i = 0; i < octaves; i++) {
        value += worley3D(x * frequency, y * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= 0.5f;
        frequency *= 2.0f;
    }
    
    return value / maxValue;
}

// Generate 3D Perlin noise texture
void generatePerlinTexture3D() {
    fprintf(gpFile, "Generating 3D Perlin texture...\n");
    
    initPerlinPermutation();
    
    int size = TEXTURE_3D_SIZE;
    float* data = (float*)malloc(size * size * size * sizeof(float));
    
    if (!data) {
        fprintf(gpFile, "Failed to allocate Perlin texture memory!\n");
        return;
    }
    
    for (int z = 0; z < size; z++) {
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                float nx = (float)x / size * 4.0f;
                float ny = (float)y / size * 4.0f;
                float nz = (float)z / size * 4.0f;
                
                float value = perlinOctaves(nx, ny, nz, 4);
                value = (value + 1.0f) * 0.5f; // Normalize to 0-1
                
                int index = x + y * size + z * size * size;
                data[index] = value;
            }
        }
        if (z % 16 == 0) {
            fprintf(gpFile, "Perlin progress: %d%%\n", (z * 100) / size);
        }
    }
    
    glGenTextures(1, &perlinTexture3D);
    glBindTexture(GL_TEXTURE_3D, perlinTexture3D);
    
    glTexImage3D(GL_TEXTURE_3D, 0, GL_R32F, size, size, size, 0, GL_RED, GL_FLOAT, data);
    
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_REPEAT);
    
    glBindTexture(GL_TEXTURE_3D, 0);
    
    free(data);
    fprintf(gpFile, "Perlin texture generated successfully!\n");
}

// Generate 3D Worley noise texture
void generateWorleyTexture3D() {
    fprintf(gpFile, "Generating 3D Worley texture...\n");
    
    int size = TEXTURE_3D_SIZE;
    float* data = (float*)malloc(size * size * size * sizeof(float));
    
    if (!data) {
        fprintf(gpFile, "Failed to allocate Worley texture memory!\n");
        return;
    }
    
    for (int z = 0; z < size; z++) {
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                float nx = (float)x / size * 8.0f;
                float ny = (float)y / size * 8.0f;
                float nz = (float)z / size * 8.0f;
                
                float value = worleyOctaves(nx, ny, nz, 3);
                value = 1.0f - value; // Invert for cloud-like appearance
                
                int index = x + y * size + z * size * size;
                data[index] = value;
            }
        }
        if (z % 16 == 0) {
            fprintf(gpFile, "Worley progress: %d%%\n", (z * 100) / size);
        }
    }
    
    glGenTextures(1, &worleyTexture3D);
    glBindTexture(GL_TEXTURE_3D, worleyTexture3D);
    
    glTexImage3D(GL_TEXTURE_3D, 0, GL_R32F, size, size, size, 0, GL_RED, GL_FLOAT, data);
    
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_REPEAT);
    
    glBindTexture(GL_TEXTURE_3D, 0);
    
    free(data);
    fprintf(gpFile, "Worley texture generated successfully!\n");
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
	const GLchar* vertexShaderSourceCode =
		"#version 460 core\n" \
		"layout(location = 0) in vec2 aPos;\n"
		"out vec2 vUv;\n"
		"void main()\n"
		"{\n"
		"vUv = 0.5 * (aPos + 1.0);\n"
		"gl_Position = vec4(aPos, 0.0, 1.0);\n"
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
		"uniform float uTime;\n"\
		"uniform vec2 uResolution;\n"\
		"uniform sampler3D uWorley;\n"
		"uniform sampler3D uPerlin;\n"
		"uniform float uCloudScale;\n"
		"uniform float uCloudCoverage;\n"
		"uniform float uCloudDensity;\n"
		
		"in vec2 vUv;\n"
		"out vec4 FragColor;\n"
		
		"const float CLOUD_MIN_HEIGHT = 1500.0;\n"
		"const float CLOUD_MAX_HEIGHT = 2500.0;\n"
		"const float CAMERA_HEIGHT = 10.0;\n"
		"const int MAX_STEPS = 128;\n"
		"const int LIGHT_STEPS = 8;\n"
		"const float STEP_SIZE = 40.0;\n"
		"const float LIGHT_STEP_SIZE = 60.0;\n"
		"const vec3 SUN_DIR = normalize(vec3(0.5, 0.7, 0.4));\n"
		"const float PI = 3.14159265359;\n"
		
		"vec2 rayBoxIntersect(vec3 origin, vec3 dir, vec3 boxMin, vec3 boxMax) {\n"
		"    vec3 invDir = 1.0 / dir;\n"
		"    vec3 tMin = (boxMin - origin) * invDir;\n"
		"    vec3 tMax = (boxMax - origin) * invDir;\n"
		"    vec3 t1 = min(tMin, tMax);\n"
		"    vec3 t2 = max(tMin, tMax);\n"
		"    float tNear = max(max(t1.x, t1.y), t1.z);\n"
		"    float tFar = min(min(t2.x, t2.y), t2.z);\n"
		"    if (tNear > tFar || tFar < 0.0) return vec2(-1.0);\n"
		"    return vec2(max(tNear, 0.0), tFar);\n"
		"}\n"

		"float remap(float value, float original_min, float original_max, float new_min, float new_max) {\n"
		"    return new_min + (value - original_min) / (original_max - original_min) * (new_max - new_min);\n"
		"}\n"

		"float lowFreqNoise(vec3 pos) {\n"
		"    vec3 uvw = fract(pos * 0.00008 * uCloudScale);\n"
		"    uvw.x += uTime * 0.02;\n"
		"    uvw.z += uTime * 0.001;\n"
		"    \n"
		"    // Sample low frequency noise (large cloud shapes)\n"
		"    float worley1 = texture(uWorley, uvw).r;\n"
		"    float worley2 = texture(uWorley, uvw * 2.0).r;\n"
		"    float perlin1 = texture(uPerlin, uvw * 0.5).r;\n"
		"    \n"
		"    // Combine for base cloud shape\n"
		"    float lowFreq = worley1 * 0.625 + worley2 * 0.25 + perlin1 * 0.125;\n"
		"    return lowFreq;\n"
		"}\n"
		
		"float highFreqNoise(vec3 pos, float lod) {\n"
		"    vec3 uvw = fract(pos * 0.0003 * uCloudScale);\n"
		"    uvw.x += uTime * 0.03;\n"
		"    \n"
		"    // Sample high frequency noise (cloud details/edges)\n"
		"    float worley3 = textureLod(uWorley, uvw * 4.0, lod).r;\n"
		"    float worley4 = textureLod(uWorley, uvw * 8.0, lod).r;\n"
		"    float worley5 = textureLod(uWorley, uvw * 16.0, lod).r;\n"
		"    \n"
		"    // Combine high frequency octaves\n"
		"    float highFreq = worley3 * 0.625 + worley4 * 0.25 + worley5 * 0.125;\n"
		"    return highFreq;\n"
		"}\n"
		
		"float sampleCloudDensity(vec3 pos, float lod) {\n"
		 "    // Height-based density gradient (cloud profile)\n"
		"    float height = pos.y;\n"
		"    float heightFraction = (height - CLOUD_MIN_HEIGHT) / (CLOUD_MAX_HEIGHT - CLOUD_MIN_HEIGHT);\n"
		"    heightFraction = clamp(heightFraction, 0.0, 1.0);\n"
		"    \n"
		"    // Height gradient with sharper peaks\n"
		"    float profile = heightFraction * heightFraction * (3.0 - 2.0 * heightFraction);\n"
		"    profile = profile * (1.0 - heightFraction * heightFraction);\n"
		"    profile = smoothstep(0.0, 0.1, profile) * smoothstep(1.0, 0.4, heightFraction);\n"
		"    \n"
		"    // Low frequency base shape\n"
		"    float lowFreq = lowFreqNoise(pos);\n"
		"    \n"
		"    // Apply coverage and profile to base shape\n"
		"    float base = remap(lowFreq, 1.0 - uCloudCoverage, 1.0, 0.0, 1.0);\n"
		"    base = base * profile;\n"
		"    \n"
		"    // Early exit if base density is too low\n"
		"    if (base <= 0.0) return 0.0;\n"
		"    \n"
		"    // High frequency detail noise\n"
		"    float highFreq = highFreqNoise(pos, lod);\n"
		"    \n"
		"    // Erosion: use high frequency to erode base shape\n"
		"    // This creates the wispy edges and detailed structure\n"
		"    float density;\n"
		"	float threshold = 1.0 - base;\n"\
		"	float blend = 0.08; // softness of erosion\n"\
		"	float t = smoothstep(threshold - blend, threshold + blend, highFreq);\n"\
		"	float hfRemap = remap(highFreq, threshold, 1.0, 0.0, 1.0);\n"\
		"	density = clamp(t * hfRemap * uCloudDensity, 0.0, 1.0);\n"\
		"    \n"
		"    return density;\n"
		"}\n"
		
		"float henyeyGreenstein(float cosTheta, float g) {\n"
		"    float g2 = g * g;\n"
		"    return (1.0 - g2) / (4.0 * PI * pow(1.0 + g2 - 2.0 * g * cosTheta, 1.5));\n"
		"}\n"
		
		"float lightEnergy(vec3 pos, float lod) {\n"
		"    float opticalDepth = 0.0;\n"
		"    vec3 rayPos = pos;\n"
		"    \n"
		"    for (int i = 0; i < LIGHT_STEPS; i++) {\n"
		"        rayPos += SUN_DIR * LIGHT_STEP_SIZE;\n"
		"        if (rayPos.y > CLOUD_MAX_HEIGHT || rayPos.y < CLOUD_MIN_HEIGHT) break;\n"
		"        \n"
		"        float density = sampleCloudDensity(rayPos, lod + 1.0);\n"
		"        opticalDepth += density * LIGHT_STEP_SIZE * 0.01;\n"
		"    }\n"
		"    \n"
		"    return exp(-opticalDepth);\n"
		"}\n"
		
		"vec4 raymarchClouds(vec3 origin, vec3 dir) {\n"
		 	"    // Define cloud layer as a large box\n"
			"    float horizonExtent = 30000.0;\n"
			"    vec3 boxMin = vec3(-horizonExtent, CLOUD_MIN_HEIGHT, -horizonExtent);\n"
			"    vec3 boxMax = vec3(horizonExtent, CLOUD_MAX_HEIGHT, horizonExtent);\n"
			"    \n"
			"    vec2 intersection = rayBoxIntersect(origin, dir, boxMin, boxMax);\n"
			"    \n"
			"    if (intersection.x < 0.0) return vec4(0.0);\n"
			"    \n"
			"    float startDist = intersection.x;\n"
			"    float endDist = intersection.y;\n"
			"    float marchDist = endDist - startDist;\n"
			"    \n"
			"    int steps = min(int(marchDist / STEP_SIZE), MAX_STEPS);\n"
			"    float stepSize = marchDist / float(steps);\n"
			"    \n"
			"    vec3 rayPos = origin + dir * startDist;\n"
			"    \n"
			"    float transmittance = 1.0;\n"
			"    vec3 scatteredLight = vec3(0.0);\n"
			"    \n"
			"    float cosTheta = dot(dir, SUN_DIR);\n"
			"    float phase = mix(henyeyGreenstein(cosTheta, 0.8), henyeyGreenstein(cosTheta, -0.3), 0.3);\n"
			"    \n"
			"    vec2 noise_uv = gl_FragCoord.xy / 64.0;\n"
			"    float dither = fract(sin(dot(noise_uv, vec2(12.9898, 78.233))) * 43758.5453);\n"
			"    rayPos += dir * stepSize * dither * 0.5;\n"
			"    \n"
			"    for (int i = 0; i < steps; i++) {\n"
			"        if (transmittance < 0.01) break;\n"
			"        \n"
			"        float dist = startDist + float(i) * stepSize;\n"
			"        float lod = log2(max(dist / 400.0, 1.0));\n"\
			"		 lod = clamp(lod, 0.0, 6.0);\n"\
			"        \n"
			"        float density = sampleCloudDensity(rayPos, lod);\n"
			"        \n"
			"        if (density > 0.001) {\n"
			"            float lightTransmit = lightEnergy(rayPos, lod);\n"
			"            // Multiple scattering approximation\n"
    		"            float multiScatter = mix(0.3, 1.0, lightTransmit);\n"
			"            \n"
			"            // Ambient sky light\n"
			"            vec3 ambient = vec3(0.6, 0.7, 0.8);\n"
			"            // Direct sunlight\n"
			"            vec3 sunLight = vec3(1.0, 0.98, 0.9) * lightTransmit * phase * 2.0;\n"
			"            \n"
			"            // Add multi-scattering contribution\n"
   	 		"            vec3 multiScatterLight = vec3(0.6, 0.7, 0.8) * multiScatter;\n"
			"            vec3 lighting = 5 * ambient + sunLight+ multiScatterLight;\n"
			"            \n"
			"            float stepTransmittance = exp(-density * stepSize * 1.2);\n"
			"            scatteredLight += transmittance * (1.0 - stepTransmittance) * lighting *density;\n"
			"            transmittance *= stepTransmittance;\n"
			"        }\n"
			"        \n"
			"        rayPos += dir * stepSize;\n"
			"    }\n"
			"    \n"
			"    return vec4(scatteredLight, 1.0 - transmittance);\n"
		"}\n"
		
		"void main() {\n"
		"    vec2 uv = (gl_FragCoord.xy - 0.5 * uResolution) / uResolution.y;\n"
		"    \n"
		"    // Camera\n"
		"    vec3 camPos = vec3(0.0, CAMERA_HEIGHT, 0.0);\n"
		"    \n"
		"    // Rotate camera\n"
		"    float angle = uTime * 0.03;\n"
		"    float ca = cos(angle);\n"
		"    float sa = sin(angle);\n"
		"    \n"
		"    vec3 lookDir = normalize(vec3(sa, 0.15, -ca));\n"
		"    vec3 right = normalize(cross(vec3(0, 1, 0), lookDir));\n"
		"    vec3 up = cross(lookDir, right);\n"
		"    \n"
		"    vec3 rayDir = normalize(lookDir + uv.x * right * 1.2 + uv.y * up * 1.2);\n"
		"    \n"
		"    vec3 groundColor = vec3(0.2, 0.3, 0.15);\n"
		"    if (rayDir.y < 0.0) {\n"
		"        float t = -camPos.y / rayDir.y;\n"
		"        if (t > 0.0) {\n"
		"            vec3 hitPos = camPos + rayDir * t;\n"
		"            float dist = length(hitPos.xz);\n"
		"            \n"
		"            // Distance fog\n"
		"            float fog = exp(-dist * 0.00005);\n"
		"            groundColor = mix(vec3(0.6, 0.7, 0.8), groundColor, fog);\n"
		"        }\n"
		"    }\n"
		"    // Sky gradient\n"
		"    float skyGradient = smoothstep(-0.1, 0.7, rayDir.y);\n"
		"    vec3 skyColor = mix(vec3(0.6, 0.75, 0.9), vec3(0.2, 0.5, 0.9), skyGradient);\n"
		"    \n"
		"    // Horizon haze\n"
		"    float horizonGlow = exp(-abs(rayDir.y) * 3.0) * 0.3;\n"
		"    skyColor += vec3(0.9, 0.85, 0.8) * horizonGlow;\n"
		"    \n"
		"    // Add sun\n"
		"    float sun = pow(max(dot(rayDir, SUN_DIR), 0.0), 256.0);\n"
		 "    vec3 sunGlow = pow(max(dot(rayDir, SUN_DIR), 0.0), 8.0) * vec3(1.0, 0.9, 0.7) * 0.3;\n"
		"    skyColor += vec3(1.0, 0.95, 0.85) * sun * 3.0 + sunGlow;\n"
		"    \n"
		"    // Choose background color\n"
		"    vec3 backgroundColor = rayDir.y < 0.0 ? groundColor : skyColor;\n"
		"    \n"
		"    // Raymarch clouds\n"
		 "    vec4 clouds = vec4(0.0);\n"
		"    if (rayDir.y > -0.05) {\n"
		"        clouds = raymarchClouds(camPos, rayDir);\n"
		"    }\n"
		"    \n"
		"    // Composite\n"
		"    vec3 color = mix(backgroundColor, clouds.rgb, clouds.a);\n"
		"    \n"
		"    // Tone mapping\n"
		"    color = color / (color + 1.0);\n"
		"    color = pow(color, vec3(1.0/2.2));\n"
		"    \n"
		"    FragColor = vec4(color, 1.0);\n"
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
	uni_uWorley = glGetUniformLocation(shaderProgramObject, "uWorley");
    uni_uPerlin = glGetUniformLocation(shaderProgramObject, "uPerlin");
    uni_uCloudScale = glGetUniformLocation(shaderProgramObject, "uCloudScale");
    uni_uCloudCoverage = glGetUniformLocation(shaderProgramObject, "uCloudCoverage");
    uni_uCloudDensity = glGetUniformLocation(shaderProgramObject, "uCloudDensity");

	//get the required uniform location from the shader
	float triangle_position[] = {
		-1.0f, -1.0f,  
		3.0f, -1.0f,  
		-1.0f,  3.0f  
	};
	//vertex array object for array of vertex attributes
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	//position
	glGenBuffers(1, &vbo_position);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_position), triangle_position, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	// *******************************************

	generateWorleyTexture3D();
    generatePerlinTexture3D();

	//from here onwards opengl code starts
	//tell opengl to choose the color to clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	glDisable(GL_DEPTH_TEST);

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
    glClear(GL_COLOR_BUFFER_BIT);

	glDisable(GL_DEPTH_TEST);

    // use program
    glUseProgram(shaderProgramObject);
	 // set uniforms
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
    glBindTexture(GL_TEXTURE_3D, worleyTexture3D);
    if (uni_uWorley >= 0) glUniform1i(uni_uWorley, 0);
    
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_3D, perlinTexture3D);
    if (uni_uPerlin >= 0) glUniform1i(uni_uPerlin, 1);
    
    // Set cloud parameters
    if (uni_uCloudScale >= 0) glUniform1f(uni_uCloudScale, cloudScale);
    if (uni_uCloudCoverage >= 0) glUniform1f(uni_uCloudCoverage, cloudCoverage);
    if (uni_uCloudDensity >= 0) glUniform1f(uni_uCloudDensity, cloudDensity);

    // draw full-screen quad (triangle strip)
    glBindVertexArray(vao);
   	glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    // unbind
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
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
	if (worleyTexture3D) {
        glDeleteTextures(1, &worleyTexture3D);
        worleyTexture3D = 0;
    }
    if (perlinTexture3D) {
        glDeleteTextures(1, &perlinTexture3D);
        perlinTexture3D = 0;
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

