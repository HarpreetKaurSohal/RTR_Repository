#include<stdlib.h>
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
	struct MyData *pData = NULL;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	pData = (struct MyData*)malloc(sizeof(struct MyData));
	if (pData == NULL)
	{
		printf("Failed to allocate memory to struct MyData!! Exiting now..\n");
		exit(0);
	}
	else
		printf("Successfully allocated memory to struct myData\n\n");

	(*pData).i_hk = 9;
	(*pData).ptr_i_hk = &(*pData).i_hk;

	(*pData).f_hk = 11.45f;
	(*pData).ptr_f_hk = &(*pData).f_hk;

	(*pData).d_hk = 30.86464;
	(*pData).ptr_d_hk = &(*pData).d_hk;

	printf("i_hk = %d\n", *((*pData).ptr_i_hk));
	printf("Address of i_hk = %p\n", (*pData).ptr_i_hk);

	printf("f_hk = %f\n", *((*pData).ptr_f_hk));
	printf("Address of f_hk = %p\n", (*pData).ptr_f_hk);

	printf("d_hk = %lf\n", *((*pData).ptr_d_hk));
	printf("Address of d_hk = %p\n", (*pData).ptr_d_hk);

	if (pData)
	{
		free(pData);
		pData = NULL;
		printf("Memory allocated to struct has been successfully freed!!");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}