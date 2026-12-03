#include<stdio.h>

//MACRO canstants are used as array size in subscript and as array length
//Hence this program arrays sizes can be simply changed by hanging these following 3 global macro constant values, before compiling, linking and executing the program

#define INT_ARRAY_NUM_ELEMENTS 5
#define FLOAT_ARRAY_NUM_ELEMENTS 3
#define CHAR_ARRAY_NUM_ELEMENTS 15

int main(void)
{
	//variable declaration
	int iArray_hk[INT_ARRAY_NUM_ELEMENTS];
	float fArray_hk[FLOAT_ARRAY_NUM_ELEMENTS];
	char cArray_hk[CHAR_ARRAY_NUM_ELEMENTS];
	int i_hk, num_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//Elements input
	printf("Enter elements for integer array:\n");
	for (i_hk = 0; i_hk < INT_ARRAY_NUM_ELEMENTS; i_hk++)
		scanf("%d", &iArray_hk[i_hk]);

	printf("\n\n");
	printf("Enter elements for floating point array:\n");
	for (i_hk = 0; i_hk < FLOAT_ARRAY_NUM_ELEMENTS; i_hk++)
		scanf("%f", &fArray_hk[i_hk]);

	printf("\n\n");
	printf("Enter elements for character array:\n");
	for (i_hk = 0; i_hk < CHAR_ARRAY_NUM_ELEMENTS; i_hk++)
	{
		cArray_hk[i_hk] = getch();
		printf("%c\n", cArray_hk[i_hk]);
	}

	//Elements output
	printf("Integer array elements by you:\n");
	for (i_hk = 0; i_hk < INT_ARRAY_NUM_ELEMENTS; i_hk++)
		printf("%d\n", iArray_hk[i_hk]);

	printf("\n\n");
	printf("Floating point array elements by you:\n");
	for (i_hk = 0; i_hk < FLOAT_ARRAY_NUM_ELEMENTS; i_hk++)
		printf("%f\n", fArray_hk[i_hk]);

	printf("\n\n");
	printf("Character array elements by you:\n");
	for (i_hk = 0; i_hk < CHAR_ARRAY_NUM_ELEMENTS; i_hk++)
		printf("%c\n", cArray_hk[i_hk]);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}