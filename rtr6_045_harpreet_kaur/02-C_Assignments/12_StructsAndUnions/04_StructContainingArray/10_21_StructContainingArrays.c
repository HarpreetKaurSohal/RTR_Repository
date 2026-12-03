#include<stdio.h>

#define INT_ARRAY_SIZE 10
#define FLOAT_ARRAY_SIZE 5
#define CHAR_ARRAY_SIZE 26

#define NUM_STRINGS 10
#define MAX_CHARACTERS_PER_STRING 20

#define ALPHABET_BEGINNING 65 //'A'

struct MyDataOne
{
	int iArray_hk[INT_ARRAY_SIZE];
	float fArray_hk[FLOAT_ARRAY_SIZE];
};

struct MyDataTwo
{
	char cArray_hk[CHAR_ARRAY_SIZE];
	char strArray[NUM_STRINGS][MAX_CHARACTERS_PER_STRING];
};

int main(void)
{
	//variable declaration
	struct MyDataOne data_one_hk;
	struct MyDataTwo data_two_hk;

	int i_hk;

	//code 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//piece meal initialize
	data_one_hk.fArray_hk[0] = 0.1f;
	data_one_hk.fArray_hk[1] = 1.2f;
	data_one_hk.fArray_hk[2] = 2.3f;
	data_one_hk.fArray_hk[3] = 3.4f;
	data_one_hk.fArray_hk[4] = 4.5f;

	//loop assignment (user input)
	printf("\n\n");
	printf("Enter %d integers : \n", INT_ARRAY_SIZE);
	for (i_hk = 0; i_hk < INT_ARRAY_SIZE; i_hk++)
	{
		scanf("%d", &data_one_hk.iArray_hk[i_hk]);
	}

	//loop assignment (hard coded)
	for (i_hk = 0; i_hk < CHAR_ARRAY_SIZE; i_hk++)
	{
		data_two_hk.cArray_hk[i_hk] = (char)(i_hk + ALPHABET_BEGINNING);
	}

	//piece meal assignment
	strcpy(data_two_hk.strArray[0], "Welcome!");
	strcpy(data_two_hk.strArray[1], "This");
	strcpy(data_two_hk.strArray[2], "is");
	strcpy(data_two_hk.strArray[3], "Astromedicomp's");
	strcpy(data_two_hk.strArray[4], "Real");
	strcpy(data_two_hk.strArray[5], "Time");
	strcpy(data_two_hk.strArray[6], "Rendering");
	strcpy(data_two_hk.strArray[7], "Batch");
	strcpy(data_two_hk.strArray[8], "of");
	strcpy(data_two_hk.strArray[9], "2024-25!");

	//displaying members of struct DataOne
	printf("\n\n");
	printf("Members of struct DataOne along with the assigned values are: \n");
	printf("Integer array (data_one_hk.iArray_hk[]): \n");
	for (i_hk = 0; i_hk < INT_ARRAY_SIZE; i_hk++)
	{
		printf("data_one.iArray[%d] = %d\n", i_hk, data_one_hk.iArray_hk[i_hk]);
	}
	printf("Floating point array (data_one_hk.fArray_hk[]): \n");
	for (i_hk = 0; i_hk < FLOAT_ARRAY_SIZE; i_hk++)
	{
		printf("data_one.fArray[%d] = %f\n", i_hk, data_one_hk.fArray_hk[i_hk]);
	}

	//displaying members of struct DataTwo
	printf("\n\n");
	printf("Members of struct DataTwo along with the assigned values are: \n");
	printf("Character array (data_two_hk.iArray_hk[]): \n");
	for (i_hk = 0; i_hk < CHAR_ARRAY_SIZE; i_hk++)
	{
		printf("data_two.cArray[%d] = %c\n", i_hk, data_two_hk.cArray_hk[i_hk]);
	}
	printf("String array (data_one_hk.strArray_hk[]): \n");
	for (i_hk = 0; i_hk < NUM_STRINGS; i_hk++)
	{
		printf("%s", data_two_hk.strArray[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}