#include<stdio.h>

#define MAX_STRING_LENGTH 512

int main(void)
{
	//function prototype
	void MyStrcpy(char[], char[]);
	//a string is an array of characters... so char[] is a char array and hence char[] is a string...
	//an array of char arrays is an array of strings
	//hence char[] is one char array and hence one string
	//hence char[][] is an array of char arrays and hence is an array of strings

	//variable declaration
	char strArray_hk[5][10];
	//here, the strings can allow a maximum number of 10 strings and each of these 10 strings can have only upto 15 characters maximum
	int char_size_hk;
	int strArray_size_hk;
	int strArray_num_elements_hk, strArray_num_rows_hk, strArray_num_columns_hk;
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
	MyStrcpy(strArray_hk[0], "My");
	MyStrcpy(strArray_hk[1], "Name");
	MyStrcpy(strArray_hk[2], "Is");
	MyStrcpy(strArray_hk[3], "Harpreet");
	MyStrcpy(strArray_hk[4], "Kaur");

	printf("Strings in the 2D array: \n");
	for (i_hk = 0; i_hk < strArray_num_rows_hk; i_hk++)
	{
		printf("%s", strArray_hk[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void MyStrcpy(char str_destination[], char str_source[])
{
	//function prototype
	int MyStrLen(char[]);

	//variable declaration
	int j_hk;
	int str_len_hk = 0;

	//code
	str_len_hk = MyStrLen(str_source);
	for (j_hk = 0; j_hk < str_len_hk; j_hk++)
	{
		str_destination[j_hk] = str_source[j_hk];
	}
	str_destination[j_hk] = '\0';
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