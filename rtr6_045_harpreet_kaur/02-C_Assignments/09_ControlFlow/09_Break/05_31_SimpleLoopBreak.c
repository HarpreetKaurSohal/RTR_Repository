#include<stdio.h>
#include<conio.h>

int main(void)
{
	//variable declaration
	int i_hk;
	char ch_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Printing even numbers from 0 to 100 for every user input. Exiting the loop when user enters character 'Q' or 'q' \n");
	printf("Enter character 'Q' or 'q' to exit loop\n\n");

	for (i_hk = 1; i_hk <= 100; i_hk++)
	{
		printf("\t %d\n", i_hk);
		ch_hk = getch();
		if (ch_hk == 'Q' || ch_hk == 'q')
		{
			break;
		}
	}

	printf("EXITING LOOP!");

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}