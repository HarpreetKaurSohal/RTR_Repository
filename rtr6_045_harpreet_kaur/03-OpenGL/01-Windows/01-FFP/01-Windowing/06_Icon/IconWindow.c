#include<stdio.h>
//icon header
#include "window.h"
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
	hk_wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
	hk_wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	hk_wndclass.lpszClassName = hk_szAppName;
	hk_wndclass.lpszMenuName = NULL;
	hk_wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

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
	//mesagehandler, messagelistener, eventlistener
	case WM_DESTROY: //glutLeaveMainLoop()
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hk_hwnd, iMsg, wParam, lParam));
}
