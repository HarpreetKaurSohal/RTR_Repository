#include<stdio.h>
#include<stdlib.h>

int main(void)
{
	int* ptr_iArray = NULL;
	unsigned int intArrayLength = 0;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter the number of elements you want in your int array: \n");
	scanf("%d", &intArrayLength);

	//malloc will allocate said amount of memmory and will return the base address of the allocated memory which must be captured in a pointer variable
	ptr_iArray = (int*)malloc(sizeof(int) * intArrayLength);
	if (ptr_iArray == NULL)
	{
		printf("Memory allocation for integer array has failed!!");
		exit(0);
	}
	else
	{
		printf("Memory allocation of the integer array has succeeded!!\n");
		printf("Address from %p to %p have been allocated to integer array!!\n\n", ptr_iArray, (ptr_iArray + (intArrayLength - 1)));
	}
	printf("Enter %d elements for the integer array : \n", intArrayLength);
	for (i_hk = 0; i_hk < intArrayLength; i_hk++)
		scanf("%d", (ptr_iArray + i_hk));

	printf("\n\n");
	printf("The integer array entered by you, consisting of %d elements : \n", intArrayLength);
	for (i_hk = 0; i_hk < intArrayLength; i_hk++)
	{
		printf("ptr_iArray[%d] = %d \t\t at address &ptr_iArray[%d] : %p\n", i_hk, ptr_iArray[i_hk], i_hk, &ptr_iArray[i_hk]);
	}

	printf("\n\n");
	for (i_hk = 0; i_hk < intArrayLength; i_hk++)
	{
		printf("*(ptr_iArray + %d) = %d \t\t  at address (ptr_iArray +%d) : %p\n", i_hk, *(ptr_iArray + i_hk), i_hk, (ptr_iArray + i_hk));
	}

	//check if memory if still allocated, if yes, then free memory
	if (ptr_iArray)
	{
		free(ptr_iArray);
		ptr_iArray = NULL;
		printf("\nMemory deallocated successfully!!");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}