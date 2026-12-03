#include<stdio.h>

#define MAX_STRING_LENGTH 512

int main(void)
{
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
	//Row1
	strArray_hk[0][0] = 'M';
	strArray_hk[0][1] = 'y';
	strArray_hk[0][2] = '\0';
	
	//Row2
	strArray_hk[1][0] = 'N';
	strArray_hk[1][1] = 'a';
	strArray_hk[1][2] = 'm';
	strArray_hk[1][3] = 'e';
	strArray_hk[1][4] = '\0';

	//Row3
	strArray_hk[2][0] = 'I';
	strArray_hk[2][1] = 's';
	strArray_hk[2][2] = '\0';

	//Row4
	strArray_hk[3][0] = 'H';
	strArray_hk[3][1] = 'a';
	strArray_hk[3][2] = 'r';
	strArray_hk[3][3] = 'p';
	strArray_hk[3][4] = 'r';
	strArray_hk[3][5] = 'e';
	strArray_hk[3][6] = 'e';
	strArray_hk[3][7] = 't';
	strArray_hk[3][8] = '\0';

	//Row5
	strArray_hk[4][0] = 'K';
	strArray_hk[4][1] = 'a';
	strArray_hk[4][2] = 'u';
	strArray_hk[4][3] = 'r';
	strArray_hk[4][4] = '\0';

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