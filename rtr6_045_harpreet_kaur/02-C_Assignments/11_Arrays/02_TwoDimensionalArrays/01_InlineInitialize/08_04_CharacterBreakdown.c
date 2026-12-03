#include<stdio.h>

#define MAX_STRING_LENGTH 512

int main(void)
{
	//function prototype
	int MyStrlen(char[]);
	//a string is an array of characters... so char[] is a char array and hence char[] is a string...
	//an array of char arrays is an array of strings
	//hence char[] is one char array and hence one string
	//hence char[][] is an array of char arrays and hence is an array of strings

	//variable declaration
	char strArray_hk[10][15] = { "Hello!", "Welcome", "to", "Real","Time", "Rendering", "Batch", "(2024-25)", "of", "astromedicomp" };
	//here, the strings can allow a maximum number of 10 strings and each of these 10 strings can have only upto 15 characters maximum
	int iStrLengths_hk[10]; 
	int strArray_size_hk;
	int strArray_num_rows_hk;
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	strArray_size_hk = sizeof(strArray_hk);
	strArray_num_rows_hk = strArray_size_hk / sizeof(strArray_hk[0]);

	//storing in lengths of all the strings
	for (i_hk = 0; i_hk < strArray_num_rows_hk; i_hk++)
	{
		iStrLengths_hk[i_hk] = MyStrlen(strArray_hk[i_hk]);
	}
	printf("\n\n");
	printf("The entire string array:\n");
	for (i_hk = 0; i_hk < strArray_num_rows_hk; i_hk++)
	{
		printf("%s", strArray_hk[i_hk]);
	}
	printf("\n\n");
	printf("Strings in 2D array: \n");
	for (i_hk = 0; i_hk < strArray_num_rows_hk; i_hk++)
	{
		printf("String number %d = %s\n\n", (i_hk + 1), strArray_hk[i_hk]);
		for (j_hk = 0; j_hk < iStrLengths_hk[i_hk]; j_hk++)
		{
			printf("Character %d = %c\n", (j_hk + 1), strArray_hk[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

int MyStrlen(char str[])
{
	//variable declaration
	int j_hk;
	int str_len_hk = 0;

	//code
	for (j_hk = 0; j_hk < MAX_STRING_LENGTH; j_hk++)
	{
		if (str[j_hk] == '\0')
			break;
		else
			str_len_hk++;
	}
	return(str_len_hk);
}