#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Outer loop prints odd numbers between 1 to 10\n");
	printf("Inner loop prints odd numbers between 1 to 10 for every odd number printed by outer loop\n\n");

	for (i_hk = 1; i_hk <= 10; i_hk++)
	{
		if (i_hk % 2 != 0) //if number i is odd
		{
			printf("i_hk = %d\n", i_hk);
			printf("-------------------\n");
			for (j_hk = 1; j_hk <= 10; j_hk++)
			{
				if (j_hk % 2 == 0) //if number j is even
				{
					printf("\tj_hk = %d\n", j_hk);
				}
				else //if number j is odd
				{
					continue;
				}
			}
			printf("\n\n");
		}
		else //if number i is even
		{
			continue;
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}