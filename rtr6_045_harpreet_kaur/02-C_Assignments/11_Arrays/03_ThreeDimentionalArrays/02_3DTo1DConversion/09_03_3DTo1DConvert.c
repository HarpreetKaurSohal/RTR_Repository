#include<stdio.h>

#define NUM_COLUMNS 3
#define NUM_ROWS 5
#define NUM_DEPTHS 2

int main(void)
{
	//variable declaration
	int iArray_3D_hk[5][3][2] = { {{9,18}, {27,36}, {45,54}}, {{8,16}, {24,32}, {40,48}}, {{7,14}, {21,27}, {35,42}}, {{6,12}, {18,24}, {30,36}}, {{5,10}, {15,20}, {25,30}} };
	int i_hk, j_hk, k_hk;
	int iArray_1D_hk[NUM_ROWS * NUM_COLUMNS * NUM_DEPTHS];

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Elements in the 3D Array are: \n");

	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		printf("********************Row %d*********************\n", (i_hk + 1));
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			printf("********************Column %d*********************\n", (j_hk + 1));
			for (k_hk = 0; k_hk < NUM_DEPTHS; k_hk++)
			{
				printf("iArray_hk[%d][%d][%d] : %d\n", i_hk, j_hk, k_hk, iArray_3D_hk[i_hk][j_hk][k_hk]);
			}
			printf("\n");
		}
		printf("\n\n");
	}

	//converting 3D array to 1D array
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			for (k_hk = 0; k_hk < NUM_DEPTHS; k_hk++)
			{
				iArray_1D_hk[(i_hk * NUM_COLUMNS * NUM_DEPTHS) + (j_hk * NUM_DEPTHS) + k_hk] = iArray_3D_hk[i_hk][j_hk][k_hk];
			}
		}
	}

	//display 1D array
	printf("1D array of integers : \n\n");
	for (i_hk = 0; i_hk < (NUM_ROWS * NUM_COLUMNS * NUM_DEPTHS); i_hk++)
	{
		printf("iArray_1D_hk[%d] = %d\n", i_hk, iArray_1D_hk[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}