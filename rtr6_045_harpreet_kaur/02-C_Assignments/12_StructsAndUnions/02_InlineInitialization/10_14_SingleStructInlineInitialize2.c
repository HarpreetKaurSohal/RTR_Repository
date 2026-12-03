#include<stdio.h>

struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};
struct MyData data = { 9, 8.2f, 9.834726, 'H' }; //inline initialization

int main(void)
{
	//code
	//displaying values of the data members of struct 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Data members of struct MyData are: \n");
	printf("i = %d\n", data.i_hk);
	printf("f = %f\n", data.f_hk);
	printf("d = %lf\n", data.d_hk);
	printf("c = %c\n", data.c_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}