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

	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//array
	printf("Inline initialization and Loop display of elements of array iArray_hk[]\n\n");

	int_size_hk = sizeof(int);
	iArray_size_hk = sizeof(iArray_hk);
	iArray_num_elements_hk = iArray_size_hk / int_size_hk;

	for (i_hk = 0; i_hk < iArray_num_elements_hk; i_hk++)
	{
		printf("iArray[%d] (element %d) = %d\n", i_hk, (i_hk + 1), iArray_hk[i_hk]);
	}
	printf("\n\n");
	printf("Size of Data type int: %d bytes\n", int_size_hk);
	printf("Number of elements in int array iArray_hk[]: %d elements\n", iArray_num_elements_hk);
	printf("Size of Array iArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", iArray_num_elements_hk, int_size_hk, iArray_size_hk);

	//float
	printf("Inline initialization and Loop display of elements of array fArray_hk[]\n\n");

	float_size_hk = sizeof(float);
	fArray_size_hk = sizeof(fArray_hk);
	fArray_num_elements_hk = fArray_size_hk / float_size_hk;
	for (i_hk = 0; i_hk < fArray_num_elements_hk; i_hk++)
	{
		printf("fArray[%d] (element %d) = %f\n", i_hk, (i_hk + 1), fArray_hk[i_hk]);
	}
	printf("\n\n");
	printf("Size of Data type float: %d bytes\n", float_size_hk);
	printf("Number of elements in float array fArray_hk[]: %d elements\n", fArray_num_elements_hk);
	printf("Size of Array fArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", fArray_num_elements_hk, float_size_hk, fArray_size_hk);

	//char
	printf("Inline initialization and Loop display of elements of array cArray_hk[]\n\n");

	char_size_hk = sizeof(char);
	cArray_size_hk = sizeof(cArray_hk);
	cArray_num_elements_hk = cArray_size_hk / char_size_hk;
	for (i_hk = 0; i_hk < cArray_num_elements_hk; i_hk++)
	{
		printf("cArray[%d] (element %d) = %c\n", i_hk, (i_hk + 1), cArray_hk[i_hk]);
	}
	printf("\n\n");
	printf("Size of Data type char: %d bytes\n", int_size_hk);
	printf("Number of elements in char array cArray_hk[]: %d elements\n", cArray_num_elements_hk);
	printf("Size of Array cArray_hk[] %d Elements, %d Bytes: %d bytes\n\n", cArray_num_elements_hk, char_size_hk, cArray_size_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}