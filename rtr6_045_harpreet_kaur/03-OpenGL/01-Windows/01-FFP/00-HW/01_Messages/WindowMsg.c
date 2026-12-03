#include<stdio.h>
// win32 headers
#include<windows.h>
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Entrypoint function- similar to int main()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//variable declarations
	WNDCLASSEX hk_wndclass;
	HWND hk_hwnd;
	MSG hk_msg; 
	TCHAR hk_szAppName[] = TEXT("RTR2024-045");

	//code
	//window class initialization
	hk_wndclass.cbSize = sizeof(WNDCLASSEX);
	hk_wndclass.style = CS_HREDRAW | CS_VREDRAW;
	hk_wndclass.cbClsExtra = 0;
	hk_wndclass.cbWndExtra = 0;
	hk_wndclass.lpfnWndProc = WndProc; //function pointer
	hk_wndclass.hInstance = hInstance;
	hk_wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH); //return value typecasted to hbrush type
	hk_wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	hk_wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	hk_wndclass.lpszClassName = hk_szAppName;
	hk_wndclass.lpszMenuName = NULL;
	hk_wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

	//registration of window class, same as glutInit()
	RegisterClassEx(&hk_wndclass);

	//create window
	hk_hwnd = CreateWindow(hk_szAppName, //window class name
						TEXT("Harpreet Kaur"), //glutCreateWindow window name parameter
						WS_OVERLAPPEDWINDOW, //type DWORD double word, 
						CW_USEDEFAULT, //glutInitWindowPosition() parameter
						CW_USEDEFAULT, //glutInitWindowPosition() parameter
						CW_USEDEFAULT, //width of window, glutInitWindowSize()
						CW_USEDEFAULT, //height of window
						NULL, 
						NULL, 
						hInstance, 
						NULL);
	if (hk_hwnd == NULL)
	{
		printf("Create window failed! Exiting");
		exit(0);
	}

	//show window
	ShowWindow(hk_hwnd, iCmdShow);

	//paint the background of the window
	UpdateWindow(hk_hwnd);

	//message loop- heart of the application, same as glutMainLoop()
	while (GetMessage(&hk_msg, NULL, 0, 0))
	{
		TranslateMessage(&hk_msg);
		DispatchMessage(&hk_msg);
	}

	return ((int)hk_msg.wParam);
}

//callback function
LRESULT CALLBACK WndProc(HWND hk_hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	//code
	switch (iMsg)
	{
	//mesagehandler, messagelistener, eventlisteners
	case WM_CREATE: 
		MessageBox(hk_hwnd, TEXT("This is the first message!"), TEXT("WM_CREATE"), MB_OK);
		break;
	case WM_SIZE:
		MessageBox(hk_hwnd, TEXT("Window size is changed!"), TEXT("WM_SIZE"), MB_OK);
		break;
	case WM_MOVE:
		MessageBox(hk_hwnd, TEXT("Window is moved!"), TEXT("WM_MOVE"), MB_OK);
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			MessageBox(hk_hwnd, TEXT("Escape key is pressed!"), TEXT("WM_KEYDOWN"), MB_OK);
			break;
		default: 
			break;
		}
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'F':
			MessageBox(hk_hwnd, TEXT("F key is pressed!"), TEXT("WM_CHAR"), MB_OK);
			break;
		case 'f':
			MessageBox(hk_hwnd, TEXT("f key is pressed!"), TEXT("WM_CHAR"), MB_OK);
			break;
		default:
			break;
		}
		break;
	case WM_LBUTTONDOWN:
		MessageBox(hk_hwnd, TEXT("Left mouse button is clicked!"), TEXT("WM_LBUTTONDOWN"), MB_OK);
		break;
	case WM_CLOSE:
		MessageBox(hk_hwnd, TEXT("Window is closing!"), TEXT("WM_CLOSE"), MB_OK);
		DestroyWindow(hk_hwnd);
		break;
	//glutLeaveMainLoop()
	case WM_DESTROY: 
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hk_hwnd, iMsg, wParam, lParam));
}
