#include<stdio.h>
#include<conio.h>

int main(void)
{
	//variable declarations
	char option_hk, ch_hk = '\0';

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Once the infinite loop begins, Enter 'Q' or 'q' to quit the infinite for loop:\n\n");
	printf("Enter 'Y' or 'y' to initiate user controlled infinite loop:");
	printf("\n\n");
	option_hk = getch();
	if (option_hk == 'Y' || option_hk == 'y')
	{
		do //Infinite loop
		{
			printf("In Loop...\n");
			ch_hk = getch();
			if (ch_hk == 'Q' || ch_hk == 'q')
				break; //user controlled exiting from infinite loop
		} while (1);
	}
	printf("\n\n EXITING USER CONTROLLED INFINITE LOOP...");

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}