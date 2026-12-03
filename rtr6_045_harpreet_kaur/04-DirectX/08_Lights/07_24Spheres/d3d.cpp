// win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//d3d11 related headers
#include<d3d11.h>
#include<d3dcompiler.h> //for d3d11 math
#pragma warning(disable:4838)
#include "XNAMath/xnamath.h"
#include<dxgi.h>

//icon header
#include "d3d.h"
#include "Sphere.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

#pragma comment(lib,"dxgi.lib") //directx graphics interface
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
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

//d3d related variables
IDXGISwapChain* gpIDXGISwapChain = NULL; //swap buffer
ID3D11Device* gpID3D11Device = NULL;
ID3D11DeviceContext* gpID3D11DeviceContext = NULL;
ID3D11RenderTargetView* gpID3D11RenderTargetView = NULL;

ID3D11DepthStencilView* gpID3D11DepthStencilView = NULL;

ID3D11VertexShader* gpID3D11VertexShader = NULL;
ID3D11PixelShader* gpID3D11PixelShader = NULL;
ID3D11Buffer* gpID3D11Buffer_PositionBuffer = NULL; //vbo
ID3D11Buffer* gpID3D11Buffer_NormalBuffer = NULL;
ID3D11Buffer *gpID3D11Buffer_IndexBuffer = NULL;
ID3D11Buffer* gpID3D11Buffer_ConstantBuffer = NULL; 
ID3D11InputLayout* gpID3D11InputLayout = NULL;

float sphere_vertices[1146];
float sphere_normals[1146];
float sphere_textures[764];
unsigned short sphere_elements[2280];
unsigned int gNumElements;
unsigned int gNumVertices;

struct CBUFFER {
	//transformation
	XMMATRIX WorldMatrix;
	XMMATRIX ViewMatrix;
	XMMATRIX ProjectionMatrix;
	//lighting
	XMVECTOR La;
	XMVECTOR Ld;
	XMVECTOR Ls;
	XMVECTOR Ka;
	XMVECTOR Kd;
	XMVECTOR Ks;
	XMVECTOR LightPosition;
	float MaterialShininess;
	unsigned int LKeyPressed;
};

XMMATRIX perspectiveProjectionMatrix;

BOOL bLight = FALSE;

float clearColor[4];

float lightAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
float lightDiffused[] = { 1.0f, 1.0f, 1.0f, 1.0f };
float lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
float lightPosition[] = { 0.0f, 0.0f, -5.0f, 1.0f };

//sphere translations
float sphereTranslations[24][3] = {
    {-1.0f,  1.0f, 6.0f}, {-1.0f,  0.6f, 6.0f}, {-1.0f,  0.2f, 6.0f}, {-1.0f, -0.2f, 6.0f},
    {-1.0f, -0.6f, 6.0f}, {-1.0f, -1.0f, 6.0f},
 
    {-0.33f,  1.0f, 6.0f}, {-0.33f,  0.6f, 6.0f}, {-0.33f,  0.2f, 6.0f}, {-0.33f, -0.2f, 6.0f},
    {-0.33f, -0.6f, 6.0f}, {-0.33f, -1.0f, 6.0f},
 
    {0.33f,  1.0f, 6.0f}, {0.33f,  0.6f, 6.0f}, {0.33f,  0.2f, 6.0f}, {0.33f, -0.2f, 6.0f},
    {0.33f, -0.6f, 6.0f}, {0.33f, -1.0f, 6.0f},
 
    {1.0f,  1.0f, 6.0f}, {1.0f,  0.6f, 6.0f}, {1.0f,  0.2f, 6.0f}, {1.0f, -0.2f, 6.0f},
    {1.0f, -0.6f, 6.0f}, {1.0f, -1.0f, 6.0f}
};

//materials values
float materialAmbient[24][4] = {
    {0.0215f, 0.1745f, 0.0215f, 1.0f},    // Emerald
    {0.135f, 0.2225f, 0.1575f, 1.0f},     // Jade
    {0.05375f, 0.05f, 0.06625f, 1.0f},    // Obsidian
    {0.25f, 0.20725f, 0.20725f, 1.0f},    // Pearl
    {0.1745f, 0.01175f, 0.01175f, 1.0f},  // Ruby
    {0.1f, 0.18725f, 0.1745f, 1.0f},      // Turquoise
    {0.329412f, 0.223529f, 0.027451f, 1.0f}, // Brass
    {0.2125f, 0.1275f, 0.054f, 1.0f},     // Bronze
    {0.25f, 0.25f, 0.25f, 1.0f},          // Chrome
    {0.19125f, 0.0735f, 0.0225f, 1.0f},   // Copper
    {0.24725f, 0.1995f, 0.0745f, 1.0f},   // Gold
    {0.19225f, 0.19225f, 0.19225f, 1.0f}, // Silver
    {0.0f, 0.0f, 0.0f, 1.0f},             // Black plastic
    {0.0f, 0.1f, 0.06f, 1.0f},            // Cyan plastic
    {0.0f, 0.0f, 0.0f, 1.0f},             // Green plastic
    {0.0f, 0.0f, 0.0f, 1.0f},             // Red plastic
    {0.0f, 0.0f, 0.0f, 1.0f},             // White plastic
    {0.0f, 0.0f, 0.0f, 1.0f},             // Yellow plastic
    {0.02f, 0.02f, 0.02f, 1.0f},          // Black rubber
    {0.0f, 0.05f, 0.05f, 1.0f},           // Cyan rubber
    {0.0f, 0.05f, 0.0f, 1.0f},            // Green rubber
    {0.05f, 0.0f, 0.0f, 1.0f},            // Red rubber
    {0.05f, 0.05f, 0.05f, 1.0f},          // White rubber
    {0.05f, 0.05f, 0.0f, 1.0f}            // Yellow rubber
};
 
