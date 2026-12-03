#include<stdio.h>
#include<string.h> 

int main(void)
{
	//variable declaration
	char ch_hk, ch_i_hk;
	unsigned int ascii_ch = 0;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter the first character of first name :  \n");
	ch_hk = getch();

	ch_hk = toupper(ch_hk);
	for (ch_i_hk = 'A'; ch_i_hk <= 'Z'; ch_i_hk++)
	{
		if (ch_hk == ch_i_hk)
		{
			ascii_ch = (unsigned int)ch_hk;
			goto result_output;
		}
	}

	printf("\n");
	printf("Goto statement not executed, so printing Hello world!!");

result_output:
	if (ascii_ch == 0)
	{
		printf("You must have a strange name! Could not find the character %c in the entire alphabet!\n", ch_hk);
	}
	else
	{
		printf("Character %c found. It has ASCII value %u.\n", ch_hk, ascii_ch);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}