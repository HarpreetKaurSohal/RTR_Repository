#include<stdio.h>

int main(void)
{
	//variable declaration
	double dArray_hk[10];
	double* ptr_dArray = NULL;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		dArray_hk[i_hk] = (float)(i_hk + 1) * 1.3333333f;
	}
	ptr_dArray = dArray_hk;

	printf("Elements of the double array : \n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("dArray_hk[%d] = %lf\n", i_hk, *(ptr_dArray + i_hk));

	printf("\n\n");
	printf("Elements of the double array :\n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("dArray_hk[%d] = %lf\t\t Address = %p\n", i_hk, *(ptr_dArray + i_hk), (ptr_dArray + i_hk));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}