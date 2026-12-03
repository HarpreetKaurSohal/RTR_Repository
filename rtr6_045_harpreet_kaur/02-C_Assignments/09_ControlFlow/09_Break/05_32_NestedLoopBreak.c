#include<stdio.h>

int main(void)
{
	//variable declarations
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 1; i_hk <= 20; i_hk++)
	{
		for (j_hk = 1; j_hk <= 20; j_hk++)
		{
			if (j_hk > i_hk)
			{
				break;
			}
			else 
			{
				printf("* ");
			}
		}
		printf("\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}