#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_hk, j_hk, c_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 64; i_hk++)
	{
		for (j_hk = 0; j_hk < 64; j_hk++)
		{
			c_hk = ((i_hk & 0x8) == 0) ^ ((j_hk & 0x8) == 0);
			
			if (c_hk == 0)
				printf("  ");
			
			if (c_hk == 1)
				printf("* ");
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}