#include<stdio.h>
#include<stdlib.h>

struct MyData
{
	int i;
	float f;
	double d;
};

int main(void)
{
	//variable declaration
	int i_size_hk;
	int f_size_hk;
	int d_size_hk;
	int struct_MyData_size;
	int pointer_to_struct_MyData_size;

	struct MyData *pData = NULL;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	pData = (struct MyData *)malloc(sizeof(struct MyData));
	if (pData == NULL)
	{
		printf("Failed to allocate memory to struct MyData!! Exiting now..\n");
		exit(0);
	}
	else
		printf("Successfully allocated memory to struct myData\n\n");

	//assigning data values to the data
	(*pData).i = 30;
	(*pData).f = 11.45f;
	(*pData).d = 1.63562;

	//displaying values of the data members
	printf("DATA MEMBERS OF struct MyData ARE: \n");
	printf("i = %d\n", (*pData).i);
	printf("f = %f\n", (*pData).f);
	printf("d = %lf\n", (*pData).d);

	//calculating sizes of the data members of struct MyData
	i_size_hk = sizeof((*pData).i);
	f_size_hk = sizeof((*pData).f);
	d_size_hk = sizeof((*pData).d);

	//displaying sizes of the data members of struct 
	printf("SIZES OF DATA MEMBERS OF STRUCT ARE: \n");
	printf("Size of i = %d bytes\n", i_size_hk);
	printf("Size of f = %d bytes\n", f_size_hk);
	printf("Size of d = %d bytes\n", d_size_hk);

	//calculating size of entire struct
	struct_MyData_size = sizeof(struct MyData);
	pointer_to_struct_MyData_size = sizeof(struct MyData);

	//displaying sizes of the entire struct MyData
	printf("Size of struct  : %d bytes\n", struct_MyData_size);
	printf("Size of pointer to struct MyData : %d bytes\n", pointer_to_struct_MyData_size);

	if (pData)
	{
		free(pData);
		pData = NULL;
		printf("Memory allocated to struct has been successfully freed!!");
	}
	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}