#include<stdio.h>
#include<math.h> //for ceil
//d3d11 related headers
#include<d3d11.h>

#pragma comment(lib,"dxgi.lib") //directx graphics interface
#pragma comment(lib,"d3d11.lib")

//variables for File I/O
char gszLogFileName[] = "Log.txt";
FILE* gpFile = NULL;

int main(void) {
    //variable declarations
    IDXGIFactory* pIDxgiFactory = NULL;
    IDXGIAdapter* pIDxgiAdapter = NULL;
    DXGI_ADAPTER_DESC dxgiAdapterDesc;
    HRESULT hr = S_OK; //success ok
    char str[255];

    //code
    //create File and check if created
	gpFile = fopen(gszLogFileName, "w");
	if (gpFile == NULL)
	{
		printf("Log file creation failed!\n");
		exit(0); 
	}
	else
	{
		fprintf(gpFile, "Program started successfully!\n");
	}

    hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)&pIDxgiFactory);
    if (FAILED(hr)) {
        fprintf(gpFile, "CreateDXGIFactory() failed for %d!\n", hr);
        goto cleanup;
    }
    //from factory get adapter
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
    cleanup:
    if(pIDxgiAdapter) {
        pIDxgiAdapter->Release();
        pIDxgiAdapter = NULL;
    }
    if(pIDxgiFactory) {
        pIDxgiFactory->Release();
        pIDxgiFactory = NULL;
    }
    if (gpFile)
	{
		fprintf(gpFile, "Program terminated successfully!");
		fclose(gpFile);
		gpFile = NULL;
	}

    return 0;
}