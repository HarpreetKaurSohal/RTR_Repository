#include<stdio.h>

#define NUM_ROWS 5
#define NUM_COLUMNS 3

int main(void)
{
	//variable declaration
	int iArray[NUM_ROWS][NUM_COLUMNS];
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			*(*(iArray + i_hk) + j_hk) = (i_hk + 1) * (j_hk + 1);
		}
	}

	printf("2D integer array elements along with addresses : \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			printf("*(*(iArray + %d) + %d) = %d at address (*(iArray + %d) + %d) : %p \n", i_hk, j_hk, *(*(iArray + i_hk) + j_hk), i_hk, j_hk, (*(iArray + i_hk) + j_hk));
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}