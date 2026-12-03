#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Printing even numbers from 0 to 100: \n");
	
	for (i_hk = 0; i_hk <= 100; i_hk++)
	{
		if (i_hk % 2 ==0)
		{
			continue;
		}
		else
		{
			printf("\t%d\n", i_hk);
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}