#include<stdio.h>

//defining struct
struct MyData
{
	int* ptr_i_hk;
	int i_hk;
	float* ptr_f_hk;
	float f_hk;
	double* ptr_d_hk;
	double d_hk;
};

int main(void)
{
	//variable declaration
	struct MyData data;

	//code
	data.i_hk = 9;
	data.ptr_i_hk = &data.i_hk;

	data.f_hk = 11.45f;
	data.ptr_f_hk = &data.f_hk;

	data.d_hk = 30.86464;
	data.ptr_d_hk = &data.d_hk;

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("i_hk = %d\n", *(data.ptr_i_hk));
	printf("Address of i_hk = %p\n", data.ptr_i_hk);

	printf("f_hk = %f\n", *(data.ptr_f_hk));
	printf("Address of f_hk = %p\n", data.ptr_f_hk);

	printf("d_hk = %lf\n", *(data.ptr_d_hk));
	printf("Address of d_hk = %p\n", data.ptr_d_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}