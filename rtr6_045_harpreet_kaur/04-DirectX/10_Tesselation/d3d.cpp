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
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

#pragma comment(lib,"dxgi.lib") //directx graphics interface
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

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
ID3D11HullShader* gpID3D11HullShader = NULL;
ID3D11DomainShader* gpID3D11DomainShader = NULL;
ID3D11Buffer* gpID3D11Buffer_PositionBuffer = NULL; //vbo
ID3D11Buffer* gpID3D11Buffer_ConstantBuffer_HullShader = NULL; //TCS- Tesselation Control
ID3D11Buffer* gpID3D11Buffer_ConstantBuffer_DomainShader = NULL; //TES-Tesselation evaluation
ID3D11Buffer* gpID3D11Buffer_ConstantBuffer_PixelShader = NULL; 
ID3D11InputLayout* gpID3D11InputLayout = NULL;

struct CBUFFER_HULL_SHADER { //structure of ConstantBuffer must be multiple of 16 or >= 16, thats why we cant use two seperate floats (8 bytes), 8 bytes unused is passed to complete the rule of >=16
	XMVECTOR Hull_Constant_Function_Params; //numOfLineSegmentsUniform and numOfLineStripsUniform parallel mapped in directX
};
struct CBUFFER_DOMAIN_SHADER {
	XMMATRIX WorldViewProjectionMatrix; //parallel to mvpMatrixUniform
};
struct CBUFFER_PIXEL_SHADER {
	XMVECTOR lineColor; //parallel to lineColorUniform
};

XMMATRIX perspectiveProjectionMatrix;

unsigned int uiNumOfLineSegments = 1;

