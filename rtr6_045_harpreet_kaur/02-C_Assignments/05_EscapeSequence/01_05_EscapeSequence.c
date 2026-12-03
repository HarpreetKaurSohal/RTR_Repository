#include<stdio.h>

int main(void)
{
	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Going on to next line using \\n Escape sequence!! \n\n");
	printf("Demonstrating \t horizontal \t tab \t using \t \\t Escape sequence!! \n\n");
	printf("\"This is a double quoted output\" done using \\\" \\\" Escape sequence!! \n\n");
	printf("\'This is a single quoted output\' done using \\\' \\\\' Escape sequence!! \n\n");
	printf("BACKSPACE turned to BACKSPACE\b using \\b Escape sequence!! \n\n");

	printf("\r Demonstrating carriage return using \\r Escape sequence!! \n");
	printf("Demonstrating \r carriage return using \\r Escape sequence!! \n");
	printf("Demonstrating carriage \r return using \\r Escape sequence!! \n\n");

	printf("Demonstrating \x41 using \\xhh Escape sequence!! \n\n");
	//x41 is a hexadecimal code for letter 'A'. 'xhh' is a placeholder for 'x' followed by 2 digits 'hh', altogether forming a hexadecimal number.
	printf("Demonstrating \102 using \\ooo Escape sequence!! \n\n");
	//102 is the octal code for letter 'B'. 'ooo' is the placeholder for 3 digit forming an octal number.
	
	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}