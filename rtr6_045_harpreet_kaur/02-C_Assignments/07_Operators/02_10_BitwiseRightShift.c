#include<stdio.h>

int main(void)
{
	//function prototypes
	void PrintBinaryFormOfNumber(unsigned int);

	//variable declaration
	unsigned int HK_a;
	unsigned int HK_numBits;
	unsigned int HK_result;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter an integer:");
	scanf("%u", &HK_a);
	printf("\n");
	printf("By how many bits do you want to shift a=%d to the right?", HK_a);
	scanf("%u", &HK_numBits);

	printf("\n\n");
	HK_result = HK_a >> HK_numBits;
	printf("Bitwise RIGHT_SHIFTing of \nHK_a = %d(decimal) by Bits = %d(decimal) gives result- %d(decimal). \n\n", HK_a, HK_numBits, HK_result);

	PrintBinaryFormOfNumber(HK_a);
	PrintBinaryFormOfNumber(HK_result);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void PrintBinaryFormOfNumber(unsigned int decimal_num)
{
	//variable declaration
	unsigned int quotient, remainder;
	unsigned int num;
	unsigned int binary_array[8];
	int i;

	//code
	for (i = 0; i < 8; i++)
		binary_array[i] = 0;

	printf("Binary form of decimal integer %d is - \t", decimal_num);
	num = decimal_num;
	i = 7;
	while (num != 0)
	{
		quotient = num / 2;
		remainder = num % 2;
		binary_array[i] = remainder;
		num = quotient;
		i--;
	}

	for (i = 0; i < 8; i++)
		printf("%u", binary_array[i]);

	printf("\n");
}