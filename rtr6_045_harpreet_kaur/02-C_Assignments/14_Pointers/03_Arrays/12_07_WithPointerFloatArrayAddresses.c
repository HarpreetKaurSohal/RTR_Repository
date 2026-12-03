#include<stdio.h>

int main(void)
{
	//variable declaration
	float fArray_hk[10];
	float* ptr_fArray = NULL;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		fArray_hk[i_hk] = (float)(i_hk + 1) * 1.5f;
	}
	ptr_fArray = fArray_hk;

	printf("Elements of the float array : \n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("fArray_hk[%d] = %f\n", i_hk, *(ptr_fArray + i_hk));

	printf("\n\n");
	printf("Elements of the float array :\n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("fArray_hk[%d] = %f\t\t Address = %p\n", i_hk, *(ptr_fArray + i_hk), (ptr_fArray + i_hk));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}