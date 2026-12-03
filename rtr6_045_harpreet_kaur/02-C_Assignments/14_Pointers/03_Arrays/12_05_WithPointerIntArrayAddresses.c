#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[10];
	int* ptr_iArray = NULL;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		iArray_hk[i_hk] = (i_hk + 1) * 3;
	}
	ptr_iArray = iArray_hk;

	printf("Elements of the integer array : \n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("iArray_hk[%d] = %d\n", i_hk, *(ptr_iArray + i_hk));

	printf("\n\n");
	printf("Elements of the integer array :\n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("iArray_hk[%d] = %d\t\t Address = %p\n", i_hk, *(ptr_iArray + i_hk), (ptr_iArray + i_hk));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}