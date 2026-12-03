#include<stdio.h>

int main(void)
{
	//variable declaration
	float fArray_hk[10];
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
	printf("Elements of the float array : \n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("fArray_hk[%d] = %f\n", i_hk, fArray_hk[i_hk]);

	printf("\n\n");
	printf("Elements of the float array :\n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("fArray_hk[%d] = %f\t\t Address = %p\n", i_hk, fArray_hk[i_hk], &fArray_hk[i_hk]);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}