#include<stdio.h>
#include<stdlib.h>

int main(void)
{
	//function prototype
	void MyAlloc(int** ptr, unsigned int numberOfElements);

	//variable declaration
	int* piArray = NULL;
	unsigned int num_elements_hk;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("How many elements you want in integer array\n");
	scanf("%u", &num_elements_hk);

	MyAlloc(&piArray, num_elements_hk);

	printf("Enter %u elements to fill int array : \n", num_elements_hk);
	for (i_hk = 0; i_hk < num_elements_hk; i_hk++)
	{
		scanf("%d", &piArray[i_hk]);
	}

	printf("Elements entered by you in int array : \n");
	for (i_hk = 0; i_hk < num_elements_hk; i_hk++)
	{
		printf("%u\n", piArray[i_hk]);
	}

	if (piArray)
	{
		frr(piArray);
		piArray = NULL;
		printf("Memory allocated has now been successfully freed!!");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void MyAlloc(int** ptr, unsigned int numberOfElements)
{
	//code
	*ptr = (int*)malloc(numberOfElements * sizeof(int));
	if (*ptr ==  NULL)
	{
		printf("Could not allocate memory! Exiting now...\n");
		exit(0);
	}
	printf("MyAlloc() has successfully allocated %lu bytes for int array!\n", (numberOfElements * sizeof(int));
}