float materialDiffused[24][4] = {
    {0.07568f, 0.61424f, 0.07568f, 1.0f},      // Emerald
    {0.54f, 0.89f, 0.63f, 1.0f},               // Jade
    {0.18275f, 0.17f, 0.22525f, 1.0f},         // Obsidian
    {1.0f, 0.829f, 0.829f, 1.0f},              // Pearl
    {0.61424f, 0.04136f, 0.04136f, 1.0f},      // Ruby
    {0.396f, 0.74151f, 0.69102f, 1.0f},        // Turquoise
    {0.780392f, 0.568627f, 0.113725f, 1.0f},   // Brass
    {0.714f, 0.4284f, 0.18144f, 1.0f},         // Bronze
    {0.4f, 0.4f, 0.4f, 1.0f},                  // Chrome
    {0.7038f, 0.27048f, 0.0828f, 1.0f},        // Copper
    {0.75164f, 0.60648f, 0.22648f, 1.0f},      // Gold
    {0.50754f, 0.50754f, 0.50754f, 1.0f},      // Silver
    {0.01f, 0.01f, 0.01f, 1.0f},               // Black plastic
    {0.0f, 0.50980392f, 0.50980392f, 1.0f},    // Cyan plastic
    {0.1f, 0.35f, 0.1f, 1.0f},                 // Green plastic
    {0.5f, 0.0f, 0.0f, 1.0f},                  // Red plastic
    {0.55f, 0.55f, 0.55f, 1.0f},               // White plastic
    {0.5f, 0.5f, 0.0f, 1.0f},                  // Yellow plastic
    {0.01f, 0.01f, 0.01f, 1.0f},               // Black rubber
    {0.4f, 0.5f, 0.5f, 1.0f},                  // Cyan rubber
    {0.4f, 0.5f, 0.4f, 1.0f},                  // Green rubber
    {0.5f, 0.4f, 0.4f, 1.0f},                  // Red rubber
    {0.5f, 0.5f, 0.5f, 1.0f},                  // White rubber
    {0.5f, 0.5f, 0.4f, 1.0f}                   // Yellow rubber
};
 
float materialSpecular[24][4] = {
    {0.633f, 0.727811f, 0.633f, 1.0f},             // Emerald
    {0.316228f, 0.316228f, 0.316228f, 1.0f},        // Jade
    {0.332741f, 0.328634f, 0.346435f, 1.0f},        // Obsidian
    {0.296648f, 0.296648f, 0.296648f, 1.0f},        // Pearl
    {0.727811f, 0.626959f, 0.626959f, 1.0f},        // Ruby
    {0.297254f, 0.30829f, 0.306678f, 1.0f},         // Turquoise
    {0.992157f, 0.941176f, 0.807843f, 1.0f},        // Brass
    {0.393548f, 0.271906f, 0.166721f, 1.0f},        // Bronze
    {0.774597f, 0.774597f, 0.774597f, 1.0f},        // Chrome
    {0.256777f, 0.137622f, 0.086014f, 1.0f},        // Copper
    {0.628281f, 0.555802f, 0.366065f, 1.0f},        // Gold
    {0.508273f, 0.508273f, 0.508273f, 1.0f},        // Silver
    {0.50f, 0.50f, 0.50f, 1.0f},                    // Black plastic
    {0.50196078f, 0.50196078f, 0.50196078f, 1.0f},  // Cyan plastic
    {0.45f, 0.55f, 0.45f, 1.0f},                    // Green plastic
    {0.7f, 0.6f, 0.6f, 1.0f},                       // Red plastic
    {0.70f, 0.70f, 0.70f, 1.0f},                    // White plastic
    {0.60f, 0.60f, 0.50f, 1.0f},                    // Yellow plastic
    {0.4f, 0.4f, 0.4f, 1.0f},                       // Black rubber
    {0.04f, 0.7f, 0.7f, 1.0f},                      // Cyan rubber
    {0.04f, 0.7f, 0.04f, 1.0f},                     // Green rubber
    {0.7f, 0.04f, 0.04f, 1.0f},                     // Red rubber
    {0.7f, 0.7f, 0.7f, 1.0f},                       // White rubber
    {0.7f, 0.7f, 0.04f, 1.0f}                       // Yellow rubber
};

float materialShininess[24] = {
    0.6f * 128,        0.1f * 128,        0.3f * 128,        0.088f * 128,
    0.6f * 128,        0.1f * 128,        0.21794872f * 128, 0.2f * 128,
    0.6f * 128,        0.1f * 128,        0.4f * 128,        0.4f * 128,
    0.25f * 128,       0.25f * 128,       0.25f * 128,       0.25f * 128,
    0.25f * 128,       0.25f * 128,       0.078125f * 128,   0.078125f * 128,
    0.078125f * 128,   0.078125f * 128,   0.078125f * 128,   0.078125f * 128
};

float hk_angleForXRotation = 0.0f;
float hk_angleForYRotation = 0.0f;
float hk_angleForZRotation = 0.0f;
int hk_keyPressed = -1;

// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//local function declaration
	HRESULT initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	//variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045");
	BOOL bDone = FALSE;
    HRESULT hr = S_OK;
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
	hr = initialize();
	if (FAILED(hr))
	{
        gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "Initialize function failed!\n");
        fclose(gpFile);
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
        gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "Initialize function successfull!\n");
        fclose(gpFile);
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
	HRESULT resize(int, int);
	void uninitialize(void);

    HRESULT hr = S_OK;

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
        if(gpID3D11DeviceContext) {
            hr = resize(LOWORD(lParam), HIWORD(lParam));
            if (FAILED(hr))
            {
                gpFile = fopen(gszLogFileName, "a+");
                fprintf(gpFile, "Resize function failed!\n");
                fclose(gpFile);
                return hr;
            }
        }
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
		case 'X':
		case 'x':
			hk_keyPressed = 1;
			break;
		case 'Y':
		case 'y':
			hk_keyPressed = 2;
			break;
		case 'Z':
		case 'z':
			hk_keyPressed = 3;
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
HRESULT initialize(void)
{
    //function declaration 
    void printDXInfo(void);
    HRESULT resize(int, int);

    //variable declaration
    HRESULT hr = S_OK;

    //code
    //swap chain descriptor initialization
    DXGI_SWAP_CHAIN_DESC dxgiSwapChainDesc;
    ZeroMemory((void*)&dxgiSwapChainDesc, sizeof(DXGI_SWAP_CHAIN_DESC));
    dxgiSwapChainDesc.BufferDesc.Width = WIN_WIDTH;
    dxgiSwapChainDesc.BufferDesc.Height = WIN_HEIGHT;
    dxgiSwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; //framebuffer color buffer format
    dxgiSwapChainDesc.BufferDesc.RefreshRate.Numerator = 60; //framerate
    dxgiSwapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    dxgiSwapChainDesc.BufferCount = 1;
    dxgiSwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; //render target view
    dxgiSwapChainDesc.SampleDesc.Count = 1; //multi sampling anti allising
    dxgiSwapChainDesc.SampleDesc.Quality = 0; //take default quality
    dxgiSwapChainDesc.OutputWindow = ghwnd;
    dxgiSwapChainDesc.Windowed = TRUE;

    //get gxgiSwapChain, d3d11 device, d3d11 deviceContext, supported drivers and supported feature levels all at once
    D3D_DRIVER_TYPE d3d11DriverType;
    D3D_DRIVER_TYPE d3d11DriverTypes[] = {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP, D3D_DRIVER_TYPE_SOFTWARE, D3D_DRIVER_TYPE_REFERENCE};
    D3D_FEATURE_LEVEL d3dFeatureLevel_Required = D3D_FEATURE_LEVEL_11_0;
    D3D_FEATURE_LEVEL d3dFeatureLevel_Acquired = D3D_FEATURE_LEVEL_10_0;
    UINT numDriverTypes = sizeof(d3d11DriverTypes)/sizeof(d3d11DriverTypes[0]);
    for(UINT i = 0; i < numDriverTypes; i++) {
        d3d11DriverType = d3d11DriverTypes[i];
        hr = D3D11CreateDeviceAndSwapChain(
            NULL, 
            d3d11DriverType, 
            NULL, 
            0, 
            &d3dFeatureLevel_Required, 
            1, 
            D3D11_SDK_VERSION, 
            &dxgiSwapChainDesc, 
            &gpIDXGISwapChain, 
            &gpID3D11Device, 
            &d3dFeatureLevel_Acquired, 
            &gpID3D11DeviceContext
        );
        if (SUCCEEDED(hr))
            break;
    }

    if (FAILED(hr))
    {
        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "D3D11CreateDeviceAndSwapChain failed!\n");
        fclose(gpFile);
        return hr;
    }

    //check which driver it uses
    gpFile = fopen(gszLogFileName, "a+");
    if(d3d11DriverType == D3D_DRIVER_TYPE_HARDWARE) {
        fprintf(gpFile, "Chosen driver = D3D_DRIVER_TYPE_HARDWARE!\n");
    } else if(d3d11DriverType == D3D_DRIVER_TYPE_WARP) {
        fprintf(gpFile, "Chosen driver = D3D_DRIVER_TYPE_WARP!\n");
    } else if(d3d11DriverType == D3D_DRIVER_TYPE_SOFTWARE) {
        fprintf(gpFile, "Chosen driver = D3D_DRIVER_TYPE_SOFTWARE!\n");
    } else if(d3d11DriverType == D3D_DRIVER_TYPE_REFERENCE) {
        fprintf(gpFile, "Chosen driver = D3D_DRIVER_TYPE_REFERENCE!\n");
    } else {
        fprintf(gpFile, "Chosen driver = unknown!\n");
    }

    //check which feature level is acquired
    if(d3dFeatureLevel_Acquired == D3D_FEATURE_LEVEL_11_0) {
        fprintf(gpFile, "Feature Level 11.0 acquired!\n");
    } else if(d3dFeatureLevel_Acquired == D3D_FEATURE_LEVEL_10_0) {
        fprintf(gpFile, "Feature Level 10.0 acquired!\n");
    } else {
        fprintf(gpFile, "Feature Level unknown(very old) acquired!\n");
    }
    fclose(gpFile);

    printDXInfo();

	//VERTEX SHADER
	// *******************************************
	//HLSL
	const char* vertexShaderSourceCode = 
		"cbuffer ConstantBuffer\n" \
		"{\n" \
			"float4x4 worldMatrix;\n" \
			"float4x4 viewMatrix;\n" \
			"float4x4 projectionMatrix;\n" \
			"float4 la;\n" \
			"float4 ld;\n" \
			"float4 ls;\n" \
			"float4 ka;\n" \
			"float4 kd;\n" \
			"float4 ks;\n" \
			"float4 lightPosition;\n" \
			"float materialShininess;\n" \
			"uint lKeyPressed;\n" \
		"}\n" \
		"struct Vertex_Output\n" \
		"{\n" \
			"float4 position : SV_POSITION;\n" \
			"float3 viewerVector: TEXCOORD0;\n" \
			"float3 transformedNormal: TEXCOORD1;\n" \
			"float3 lightSource: TEXCOORD2;\n" \
		"};\n" \
		"Vertex_Output main(float4 pos : POSITION, float4 norm : NORMAL) \n" \
		"{\n" \
			"Vertex_Output vertex_output;\n" \
			"if(lKeyPressed == 1)\n" \
			"{\n" \
				"float4 eyeCoordinates = mul(viewMatrix, mul(worldMatrix, pos));\n" \
				"float3x3 normalMatrix = (float3x3)mul(viewMatrix,worldMatrix);\n" \
				"vertex_output.transformedNormal = normalize(mul(normalMatrix, (float3)norm));\n" \
				"vertex_output.lightSource = normalize((float3)(lightPosition - eyeCoordinates));\n" \
				"vertex_output.viewerVector = normalize(-eyeCoordinates.xyz);\n" \
			"}\n" \
			"vertex_output.position = mul(projectionMatrix, mul(viewMatrix, mul(worldMatrix, pos)));\n" \
			"return vertex_output;\n" \
		"}\n";

	ID3DBlob* pID3DBlob_VertexShaderCode = NULL;
	ID3DBlob* pID3DBlob_error = NULL;

	//1: compile above shader
	hr = D3DCompile(
		vertexShaderSourceCode, //shader source
		lstrlenA(vertexShaderSourceCode) + 1, //shader length
		"VS", // type/preamble (VS=vertex shader)
		NULL, //using macros in shader?
		D3D_COMPILE_STANDARD_FILE_INCLUDE, //using #includes in shader?
		"main", //name of main function
		"vs_5_0", //shader model 
		0, //if normal compilation then pass 0
		0, //using effects then pass its constant?
		&pID3DBlob_VertexShaderCode, //compiled shader binary blob
		&pID3DBlob_error //error blob, if error.
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		if(pID3DBlob_error != NULL) {
			fprintf(gpFile, "D3DCompile() for vertex shader failed with error %s!\n", (char *)pID3DBlob_error->GetBufferPointer());
		}
        fclose(gpFile);
		pID3DBlob_error->Release();
		pID3DBlob_error = NULL;
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "D3DCompile() for vertex shader succeded!\n");
        fclose(gpFile);
	}

	//2: create vertex shader object using above compiled shader code
	hr = gpID3D11Device->CreateVertexShader(
		pID3DBlob_VertexShaderCode->GetBufferPointer(),
		pID3DBlob_VertexShaderCode->GetBufferSize(),
		NULL,
		&gpID3D11VertexShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateVertexShader() for vertex shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateVertexShader() for vertex shader succeded!\n");
        fclose(gpFile);
	}

	//3: set this vertex shader in pipeline
	gpID3D11DeviceContext->VSSetShader(
		gpID3D11VertexShader,
		NULL,
		0
	);

	//PIXEL SHADER
	// *******************************************
	const char* pixelShaderSourceCode = 
		"cbuffer ConstantBuffer\n" \
		"{\n" \
			"float4x4 worldMatrix;\n" \
			"float4x4 viewMatrix;\n" \
			"float4x4 projectionMatrix;\n" \
			"float4 la;\n" \
			"float4 ld;\n" \
			"float4 ls;\n" \
			"float4 ka;\n" \
			"float4 kd;\n" \
			"float4 ks;\n" \
			"float4 lightPosition;\n" \
			"float materialShininess;\n" \
			"uint lKeyPressed;\n" \
		"}\n" \
		"struct Vertex_Output\n" \
		"{\n" \
			"float4 position : SV_POSITION;\n" \
			"float3 viewerVector: TEXCOORD0;\n" \
			"float3 transformedNormal: TEXCOORD1;\n" \
			"float3 lightSource: TEXCOORD2;\n" \
		"};\n" \
		"float4 main(Vertex_Output input) : SV_TARGET \n" \
		"{\n" \
			"float4 phong_ads_light;\n" \
			"if(lKeyPressed == 1)\n" \
			"{\n" \
				"float3 normalisedTransformedNormals = normalize(input.transformedNormal);\n" \
				"float3 normalisedLightSource = normalize(input.lightSource);\n" \
				"float3 normalisedViewerVector = normalize(input.viewerVector);\n" \
				"float3 ambientLight = (la * ka).xyz;\n" \
				"float3 diffusedLight = (ld * kd).xyz * max(dot(normalisedLightSource, normalisedTransformedNormals), 0.0);\n" \
				"float3 reflectionVector = reflect(-normalisedLightSource, normalisedTransformedNormals);\n" \
				"float3 specularLight = (ls*ks).xyz*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), materialShininess);\n" \
				"phong_ads_light = float4(ambientLight+diffusedLight+specularLight, 1.0f);\n" \
			"} else {\n" \
				"phong_ads_light = float4(1.0f, 1.0f, 1.0f, 1.0f);\n" \
			"}\n" \
			"float4 color = phong_ads_light;\n" \
			"return color;\n" \
		"}\n";

	ID3DBlob* pID3DBlob_PixelShaderCode = NULL;
	pID3DBlob_error = NULL;

	//1: compile above shader
	hr = D3DCompile(
		pixelShaderSourceCode, //shader source
		lstrlenA(pixelShaderSourceCode) + 1, //shader length
		"PS", // type/preamble (VS=vertex shader)
		NULL, //using macros in shader?
		D3D_COMPILE_STANDARD_FILE_INCLUDE, //using #includes in shader?
		"main", //name of main function
		"ps_5_0", //shader model 
		0, //if normal compilation then pass 0
		0, //using effects then pass its constant?
		&pID3DBlob_PixelShaderCode, //compiled shader binary blob
		&pID3DBlob_error //error blob, if error.
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		if(pID3DBlob_error != NULL) {
			fprintf(gpFile, "D3DCompile() for pixel shader failed with error %s!\n", (char *)pID3DBlob_error->GetBufferPointer());
		}
        fclose(gpFile);
		pID3DBlob_error->Release();
		pID3DBlob_error = NULL;
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "D3DCompile() for pixel shader succeded!\n");
        fclose(gpFile);
	}

	//2: create pixel shader object using above compiled shader code
	hr = gpID3D11Device->CreatePixelShader(
		pID3DBlob_PixelShaderCode->GetBufferPointer(),
		pID3DBlob_PixelShaderCode->GetBufferSize(),
		NULL,
		&gpID3D11PixelShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreatePixelShader() for pixel shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreatePixelShader() for pixel shader succeded!\n");
        fclose(gpFile);
	}

	//3: set this pixel shader in pipeline
	gpID3D11DeviceContext->PSSetShader(
		gpID3D11PixelShader,
		NULL,
		0
	);

	//*************************************************************/
	//initialize input layout
	D3D11_INPUT_ELEMENT_DESC d3d11InputElementDesc[2];
	ZeroMemory((void*)d3d11InputElementDesc, sizeof(D3D11_INPUT_ELEMENT_DESC) * _ARRAYSIZE(d3d11InputElementDesc));
	//position
	d3d11InputElementDesc[0].SemanticName = "POSITION";
	d3d11InputElementDesc[0].SemanticIndex = 0;
	d3d11InputElementDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	d3d11InputElementDesc[0].InputSlot = 0; //amc_attribute_position
	d3d11InputElementDesc[0].AlignedByteOffset = 0;
	d3d11InputElementDesc[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	d3d11InputElementDesc[0].InstanceDataStepRate = 0;
	//normal
	d3d11InputElementDesc[1].SemanticName = "NORMAL";
	d3d11InputElementDesc[1].SemanticIndex = 0;
	d3d11InputElementDesc[1].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	d3d11InputElementDesc[1].InputSlot = 1; //amc_attribute_normal
	d3d11InputElementDesc[1].AlignedByteOffset = 0;
	d3d11InputElementDesc[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	d3d11InputElementDesc[1].InstanceDataStepRate = 0;

	//create input layout based on above structure
	hr = gpID3D11Device->CreateInputLayout(
		d3d11InputElementDesc,
		2,
		pID3DBlob_VertexShaderCode-> GetBufferPointer(),
		pID3DBlob_VertexShaderCode->GetBufferSize(),
		&gpID3D11InputLayout
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		//release blobs
		if(pID3DBlob_VertexShaderCode) {
			pID3DBlob_VertexShaderCode->Release();
			pID3DBlob_VertexShaderCode = NULL;
		}
		if(pID3DBlob_PixelShaderCode) {
			pID3DBlob_PixelShaderCode->Release();
			pID3DBlob_PixelShaderCode = NULL;
		}
		fprintf(gpFile, "CreateInputLayout() for vertex shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateInputLayout() for vertex shader succeded!\n");
        fclose(gpFile);
	}

	//set this created input layout in pipeline
	gpID3D11DeviceContext->IASetInputLayout(gpID3D11InputLayout);
	
	//release blobs
	if(pID3DBlob_VertexShaderCode) {
		pID3DBlob_VertexShaderCode->Release();
		pID3DBlob_VertexShaderCode = NULL;
	}
	if(pID3DBlob_PixelShaderCode) {
		pID3DBlob_PixelShaderCode->Release();
		pID3DBlob_PixelShaderCode = NULL;
	}
	
	//********************************************************/
	//declare our triangle data
	//Create buffer for vertex data
	getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures, sphere_elements);
    gNumVertices = getNumberOfSphereVertices();
    gNumElements = getNumberOfSphereElements();

	D3D11_BUFFER_DESC d3d11BufferDesc;
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = gNumVertices * 3 * sizeof(float);
	d3d11BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	//introduce sub resource of the buffer for vertex data
	D3D11_SUBRESOURCE_DATA d3d11SubresourceData;
	ZeroMemory((void*)&d3d11SubresourceData, sizeof(D3D11_SUBRESOURCE_DATA));
	d3d11SubresourceData.pSysMem = sphere_vertices;

	//now create the actual buffer
	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		&d3d11SubresourceData,
		&gpID3D11Buffer_PositionBuffer
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for vertex buffer failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for vertex buffer succeded!\n");
        fclose(gpFile);
	}

	//normal
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = gNumVertices * 3 * sizeof(float);
	d3d11BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	//introduce sub resource of the buffer for vertex data
	ZeroMemory((void*)&d3d11SubresourceData, sizeof(D3D11_SUBRESOURCE_DATA));
	d3d11SubresourceData.pSysMem = sphere_normals;

	//now create the actual buffer
	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		&d3d11SubresourceData,
		&gpID3D11Buffer_NormalBuffer
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for normal buffer color failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for normal buffer color succeded!\n");
        fclose(gpFile);
	}

	//index
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = gNumElements * sizeof(short);
	d3d11BufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	//introduce sub resource of the buffer for vertex data
	ZeroMemory((void*)&d3d11SubresourceData, sizeof(D3D11_SUBRESOURCE_DATA));
	d3d11SubresourceData.pSysMem = sphere_elements;

	//now create the actual buffer
	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		&d3d11SubresourceData,
		&gpID3D11Buffer_IndexBuffer
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for index buffer color failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for index buffer color succeded!\n");
        fclose(gpFile);
	}

	//now create constant buffer for uniforms
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = sizeof(CBUFFER);
	d3d11BufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		NULL,
		&gpID3D11Buffer_ConstantBuffer
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer succeded!\n");
        fclose(gpFile);
	}

	//set this empty constant buffer in pipeline
	gpID3D11DeviceContext->VSSetConstantBuffers(
		0,
		1,
		&gpID3D11Buffer_ConstantBuffer
	);
	gpID3D11DeviceContext->PSSetConstantBuffers(
		0,
		1,
		&gpID3D11Buffer_ConstantBuffer
	);

	//***************************************************************************/

    // setClearColor
    clearColor[0] = 0.0f;
    clearColor[1] = 0.0f;
    clearColor[2] = 0.0f;
    clearColor[3] = 1.0f;

	perspectiveProjectionMatrix = XMMatrixIdentity();

    //warm up resize
    hr = resize(WIN_WIDTH, WIN_HEIGHT);
    if (FAILED(hr))
    {
        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "warm up resize failed!\n");
        fclose(gpFile);
        return hr;
    }
    
	return hr;
}

