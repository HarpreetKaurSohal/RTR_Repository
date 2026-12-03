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

	i_hk = 1;
	do
	{
		printf("i_hk = %d\n", i_hk);
		printf("------------------------\n\n");
		j_hk = 1;
		do
		{
			printf("\t j_hk=%d\n", j_hk);
			printf("------------------------\n\n");
			k_hk = 1;
			do
			{
				printf("\t\t k_hk=%d\n", k_hk);
				k_hk++;
			} while (k_hk <= 3);
			j_hk++;
			printf("\n\n");
		} while (j_hk <= 5);
		i_hk++;
		printf("\n\n");
	} while (i_hk <= 10);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}