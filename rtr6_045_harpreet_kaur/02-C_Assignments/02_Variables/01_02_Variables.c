#include<stdio.h>

int main(void)
{
	//variable declaration
	int HK_i = 1;
	float HK_f = 3.14f;
	double HK_d = 8.12345;
	char HK_c = 'H';

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("HK_i = %d\n", HK_i);
	printf("HK_f = %f\n", HK_f);
	printf("HK_d = %lf\n", HK_d);
	printf("HK_c = %c\n", HK_c);

	printf("\n\n");

	HK_i = 5;
	HK_f = 9.8f;
	HK_d = 10.00008936;
	HK_c = 'K';

	printf("HK_i = %d\n", HK_i);
	printf("HK_f = %f\n", HK_f);
	printf("HK_d = %lf\n", HK_d);
	printf("HK_c = %c\n", HK_c);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}