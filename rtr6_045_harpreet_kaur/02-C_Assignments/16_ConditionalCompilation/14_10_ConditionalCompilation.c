#include<stdio.h>

#define MY_PI_VERSION 0

#ifdef MY_PI_VERSION
#if MY_PI_VERSION <= 0
	#define MY_PI 3.14
#elif MY_PI_VERSION == 1
#define MY_PI 3.1415
#elif MY_PI_VERSION == 2
#define MY_PI 3.141592
#elif MY_PI_VERSION == 3
#define MY_PI 3.14159265
#elif MY_PI_VERSION == 4
#define MY_PI 3.1415926535
#elif MY_PI_VERSION == 5
#define MY_PI 3.141592653589
#else
#define MY_PI 3.141592653589793
#endif //for if
#endif //for ifdef

#ifndef MY_PI_VERSION
#define MY_PI 0.0
#endif

int main(void)
{
	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Hello World!! \n");
	printf("PI version selected = %d\n", MY_PI_VERSION);
	printf("PI value = %.15lf\n", MY_PI);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}