void printDXInfo(void)
{
    //variable declarations
    IDXGIFactory* pIDxgiFactory = NULL;
    IDXGIAdapter* pIDxgiAdapter = NULL;
    DXGI_ADAPTER_DESC dxgiAdapterDesc;
    HRESULT hr = S_OK; //success ok
    char str[255];

    //code
    hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)&pIDxgiFactory);
    if (FAILED(hr)) {
        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "CreateDXGIFactory() failed for %d!\n", hr);
        fclose(gpFile);
        goto cleanup;
    }
    //from factory get adapter
    gpFile = fopen(gszLogFileName, "a+");
    if(pIDxgiFactory->EnumAdapters(0, &pIDxgiAdapter) != DXGI_ERROR_NOT_FOUND) {
        ZeroMemory((void*)&dxgiAdapterDesc, sizeof(DXGI_ADAPTER_DESC));
        pIDxgiAdapter->GetDesc(&dxgiAdapterDesc);
       //convert wchar to char
        WideCharToMultiByte(CP_ACP, 0, dxgiAdapterDesc.Description, 255, str, 255, NULL, NULL);
        fprintf(gpFile, "Graphics Card Name: %s\n", str);
        fprintf(gpFile, "VRAM: %I64d bytes\n", (__int64)dxgiAdapterDesc.DedicatedVideoMemory);
        fprintf(gpFile, "VRAM: %d GB\n", (int)ceil(dxgiAdapterDesc.DedicatedVideoMemory/(1024.0*1024.0*1024.0)));
    } else {
        fprintf(gpFile, "IDXGIFactory::EnumAdapters not found!\n");
        goto cleanup;
    }
    fclose(gpFile);
    cleanup:
    if(pIDxgiAdapter) {
        pIDxgiAdapter->Release();
        pIDxgiAdapter = NULL;
    }
    if(pIDxgiFactory) {
        pIDxgiFactory->Release();
        pIDxgiFactory = NULL;
    }
}

