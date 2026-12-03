#include<stdio.h>

#define MAX_STRING_LENGTH 512

int main(void)
{
	//function prototype
	int MyStrLen(char[]);
	//a string is an array of characters... so char[] is a char array and hence char[] is a string...
	//an array of char arrays is an array of strings
	//hence char[] is one char array and hence one string
	//hence char[][] is an array of char arrays and hence is an array of strings

	//variable declaration
	char strArray_hk[10][15] = { "Hello!", "Welcome", "to", "Real","Time", "Rendering", "Batch", "(2024-25)", "of", "astromedicomp" };
	//here, the strings can allow a maximum number of 10 strings and each of these 10 strings can have only upto 15 characters maximum
	int char_size_hk;
	int strArray_size_hk;
	int strArray_num_elements_hk, strArray_num_rows_hk, strArray_num_columns_hk;
	int strActual_num_chars_hk = 0;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	char_size_hk = sizeof(char);

	strArray_size_hk = sizeof(strArray_hk);
	printf("Size of 2D integer array is = %d\n\n", strArray_size_hk);

	strArray_num_rows_hk = strArray_size_hk / sizeof(strArray_hk[0]);
	printf("Number of rows in 2D integer array is = %d\n\n", strArray_num_rows_hk);

	strArray_num_columns_hk = sizeof(strArray_hk[0]) / char_size_hk;
	printf("Number of columns in 2D integer array is = %d\n\n", strArray_num_columns_hk);

	strArray_num_elements_hk = strArray_num_rows_hk * strArray_num_columns_hk;
	printf("Number of elements in 2D integer array is = %d\n\n", strArray_num_elements_hk);

	printf("\n\n");
	for (i_hk = 0; i_hk < strArray_num_rows_hk; i_hk++)
	{
		strActual_num_chars_hk = strActual_num_chars_hk + MyStrLen(strArray_hk[i_hk]);
	}

	printf("Actual number of elements in 2D array is = %d\n", strActual_num_chars_hk);

	printf("\n\n");
	printf("Strings in the 2D array: \n");
	printf("%s", strArray_hk[0]);
	printf("%s", strArray_hk[1]);
	printf("%s", strArray_hk[2]);
	printf("%s", strArray_hk[3]);
	printf("%s", strArray_hk[4]);
	printf("%s", strArray_hk[5]);
	printf("%s", strArray_hk[6]);
	printf("%s", strArray_hk[7]);
	printf("%s", strArray_hk[8]);
	printf("%s", strArray_hk[9]);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

int MyStrLen(char str[])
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