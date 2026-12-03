#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[] = { 9, 30, 6, 12, 98, 95, 20, 23, 2, 45 };
	int int_size_hk;
	int iArray_size_hk;
	int iArray_num_elements_hk;

	float fArray_hk[] = { 1.2f, 2.3f, 3.4f, 4.5f, 5.6f, 6.7f, 7.8f, 8.9f };
	int float_size_hk;
	int fArray_size_hk;
	int fArray_num_elements_hk;

	char cArray_hk[] = { 'A', 'S', 'T', 'R', 'O', 'M', 'E', 'D', 'I', 'C', 'O', 'M', 'P' };
	int char_size_hk;
	int cArray_size_hk;
	int cArray_num_elements_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//array
	printf("Inline initialization and piece-meal display of elements of array iArray_hk[]\n\n");
	printf("iArray_hk[0] (1st element) = %d\n", iArray_hk[0]);
	printf("iArray_hk[1] (2nd element) = %d\n", iArray_hk[1]);
	printf("iArray_hk[2] (3rd element) = %d\n", iArray_hk[2]);
	printf("iArray_hk[3] (4th element) = %d\n", iArray_hk[3]);
	printf("iArray_hk[4] (5th element) = %d\n", iArray_hk[4]);
	printf("iArray_hk[5] (6th element) = %d\n", iArray_hk[5]);
	printf("iArray_hk[6] (7th element) = %d\n", iArray_hk[6]);
	printf("iArray_hk[7] (8th element) = %d\n", iArray_hk[7]);
	printf("iArray_hk[8] (9th element) = %d\n", iArray_hk[8]);
	printf("iArray_hk[9] (10th element) = %d\n\n", iArray_hk[9]);

	int_size_hk = sizeof(int);
	iArray_size_hk = sizeof(iArray_hk);
	iArray_num_elements_hk = iArray_size_hk / int_size_hk;
	printf("Size of Data type int: %d bytes\n", int_size_hk);
	printf("Number of elements in int array iArray_hk[]: %d elements\n", iArray_num_elements_hk);
	printf("Size of Array iArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", iArray_num_elements_hk, int_size_hk, iArray_size_hk);

	//float
	printf("Inline initialization and piece-meal display of elements of array fArray_hk[]\n\n");
	printf("fArray_hk[0] (1st element) = %f\n", fArray_hk[0]);
	printf("fArray_hk[1] (2nd element) = %f\n", fArray_hk[1]);
	printf("fArray_hk[2] (3rd element) = %f\n", fArray_hk[2]);
	printf("fArray_hk[3] (4th element) = %f\n", fArray_hk[3]);
	printf("fArray_hk[4] (5th element) = %f\n", fArray_hk[4]);
	printf("fArray_hk[5] (6th element) = %f\n", fArray_hk[5]);
	printf("fArray_hk[6] (7th element) = %f\n", fArray_hk[6]);
	printf("fArray_hk[7] (8th element) = %f\n", fArray_hk[7]);

	float_size_hk = sizeof(float);
	fArray_size_hk = sizeof(fArray_hk);
	fArray_num_elements_hk = fArray_size_hk / float_size_hk;
	printf("Size of Data type float: %d bytes\n", float_size_hk);
	printf("Number of elements in float array fArray_hk[]: %d elements\n", fArray_num_elements_hk);
	printf("Size of Array fArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", fArray_num_elements_hk, float_size_hk, fArray_size_hk);

	//char
	printf("Inline initialization and piece-meal display of elements of array cArray_hk[]\n\n");
	printf("cArray_hk[0] (1st element) = %c\n", cArray_hk[0]);
	printf("cArray_hk[1] (2nd element) = %c\n", cArray_hk[1]);
	printf("cArray_hk[2] (3rd element) = %c\n", cArray_hk[2]);
	printf("cArray_hk[3] (4th element) = %c\n", cArray_hk[3]);
	printf("cArray_hk[4] (5th element) = %c\n", cArray_hk[4]);
	printf("cArray_hk[5] (6th element) = %c\n", cArray_hk[5]);
	printf("cArray_hk[6] (7th element) = %c\n", cArray_hk[6]);
	printf("cArray_hk[7] (8th element) = %c\n", cArray_hk[7]);
	printf("cArray_hk[8] (9th element) = %c\n", cArray_hk[8]);
	printf("cArray_hk[9] (10th element) = %c\n", cArray_hk[9]);
	printf("cArray_hk[10] (11th element) = %c\n", cArray_hk[10]);
	printf("cArray_hk[11] (11th element) = %c\n", cArray_hk[11]);
	printf("cArray_hk[12] (12th element) = %c\n\n", cArray_hk[12]);

	char_size_hk = sizeof(char);
	cArray_size_hk = sizeof(cArray_hk);
	cArray_num_elements_hk = cArray_size_hk / char_size_hk;
	printf("Size of Data type char: %d bytes\n", int_size_hk);
	printf("Number of elements in char array cArray_hk[]: %d elements\n", cArray_num_elements_hk);
	printf("Size of Array cArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", cArray_num_elements_hk, char_size_hk, cArray_size_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}