HRESULT resize(int width, int height)
{
    HRESULT hr = S_OK; //success ok

	// code
    if (height == 0)
        height = 1;
    if (width == 0)
        width = 1;

    //render target view already available then clear, create new
    if(gpID3D11RenderTargetView) {
        gpID3D11RenderTargetView->Release();
        gpID3D11RenderTargetView = NULL;
    }

	//release depth stencil view if already present
	if(gpID3D11DepthStencilView) {
		gpID3D11DepthStencilView->Release();
		gpID3D11DepthStencilView = NULL;
	}

    //resize swap chain buffers according to the new width and height
    gpIDXGISwapChain->ResizeBuffers(1, width, height, DXGI_FORMAT_R8G8B8A8_UNORM, 0);

    //a. get new buffer from swap chain to generate new render target view 
    ID3D11Texture2D* pID3D11Texture2D_BackBuffer = NULL;
    gpIDXGISwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pID3D11Texture2D_BackBuffer);

    //b. create render target view using above textured swap chain buffer
    hr = gpID3D11Device->CreateRenderTargetView(pID3D11Texture2D_BackBuffer, NULL, &gpID3D11RenderTargetView);
    if (FAILED(hr))
    {
        pID3D11Texture2D_BackBuffer->Release();
        pID3D11Texture2D_BackBuffer = NULL;

        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "CreateRenderTargetView failed!\n");
        fclose(gpFile);
        return hr;
    }

    pID3D11Texture2D_BackBuffer->Release();
    pID3D11Texture2D_BackBuffer = NULL;

	// texture property of color buffer of RTV are already set by the WSI-system 
	// our job is just to get it into texture interface that is what we did above in 
	// getBuffer and createRenderTargetView. this is not the case in depth stencil buffer, 
	// it cannot be get it has to created new on our own and hence its 
	// texture property has to be set by us not by WSI.
	D3D11_TEXTURE2D_DESC d3d11Texture2DDesc;
	ZeroMemory((void*)&d3d11Texture2DDesc, sizeof(D3D11_TEXTURE2D_DESC));
	d3d11Texture2DDesc.Width = (UINT)width;
	d3d11Texture2DDesc.Height = (UINT)height;
	d3d11Texture2DDesc.ArraySize = 1;
	d3d11Texture2DDesc.MipLevels = 1;
	d3d11Texture2DDesc.SampleDesc.Count = 1;
	d3d11Texture2DDesc.SampleDesc.Quality = 0;
	d3d11Texture2DDesc.Format = DXGI_FORMAT_D32_FLOAT;
	d3d11Texture2DDesc.Usage = D3D11_USAGE_DEFAULT;
	d3d11Texture2DDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	d3d11Texture2DDesc.CPUAccessFlags = 0;
	d3d11Texture2DDesc.MiscFlags = 0;

	//now create 2D texture from above structure
	ID3D11Texture2D* pID3D11Texture2D_DepthStencilBuffer = NULL;
	hr = gpID3D11Device->CreateTexture2D(
		&d3d11Texture2DDesc,
		NULL,
		&pID3D11Texture2D_DepthStencilBuffer
	);
	if (FAILED(hr))
    {
        pID3D11Texture2D_DepthStencilBuffer->Release();
        pID3D11Texture2D_DepthStencilBuffer = NULL;

        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "CreateTexture2D for depth failed!\n");
        fclose(gpFile);
        return hr;
    }

	//create depth stencil view
	D3D11_DEPTH_STENCIL_VIEW_DESC d3d11DepthStencilViewDesc;
	ZeroMemory((void*)&d3d11DepthStencilViewDesc, sizeof(D3D11_DEPTH_STENCIL_VIEW_DESC));
	d3d11DepthStencilViewDesc.Format = DXGI_FORMAT_D32_FLOAT;
	d3d11DepthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;//multi-sampling

	hr = gpID3D11Device->CreateDepthStencilView(
		pID3D11Texture2D_DepthStencilBuffer,
		&d3d11DepthStencilViewDesc,
		&gpID3D11DepthStencilView
	);
	if (FAILED(hr))
    {
        gpFile = fopen(gszLogFileName, "a+");
        fprintf(gpFile, "CreateDepthStencilView for depth failed!\n");
        fclose(gpFile);
        return hr;
    }

	pID3D11Texture2D_DepthStencilBuffer->Release();
    pID3D11Texture2D_DepthStencilBuffer = NULL;

    //c. set this render target view in pipeline
    gpID3D11DeviceContext->OMSetRenderTargets(1, &gpID3D11RenderTargetView, gpID3D11DepthStencilView);
    
    //initialize viewport = glViewport()
    D3D11_VIEWPORT d3d11Viewport;
    ZeroMemory((void*)&d3d11Viewport, sizeof(D3D11_VIEWPORT));
    d3d11Viewport.TopLeftX = 0.0f;
    d3d11Viewport.TopLeftY = 0.0f;
    d3d11Viewport.Width = (float)width;
    d3d11Viewport.Height = (float)height;
    d3d11Viewport.MinDepth = 0.0f;
    d3d11Viewport.MaxDepth = 1.0f;

    //set viewport to pipeline
    gpID3D11DeviceContext->RSSetViewports(1, &d3d11Viewport);
	//set perspective matrix
	perspectiveProjectionMatrix = XMMatrixPerspectiveFovLH(XMConvertToRadians(45.0f), (float)width / (float)height, 0.1f, 100.0f);

    return hr;
}

