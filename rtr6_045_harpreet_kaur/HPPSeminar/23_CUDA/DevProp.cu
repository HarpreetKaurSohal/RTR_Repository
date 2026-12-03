#include <stdio.h>
#include <cuda_runtime.h>

// Function to print CUDA device properties
void PrintCUDADeviceProperties(void);

int main(void)
{
    PrintCUDADeviceProperties();
    return 0;
}

void PrintCUDADeviceProperties(void)
{
    printf("CUDA INFORMATION:\n");
    printf("*************************\n");

    cudaError_t ret_cuda_rt;
    int dev_count;

    // Get the number of CUDA devices
    ret_cuda_rt = cudaGetDeviceCount(&dev_count);
    if (ret_cuda_rt != cudaSuccess)
    {
        printf("CUDA Runtime API Error - cudaGetDeviceCount() Failed Due To %s\n", cudaGetErrorString(ret_cuda_rt));
        return;
    }
    else if (dev_count == 0)
    {
        printf("There Is No CUDA Supported Device On This System.\n");
        return;
    }else{
     printf("Total Number of CUDA Supporting GPU Devices On This System: %d\n", dev_count);

    for (int i = 0; i < dev_count; i++)
    {
        cudaDeviceProp dev_prop;
        int driverVersion = 0, runtimeVersion = 0;

        // Get device properties
        ret_cuda_rt = cudaGetDeviceProperties(&dev_prop, i);
        if (ret_cuda_rt != cudaSuccess)
        {
            printf("%s in %s at line %d\n", cudaGetErrorString(ret_cuda_rt), __FILE__, __LINE__);
            return;
        }

        printf("\n******* CUDA DRIVER AND RUNTIME INFORMATION *******\n");
        cudaDriverGetVersion(&driverVersion);
        cudaRuntimeGetVersion(&runtimeVersion);
        printf("CUDA Driver Version: %d.%d\n", driverVersion / 1000, (driverVersion % 100) / 10);
        printf("CUDA Runtime Version: %d.%d\n", runtimeVersion / 1000, (runtimeVersion % 100) / 10);

        printf("\n********** GPU DEVICE GENERAL INFORMATION ***********\n");
        printf("GPU Device Number: %d\n", i);
        printf("GPU Device Name: %s\n", dev_prop.name);
        printf("GPU Device Compute Capability: %d.%d\n", dev_prop.major, dev_prop.minor);
        printf("GPU Device Clock Rate: %d kHz\n", dev_prop.clockRate);
        printf("GPU Device Type: %s\n", dev_prop.integrated ? "Integrated" : "Discrete");

printf("\n********** GPU DEVICE MEMORY INFORMATION ***********\n");
printf("GPU Device Total Global Memory: %.2f GB (%.0f MB)\n", 
       ((float)dev_prop.totalGlobalMem / 1048576.0f)/ 1024.0f, 
       (float)dev_prop.totalGlobalMem / 1048576.0f, (unsigned long)dev_prop.totalGlobalMem);
printf("GPU Device Constant Memory: %lu Bytes\n", dev_prop.totalConstMem);
printf("GPU Device Shared Memory Per Block: %lu Bytes\n", dev_prop.sharedMemPerBlock);

        printf("\n********** GPU DEVICE MULTIPROCESSOR INFORMATION ***********\n");
        printf("GPU Device Number of Multiprocessors: %d\n", dev_prop.multiProcessorCount);
        printf("GPU Device Number Of Registers Per Block: %d\n", dev_prop.regsPerBlock);

        printf("\n********** GPU DEVICE THREAD INFORMATION ***********\n");
        printf("GPU Device Maximum Number Of Threads Per Multiprocessor: %d\n", dev_prop.maxThreadsPerMultiProcessor);
        printf("GPU Device Maximum Number Of Threads Per Block: %d\n", dev_prop.maxThreadsPerBlock);
        printf("GPU Device Threads in Warp: %d\n", dev_prop.warpSize);
        printf("GPU Device Maximum Thread Dimensions: { %d, %d, %d }\n", dev_prop.maxThreadsDim[0], dev_prop.maxThreadsDim[1], dev_prop.maxThreadsDim[2]);
        printf("GPU Device Maximum Grid Dimensions: { %d, %d, %d }\n", dev_prop.maxGridSize[0], dev_prop.maxGridSize[1], dev_prop.maxGridSize[2]);

        printf("\n********** GPU DEVICE DRIVER INFORMATION ***********\n");
        printf("GPU Device has ECC Support: %s\n", dev_prop.ECCEnabled ? "Enabled" : "Disabled");

        #if defined(WIN32) || defined(_WIN32) || defined(WIN64) || defined(_WIN64)
            printf("GPU Device CUDA Driver Mode (TCC or WDDM): %s\n", dev_prop.tccDriver ? "TCC (Tesla Compute Cluster Driver)" : "WDDM (Windows Display Driver Model)");
        #endif

        printf("**************************************************\n");
    }   
    }
}