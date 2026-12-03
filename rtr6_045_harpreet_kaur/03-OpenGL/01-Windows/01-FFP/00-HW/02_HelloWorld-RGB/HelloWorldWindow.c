// win32 headers
#include<windows.h>
#include<stdio.h>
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
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("RTR2024-045");

	//code
	//window class initialization
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc; //function pointer
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH); //return value typecasted to hbrush type
	wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

	//registration of window class, same as glutInit()
	RegisterClassEx(&wndclass);

	//create window
	hwnd = CreateWindow(szAppName, //window class name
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
	if (hwnd == NULL)
	{
		printf("Create window failed! Exiting");
		exit(0);
	}

	//show window
	ShowWindow(hwnd, iCmdShow);

	//paint the background of the window
	UpdateWindow(hwnd);

	//message loop- heart of the application, same as glutMainLoop()
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return ((int)msg.wParam);
}

//callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{

	//variable declaration 
	HDC hdc; //handle to device context
	PAINTSTRUCT ps; //paint structure, 6 members, 3 members reserved for OS
	RECT rc; //rect is a structure, left, top, right, bottom
	TCHAR str[] = TEXT("Hello World!");

	static int iPaintFlag = -1;

	//code
	switch (iMsg)
	{
		//mesagehandler, messagelistener, eventlistener
	case WM_LBUTTONDOWN: //hello world on left click
	case WM_PAINT:
		GetClientRect(hwnd, &rc);
		//hdc = GetDC(hwnd); //normal specialist
		hdc = BeginPaint(hwnd, &ps); //special specialist
		SetBkColor(hdc, RGB(0, 0, 0)); //text background black
		SetTextColor(hdc, RGB(0, 255, 0)); //text color
		DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER); //-1= show full text
		//ReleaseDC(hwnd, hdc); //for GetDC
		EndPaint(hwnd, &ps);
		break;

	//case WM_PAINT:
	//	GetClientRect(hwnd, &rc);
	//	hdc = BeginPaint(hwnd, &ps); //special specialist
	//	SetBkColor(hdc, RGB(0, 0, 0)); //text background black
	//	if (iPaintFlag == 1)
	//	{
	//		SetTextColor(hdc, RGB(255, 0, 0)); //text color
	//	}
	//	else if (iPaintFlag == 2)
	//	{
	//		SetTextColor(hdc, RGB(0, 255, 0)); //text color
	//	}
	//	else if (iPaintFlag == 3)
	//	{
	//		SetTextColor(hdc, RGB(0, 0, 255)); //text color
	//	}
	//	else if (iPaintFlag == 4)
	//	{
	//		SetTextColor(hdc, RGB(255, 255, 0)); //text color
	//	}
	//	else if (iPaintFlag == 5)
	//	{
	//		SetTextColor(hdc, RGB(0, 255, 255)); //text color
	//	}
	//	else if (iPaintFlag == 6)
	//	{
	//		SetTextColor(hdc, RGB(255, 0, 255)); //text color
	//	}
	//	else if (iPaintFlag == 7)
	//	{
	//		SetTextColor(hdc, RGB(255, 255, 255)); //text color
	//	}
	//	DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER); //-1= show full text
	//	EndPaint(hwnd, &ps);
	//	break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'R':
		case 'r':
			iPaintFlag = 1;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'G':
		case 'g':
			iPaintFlag = 2;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'B':
		case 'b':
			iPaintFlag = 3;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'Y':
		case 'y':
			iPaintFlag = 4;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'C':
		case 'c':
			iPaintFlag = 5;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'M':
		case 'm':
			iPaintFlag = 6;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		case 'W':
		case 'w':
			iPaintFlag = 7;
			InvalidateRect(hwnd, NULL, TRUE);
			break;
		default:
			break;
		}
		break;
	case WM_DESTROY:   //glutLeaveMainLoop()
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}