void display(void)
{
	//code
    //clear color
    gpID3D11DeviceContext->ClearRenderTargetView(gpID3D11RenderTargetView, clearColor);
	gpID3D11DeviceContext->ClearDepthStencilView(gpID3D11DepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
	
	//set vertex buffer created in initialize
	UINT stride = sizeof(float) * 3;
	UINT offset = 0;

	gpID3D11DeviceContext->IASetVertexBuffers(
		0,
		1,
		&gpID3D11Buffer_PositionBuffer,
		&stride,
		&offset
	);
	gpID3D11DeviceContext->IASetVertexBuffers(
		1,
		1,
		&gpID3D11Buffer_NormalBuffer,
		&stride,
		&offset
	);
	// set index buffer
	gpID3D11DeviceContext->IASetIndexBuffer(
		gpID3D11Buffer_IndexBuffer, 
		DXGI_FORMAT_R16_UINT, 
		0
	); // R16 maps with 'short'

	//set primitive topology
	gpID3D11DeviceContext->IASetPrimitiveTopology(
		D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
	);

	XMVECTOR animatedLightPos;
    if (hk_keyPressed == 1)
    {
        XMMATRIX rot   = XMMatrixRotationX(XMConvertToRadians(hk_angleForXRotation));
        XMVECTOR init  = XMVectorSet(0.0f, 0.0f, 10.0f, 1.0f);
        animatedLightPos = XMVector4Transform(init, rot);
    }
    else if (hk_keyPressed == 2)
    {
        XMMATRIX rot   = XMMatrixRotationY(XMConvertToRadians(hk_angleForYRotation));
        XMVECTOR init  = XMVectorSet(10.0f, 0.0f, 0.0f, 1.0f);
        animatedLightPos = XMVector4Transform(init, rot);
    }
    else if (hk_keyPressed == 3)
    {
        XMMATRIX rot   = XMMatrixRotationZ(XMConvertToRadians(hk_angleForZRotation));
        XMVECTOR init  = XMVectorSet(0.0f, 10.0f, 0.0f, 1.0f);
        animatedLightPos = XMVector4Transform(init, rot);
    }
    else
    {
        // default position from OpenGL initialization
        animatedLightPos = XMVectorSet(lightPosition[0], lightPosition[1], lightPosition[2], lightPosition[3]);
    }
	
	XMMATRIX viewMatrix = XMMatrixIdentity();
	for (int i = 0; i < 24; i++)
    {
        // Build world matrix: translate to grid position, then scale down
        // (mirrors: translationMatrix * scale(0.4, 0.4, 0.4) in OpenGL display)
		XMMATRIX worldMatrix = XMMatrixIdentity();
		XMMATRIX translationMatrix = XMMatrixIdentity();
        translationMatrix =
             XMMatrixTranslation(
                sphereTranslations[i][0],
                sphereTranslations[i][1],
                sphereTranslations[i][2]);
        worldMatrix = XMMatrixScaling(0.4f, 0.4f, 0.4f) * translationMatrix;	
 
        CBUFFER constantBuffer;
        ZeroMemory((void*)&constantBuffer, sizeof(CBUFFER));
 		constantBuffer.WorldMatrix      = worldMatrix;
        constantBuffer.ViewMatrix       = viewMatrix;
        constantBuffer.ProjectionMatrix = perspectiveProjectionMatrix;
 
        if (bLight == TRUE)
        {
            constantBuffer.LKeyPressed = 1;
            constantBuffer.La = XMVectorSet(lightAmbient[0],  lightAmbient[1],  lightAmbient[2],  lightAmbient[3]);
            constantBuffer.Ld = XMVectorSet(lightDiffused[0], lightDiffused[1], lightDiffused[2], lightDiffused[3]);
            constantBuffer.Ls = XMVectorSet(lightSpecular[0], lightSpecular[1], lightSpecular[2], lightSpecular[3]);
            constantBuffer.Ka = XMVectorSet(materialAmbient[i][0],   materialAmbient[i][1],   materialAmbient[i][2],   materialAmbient[i][3]);
            constantBuffer.Kd = XMVectorSet(materialDiffused[i][0],  materialDiffused[i][1],  materialDiffused[i][2],  materialDiffused[i][3]);
            constantBuffer.Ks = XMVectorSet(materialSpecular[i][0],  materialSpecular[i][1],  materialSpecular[i][2],  materialSpecular[i][3]);
            constantBuffer.LightPosition = animatedLightPos;
            constantBuffer.MaterialShininess = materialShininess[i];
        }
        else
        {
            constantBuffer.LKeyPressed = 0;
        }
 
        gpID3D11DeviceContext->UpdateSubresource(
            gpID3D11Buffer_ConstantBuffer, 0, NULL, &constantBuffer, 0, 0);
 
        // Draw this sphere's indices
        gpID3D11DeviceContext->DrawIndexed(gNumElements, 0, 0);
    }
	
    //present the swap chain buffer to swap chain
    //swap buffers
    gpIDXGISwapChain->Present(0,0);
}

void update(void)
{
	//code
	if (bLight == TRUE)
    {
        if (hk_keyPressed == 1)      hk_angleForXRotation += 0.05f;
        else if (hk_keyPressed == 2) hk_angleForYRotation += 0.05f;
        else if (hk_keyPressed == 3) hk_angleForZRotation += 0.05f;
 
        if (hk_angleForXRotation >= 360.0f) hk_angleForXRotation -= 360.0f;
        if (hk_angleForYRotation >= 360.0f) hk_angleForYRotation -= 360.0f;
        if (hk_angleForZRotation >= 360.0f) hk_angleForZRotation -= 360.0f;
    }
}

void uninitialize(void)
{
	//function declaration
	void toggleFullScreen(void);

    // if fullscreen restore to normal before exiting
	if (gbFullScreen == TRUE)
	{
		toggleFullScreen();
		gbFullScreen = FALSE;
	}
	if(gpID3D11Buffer_ConstantBuffer) {
		gpID3D11Buffer_ConstantBuffer->Release();
        gpID3D11Buffer_ConstantBuffer = NULL;
	}
	if (gpID3D11Buffer_IndexBuffer)	{
		gpID3D11Buffer_IndexBuffer->Release();
		gpID3D11Buffer_IndexBuffer = NULL;
	}
	if(gpID3D11Buffer_PositionBuffer) {
		gpID3D11Buffer_PositionBuffer->Release();
        gpID3D11Buffer_PositionBuffer = NULL;
	}
	if(gpID3D11DepthStencilView) {
		gpID3D11DepthStencilView->Release();
		gpID3D11DepthStencilView = NULL;
	}
	//release render target view
    if(gpID3D11RenderTargetView) {
        gpID3D11RenderTargetView->Release();
        gpID3D11RenderTargetView = NULL;
    }
    //release device context
    if(gpID3D11DeviceContext) {
        gpID3D11DeviceContext->Release();
        gpID3D11DeviceContext = NULL;
    }
    //release swap chain
    if(gpIDXGISwapChain) {
        gpIDXGISwapChain->Release();
        gpIDXGISwapChain = NULL;
    }
    //release device
    if(gpID3D11Device) {
        gpID3D11Device->Release();
        gpID3D11Device = NULL;
    }

	//close the file
	if (gpFile)
	{
        gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "Program terminated successfully!");
		fclose(gpFile);
		gpFile = NULL;
	}
}

