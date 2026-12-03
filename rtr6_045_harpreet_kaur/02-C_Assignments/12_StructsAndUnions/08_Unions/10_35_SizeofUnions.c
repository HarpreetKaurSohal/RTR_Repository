#include<stdio.h>

struct MyStruct 
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

union MyUnion
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//variable declaration
	struct MyStruct s_hk;
	union MyUnion u_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Size of struct = %zu \n", sizeof(s_hk));
	printf("Size of union = %zu \n", sizeof(u_hk));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}