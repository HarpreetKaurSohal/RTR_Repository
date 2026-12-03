#include<stdio.h>

int main(void)
{
	//variable declaration
	char cArray_hk[10];
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		cArray_hk[i_hk] = (char)(i_hk + 65);
	}
	printf("Elements of the character array : \n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("cArray_hk[%d] = %c\n", i_hk, cArray_hk[i_hk]);

	printf("\n\n");
	printf("Elements of the character array :\n");
	for (i_hk = 0; i_hk < 10; i_hk++)
		printf("cArray_hk[%d] = %c\t\t Address = %p\n", i_hk, cArray_hk[i_hk], &cArray_hk[i_hk]);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}