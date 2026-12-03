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
	while (i_hk <= 10)
	{
		printf("i_hk = %d\n", i_hk);
		printf("------------------------\n\n");
		j_hk = 1;
		while (j_hk <= 5)
		{
			printf("\t j_hk=%d\n", j_hk);
			printf("------------------------\n\n");
			k_hk = 1;
			while (k_hk <= 3)
			{
				printf("\t\t k_hk=%d\n", k_hk);
				k_hk++;
			}
			j_hk++;
			printf("\n\n");
		}
		i_hk++;
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}