float clearColor[4];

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
		case VK_UP:
			uiNumOfLineSegments++;
			if (uiNumOfLineSegments >= 30) uiNumOfLineSegments = 30;
			break;
		case VK_DOWN: 
			uiNumOfLineSegments--;
			if (uiNumOfLineSegments <= 0) uiNumOfLineSegments = 1;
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
		"struct Vertex_Output\n" \
		"{\n" \
			"float4 position : POSITION;\n" \
		"};\n" \
		"Vertex_Output main(float2 pos : POSITION) \n" \
		"{\n" \
			"Vertex_Output output; \n" \
			"output.position = float4(pos, 0.0f, 1.0f); \n" \
			"return output;\n" \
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
			pID3DBlob_error->Release();
			pID3DBlob_error = NULL;
		}
        fclose(gpFile);		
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

	//HULL SHADER
	// *******************************************
	//HLSL
	const char* hullShaderSourceCode = 
		"cbuffer ConstantBuffer\n" \
		"{\n" \
			"float4 hull_constant_function_params;\n" \
		"}\n" \
		"struct Vertex_Output\n" \
		"{\n" \
			"float4 position : POSITION;\n" \
		"};\n" \
		"struct Hull_Constant_Output\n" \
		"{\n" \
			"float edges[2] : SV_TESSFACTOR;\n" \
		"};\n" \
		"struct Hull_Output\n" \
		"{\n" \
			"float4 position : POSITION;\n" \
		"};\n" \
		"Hull_Constant_Output hull_constant_function(void) {\n" \
		"Hull_Constant_Output hullOutput;\n" \
		"float numOfStrips = hull_constant_function_params[0];\n" \
		"float numOfSegments = hull_constant_function_params[1];\n" \
		"hullOutput.edges[0] = numOfStrips;\n" \
		"hullOutput.edges[1] = numOfSegments;\n" \
		"return hullOutput;\n" \
		"}\n" \
		"[domain(\"isoline\")]\n" \
		"[partitioning(\"integer\")]\n" \
		"[outputtopology(\"line\")]\n" \
		"[outputcontrolpoints(4)]\n" \
		"[patchconstantfunc(\"hull_constant_function\")]\n" \
		"Hull_Output main(InputPatch<Vertex_Output, 4> inputPatch, uint i : SV_OUTPUTCONTROLPOINTID) \n" \
		"{\n" \
			"Hull_Output output; \n" \
			"output.position = inputPatch[i].position; \n" \
			"return output;\n" \
		"}\n";

	ID3DBlob* pID3DBlob_HullShaderCode = NULL;
	pID3DBlob_error = NULL;

	//1: compile above shader
	hr = D3DCompile(
		hullShaderSourceCode, //shader source
		lstrlenA(hullShaderSourceCode) + 1, //shader length
		"HS", // type/preamble (VS=vertex shader)
		NULL, //using macros in shader?
		D3D_COMPILE_STANDARD_FILE_INCLUDE, //using #includes in shader?
		"main", //name of main function
		"hs_5_0", //shader model 
		0, //if normal compilation then pass 0
		0, //using effects then pass its constant?
		&pID3DBlob_HullShaderCode, //compiled shader binary blob
		&pID3DBlob_error //error blob, if error.
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		if(pID3DBlob_error != NULL) {
			fprintf(gpFile, "D3DCompile() for hull shader failed with error %s!\n", (char *)pID3DBlob_error->GetBufferPointer());
			pID3DBlob_error->Release();
			pID3DBlob_error = NULL;
		}
        fclose(gpFile);		
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "D3DCompile() for hull shader succeded!\n");
        fclose(gpFile);
	}

	//2: create hull shader object using above compiled shader code
	hr = gpID3D11Device->CreateHullShader(
		pID3DBlob_HullShaderCode->GetBufferPointer(),
		pID3DBlob_HullShaderCode->GetBufferSize(),
		NULL,
		&gpID3D11HullShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateHullShader() for hull shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateHullShader() for hull shader succeded!\n");
        fclose(gpFile);
	}

	//3: set this hull shader in pipeline
	gpID3D11DeviceContext->HSSetShader(
		gpID3D11HullShader,
		NULL,
		0
	);

	//DOMAIN SHADER
	// *******************************************
	//HLSL
	const char* domainShaderSourceCode = 
		"cbuffer ConstantBuffer\n" \
		"{\n" \
			"float4x4 worldViewProjectionMatrix;\n" \
		"}\n" \
		"struct Hull_Constant_Output\n" \
		"{\n" \
			"float edges[2] : SV_TESSFACTOR;\n" \
		"};\n" \
		"struct Hull_Output\n" \
		"{\n" \
			"float4 position : POSITION;\n" \
		"};\n" \
		"struct Domain_Output\n" \
		"{\n" \
			"float4 position : SV_POSITION;\n" \
		"};\n" \
		"[domain(\"isoline\")]\n" \
		"Domain_Output main(Hull_Constant_Output input, OutputPatch<Hull_Output, 4> outputPatch, float2 tessCoord : SV_DOMAINLOCATION) \n" \
		"{\n" \
			"Domain_Output output; \n" \
			"float3 p0 = outputPatch[0].position.xyz;\n" \
			"float3 p1 = outputPatch[1].position.xyz;\n" \
			"float3 p2 = outputPatch[2].position.xyz;\n" \
			"float3 p3 = outputPatch[3].position.xyz;\n" \
			"float3 p = p0 * (1 - tessCoord.x) * (1 - tessCoord.x) * (1 - tessCoord.x) + p1 * 3 * (tessCoord.x) * (1 - tessCoord.x) * (1 - tessCoord.x) + p2 * 3 * (tessCoord.x) * (tessCoord.x) * (1 - tessCoord.x) + p3 * (tessCoord.x) * (tessCoord.x) * (tessCoord.x);\n" \
			"output.position = mul(worldViewProjectionMatrix, float4(p, 1.0f)); \n" \
			"return output;\n" \
		"}\n";

	ID3DBlob* pID3DBlob_DomainShaderCode = NULL;
	pID3DBlob_error = NULL;

	//1: compile above shader
	hr = D3DCompile(
		domainShaderSourceCode, //shader source
		lstrlenA(domainShaderSourceCode) + 1, //shader length
		"DS", // type/preamble (VS=vertex shader)
		NULL, //using macros in shader?
		D3D_COMPILE_STANDARD_FILE_INCLUDE, //using #includes in shader?
		"main", //name of main function
		"ds_5_0", //shader model 
		0, //if normal compilation then pass 0
		0, //using effects then pass its constant?
		&pID3DBlob_DomainShaderCode, //compiled shader binary blob
		&pID3DBlob_error //error blob, if error.
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		if(pID3DBlob_error != NULL) {
			fprintf(gpFile, "D3DCompile() for domain shader failed with error %s!\n", (char *)pID3DBlob_error->GetBufferPointer());
			pID3DBlob_error->Release();
			pID3DBlob_error = NULL;
		}
        fclose(gpFile);		
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "D3DCompile() for domain shader succeded!\n");
        fclose(gpFile);
	}

	//2: create domain shader object using above compiled shader code
	hr = gpID3D11Device->CreateDomainShader(
		pID3DBlob_DomainShaderCode->GetBufferPointer(),
		pID3DBlob_DomainShaderCode->GetBufferSize(),
		NULL,
		&gpID3D11DomainShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateDomainShader() for domain shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateDomainShader() for domain shader succeded!\n");
        fclose(gpFile);
	}

	//3: set this domain shader in pipeline
	gpID3D11DeviceContext->DSSetShader(
		gpID3D11DomainShader,
		NULL,
		0
	);

	//PIXEL SHADER
	// *******************************************
	const char* pixelShaderSourceCode = 
		"cbuffer ConstantBuffer\n" \
		"{\n" \
			"float4 lineColor;\n" \
		"}\n" \
		"float4 main(void) : SV_TARGET \n" \
		"{\n" \
			"float4 color = lineColor;\n" \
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
			pID3DBlob_error->Release();
			pID3DBlob_error = NULL;
		}
        fclose(gpFile);		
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
	D3D11_INPUT_ELEMENT_DESC d3d11InputElementDesc;
	ZeroMemory((void*)&d3d11InputElementDesc, sizeof(D3D11_INPUT_ELEMENT_DESC));
	d3d11InputElementDesc.SemanticName = "POSITION";
	d3d11InputElementDesc.SemanticIndex = 0;
	d3d11InputElementDesc.Format = DXGI_FORMAT_R32G32_FLOAT;
	d3d11InputElementDesc.InputSlot = 0;
	d3d11InputElementDesc.AlignedByteOffset = 0;
	d3d11InputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	d3d11InputElementDesc.InstanceDataStepRate = 0;

	//create input layout based on above structure
	hr = gpID3D11Device->CreateInputLayout(
		&d3d11InputElementDesc,
		1,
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
		if(pID3DBlob_DomainShaderCode) {
			pID3DBlob_DomainShaderCode->Release();
			pID3DBlob_DomainShaderCode = NULL;
		}
		if(pID3DBlob_HullShaderCode) {
			pID3DBlob_HullShaderCode->Release();
			pID3DBlob_HullShaderCode = NULL;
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
	if(pID3DBlob_DomainShaderCode) {
		pID3DBlob_DomainShaderCode->Release();
		pID3DBlob_DomainShaderCode = NULL;
	}
	if(pID3DBlob_HullShaderCode) {
		pID3DBlob_HullShaderCode->Release();
		pID3DBlob_HullShaderCode = NULL;
	}
	
	//********************************************************/
	//declare our triangle data
	//Create buffer for vertex data
	const float line_position[] =
	{
		-1.0f, -1.0f,
		-0.5f, 1.0f,
		0.5f, -1.0f, 
		1.0f, 1.0f
	};
	D3D11_BUFFER_DESC d3d11BufferDesc;
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = sizeof(float) * _ARRAYSIZE(line_position);
	d3d11BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	//introduce sub resource of the buffer for vertex data
	D3D11_SUBRESOURCE_DATA d3d11SubresourceData;
	ZeroMemory((void*)&d3d11SubresourceData, sizeof(D3D11_SUBRESOURCE_DATA));
	d3d11SubresourceData.pSysMem = line_position;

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

	//now create constant buffer for hull shader
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = sizeof(CBUFFER_HULL_SHADER);
	d3d11BufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		NULL,
		&gpID3D11Buffer_ConstantBuffer_HullShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- hull shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- hull shader succeded!\n");
        fclose(gpFile);
	}

	//set this empty constant buffer in pipeline
	gpID3D11DeviceContext->HSSetConstantBuffers(
		0,
		1,
		&gpID3D11Buffer_ConstantBuffer_HullShader
	);

	//now create constant buffer for domain shader
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = sizeof(CBUFFER_DOMAIN_SHADER);
	d3d11BufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		NULL,
		&gpID3D11Buffer_ConstantBuffer_DomainShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- domain shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- domain shader succeded!\n");
        fclose(gpFile);
	}

	//set this empty constant buffer in pipeline
	gpID3D11DeviceContext->DSSetConstantBuffers(
		0,
		1,
		&gpID3D11Buffer_ConstantBuffer_DomainShader
	);

	//now create constant buffer for pixel shader
	ZeroMemory((void*)&d3d11BufferDesc, sizeof(D3D11_BUFFER_DESC));
	d3d11BufferDesc.Usage = D3D11_USAGE_DEFAULT; //gl_static_draw
	d3d11BufferDesc.ByteWidth = sizeof(CBUFFER_PIXEL_SHADER);
	d3d11BufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	hr = gpID3D11Device->CreateBuffer(
		&d3d11BufferDesc,
		NULL,
		&gpID3D11Buffer_ConstantBuffer_PixelShader
	);
	if (FAILED(hr))
    {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- pixel shader failed!\n");
        fclose(gpFile);
		return hr;
    } else {
		gpFile = fopen(gszLogFileName, "a+");
		fprintf(gpFile, "CreateBuffer() for constant buffer- pixel shader succeded!\n");
        fclose(gpFile);
	}

	//set this empty constant buffer in pipeline
	gpID3D11DeviceContext->PSSetConstantBuffers(
		0,
		1,
		&gpID3D11Buffer_ConstantBuffer_PixelShader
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
        // pID3D11Texture2D_DepthStencilBuffer->Release();
        // pID3D11Texture2D_DepthStencilBuffer = NULL;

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
	UINT stride = sizeof(float) * 2;
	UINT offset = 0;

	gpID3D11DeviceContext->IASetVertexBuffers(
		0,
		1,
		&gpID3D11Buffer_PositionBuffer,
		&stride,
		&offset
	);

	//set primitive topology
	gpID3D11DeviceContext->IASetPrimitiveTopology(
		D3D11_PRIMITIVE_TOPOLOGY_4_CONTROL_POINT_PATCHLIST
	);

	//transformation
	XMMATRIX worldMatrix = XMMatrixIdentity();
	XMMATRIX viewMatrix = XMMatrixIdentity();
	XMMATRIX wvpMatrix = XMMatrixIdentity();

	worldMatrix = XMMatrixTranslation(0.0f, 0.0f, 3.0f);
	wvpMatrix = worldMatrix * viewMatrix * perspectiveProjectionMatrix;

	//push wvp matrix into domain shader
	CBUFFER_DOMAIN_SHADER constantBuffer_DomainShader;
	ZeroMemory((void*)&constantBuffer_DomainShader, sizeof(CBUFFER_DOMAIN_SHADER));
	constantBuffer_DomainShader.WorldViewProjectionMatrix = wvpMatrix;

	gpID3D11DeviceContext->UpdateSubresource(
		gpID3D11Buffer_ConstantBuffer_DomainShader,
		0,
		NULL,
		&constantBuffer_DomainShader,
		0,
		0
	);
	
	//push lineStrip and lineSegments into hull shader
	CBUFFER_HULL_SHADER constantBuffer_HullShader;
	ZeroMemory((void*)&constantBuffer_HullShader, sizeof(CBUFFER_HULL_SHADER));
	constantBuffer_HullShader.Hull_Constant_Function_Params = XMVectorSet(1.0f, (FLOAT)uiNumOfLineSegments, 0.0f, 0.0f);

	gpID3D11DeviceContext->UpdateSubresource(
		gpID3D11Buffer_ConstantBuffer_HullShader,
		0,
		NULL,
		&constantBuffer_HullShader,
		0,
		0
	);

	TCHAR str[255];
	wsprintf(str, TEXT("Harpreet Kaur : (numOfLineSegments = %d)"), uiNumOfLineSegments);
	SetWindowText(ghwnd, str);
	
	//push line color into pixel shader
	CBUFFER_PIXEL_SHADER constantBuffer_PixelShader;
	ZeroMemory((void*)&constantBuffer_PixelShader, sizeof(CBUFFER_PIXEL_SHADER));
	constantBuffer_PixelShader.lineColor = XMVectorSet(1.0f, 1.0f, 0.0f, 1.0f);

	gpID3D11DeviceContext->UpdateSubresource(
		gpID3D11Buffer_ConstantBuffer_PixelShader,
		0,
		NULL,
		&constantBuffer_PixelShader,
		0,
		0
	);

	//draw the geometry
	gpID3D11DeviceContext->Draw(4, 0);

    //present the swap chain buffer to swap chain
    //swap buffers
    gpIDXGISwapChain->Present(0,0);
}

void update(void)
{
	//code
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
	if(gpID3D11Buffer_ConstantBuffer_PixelShader) {
		gpID3D11Buffer_ConstantBuffer_PixelShader->Release();
        gpID3D11Buffer_ConstantBuffer_PixelShader = NULL;
	}
	if(gpID3D11Buffer_ConstantBuffer_DomainShader) {
		gpID3D11Buffer_ConstantBuffer_DomainShader->Release();
        gpID3D11Buffer_ConstantBuffer_DomainShader = NULL;
	}
	if(gpID3D11Buffer_ConstantBuffer_HullShader) {
		gpID3D11Buffer_ConstantBuffer_HullShader->Release();
        gpID3D11Buffer_ConstantBuffer_HullShader = NULL;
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

