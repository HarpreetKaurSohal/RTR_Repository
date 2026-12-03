#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_hk, j_hk, k_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 1; i_hk <= 10; i_hk++)
	{
		printf("i_hk = %d\n", i_hk);
		printf("------------------------\n\n");
		for (j_hk = 1; j_hk <= 5; j_hk++)
		{
			printf("\t j_hk=%d\n", j_hk);
			printf("------------------------\n\n");
			for (k_hk = 1; k_hk <= 3; k_hk++)
			{
				printf("\t\t k_hk=%d\n", k_hk);
			}
			printf("\n\n");
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}