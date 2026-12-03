#include<stdio.h>

int main(void)
{
	//variable declaration
	float f_hk;
	float f_num_hk = 1.7f; //simply change this value ONLY to get different output

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Printing digits %f to %f: \n\n", f_num_hk, (f_num_hk * 10.0f));

	f_hk = f_num_hk;
	do
	{
		printf("\t%f\n", f_hk);
		f_hk += f_num_hk;
	} while (f_hk <= (f_num_hk * 10.0f));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}