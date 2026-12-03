#include<stdio.h>
#include<stdlib.h>

#define INT_SIZE sizeof(int)
#define FLOAT_SIZE sizeof(float)
#define DOUBLE_SIZE sizeof(double)
#define CHAR_SIZE sizeof(char)

int main(void)
{
	//variable declaration
	int* ptr_iArray_hk = NULL;
	unsigned int intArrayLength_hk = 0;

	float* ptr_fArray_hk = NULL;
	unsigned int floatArrayLength_hk = 0;

	double* ptr_dArray_hk = NULL;
	unsigned int doubleArrayLength_hk = 0;

	char* ptr_cArray_hk = NULL;
	unsigned int charArrayLength_hk = 0;

	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//*************Memory allocation*****************

	//Integer array
	printf("Enter the number of elements you want in integer array : \n");
	scanf("%u", &intArrayLength_hk);

	ptr_iArray_hk = (int*)malloc(INT_SIZE * intArrayLength_hk);
	if (ptr_iArray_hk == NULL)
	{
		printf("Memory allocation for integer array has failed!!");
		exit(0);
	}
	else
	{
		printf("Memory allocation of the integer array has succeeded!!\n");
	}

	printf("Enter %d elements for the integer array : \n", intArrayLength_hk);
	for (i_hk = 0; i_hk < intArrayLength_hk; i_hk++)
		scanf("%d", (ptr_iArray_hk + i_hk));

	//Float array
	printf("\n\n");
	printf("Enter the number of elements you want in float array : \n");
	scanf("%u", &floatArrayLength_hk);

	ptr_fArray_hk = (float*)malloc(FLOAT_SIZE * floatArrayLength_hk);
	if (ptr_fArray_hk == NULL)
	{
		printf("Memory allocation for float array has failed!!");
		exit(0);
	}
	else
	{
		printf("Memory allocation of the float array has succeeded!!\n");
	}

	printf("Enter %d elements for the float array : \n", floatArrayLength_hk);
	for (i_hk = 0; i_hk < floatArrayLength_hk; i_hk++)
		scanf("%f", (ptr_fArray_hk + i_hk));

	//Double array
	printf("\n\n");
	printf("Enter the number of elements you want in double array : \n");
	scanf("%u", &doubleArrayLength_hk);

	ptr_dArray_hk = (double*)malloc(DOUBLE_SIZE * doubleArrayLength_hk);
	if (ptr_dArray_hk == NULL)
	{
		printf("Memory allocation for double array has failed!!");
		exit(0);
	}
	else
	{
		printf("Memory allocation of the double array has succeeded!!\n");
	}

	printf("Enter %d elements for the double array : \n", doubleArrayLength_hk);
	for (i_hk = 0; i_hk < doubleArrayLength_hk; i_hk++)
		scanf("%lf", (ptr_dArray_hk + i_hk));

	//Char array
	printf("\n\n");
	printf("Enter the number of elements you want in character array : \n");
	scanf("%u", &charArrayLength_hk);

	ptr_cArray_hk = (char*)malloc(CHAR_SIZE * charArrayLength_hk);
	if (ptr_cArray_hk == NULL)
	{
		printf("Memory allocation for character array has failed!!");
		exit(0);
	}
	else
	{
		printf("Memory allocation of the character array has succeeded!!\n");
	}

	printf("Enter %d elements for the character array : \n", charArrayLength_hk);
	for (i_hk = 0; i_hk < charArrayLength_hk; i_hk++)
		scanf("%c", (ptr_cArray_hk + i_hk));

	//****************Displaying of arrays*************

	//Integer array
	printf("\n\n");
	printf("The integer array entered by you and consisting of %d elements is\n", intArrayLength_hk);
	for (i_hk = 0; i_hk < intArrayLength_hk; i_hk++)
	{
		printf("%d\t\t at address : %p\n", *(ptr_iArray_hk + i_hk), (ptr_iArray_hk + i_hk));
	}

	//Float array
	printf("\n\n");
	printf("The float array entered by you and consisting of %d elements is\n", floatArrayLength_hk);
	for (i_hk = 0; i_hk < floatArrayLength_hk; i_hk++)
	{
		printf("%f\t\t at address : %p\n", *(ptr_fArray_hk + i_hk), (ptr_fArray_hk + i_hk));
	}

	//Double array
	printf("\n\n");
	printf("The double array entered by you and consisting of %d elements is\n", doubleArrayLength_hk);
	for (i_hk = 0; i_hk < doubleArrayLength_hk; i_hk++)
	{
		printf("%lf\t\t at address : %p\n", *(ptr_dArray_hk + i_hk), (ptr_dArray_hk + i_hk));
	}

	//Char array
	printf("\n\n");
	printf("The char array entered by you and consisting of %d elements is\n", charArrayLength_hk);
	for (i_hk = 0; i_hk < charArrayLength_hk; i_hk++)
	{
		printf("%c\t\t at address : %p\n", *(ptr_cArray_hk + i_hk), (ptr_cArray_hk + i_hk));
	}

	//****************Freeing memory*****************

	//Char array
	if (ptr_cArray_hk)
	{
		free(ptr_cArray_hk);
		ptr_cArray_hk = NULL;
		printf("\n\nMemory occupied by character array, deallocated successfully!!");
	}

	//Double array
	if (ptr_dArray_hk)
	{
		free(ptr_dArray_hk);
		ptr_dArray_hk = NULL;
		printf("\n\nMemory occupied by double array, deallocated successfully!!");
	}

	//Float array
	if (ptr_fArray_hk)
	{
		free(ptr_fArray_hk);
		ptr_fArray_hk = NULL;
		printf("\n\nMemory occupied by float array, deallocated successfully!!");
	}

	//Integer array
	if (ptr_iArray_hk)
	{
		free(ptr_iArray_hk);
		ptr_iArray_hk = NULL;
		printf("\n\nMemory occupied by integer array, deallocated successfully!!");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}