#include<stdlib.h>
#include<stdio.h>

//defining struct
struct MyData
{
	int i;
	float f;
	double d;
};

int main(void)
{
	//function prototype
	void ChangeValues(struct MyData*);

	//variable declaration
	struct MyData* pData = NULL;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	pData = (struct MyData*)malloc(sizeof(struct MyData));
	if (pData == NULL)
	{
		printf("Failed to allocate memory to struct MyData!! Exiting now..\n");
		exit(0);
	}
	else
		printf("Successfully allocated memory to struct myData\n\n");

	//assigning data to data members
	pData->i = 30;
	pData->f = 11.45f;
	pData->d = 1.2995;

	//displaying values of the data members
	printf("Data members of struct MyData are : \n");
	printf("i = %d\n", pData->i);
	printf("f = %f\n", pData->f);
	printf("d = %lf\n", pData->d);

	ChangeValues(pData);

	//displaying values of the data members 
	printf("Data members of struct MyData after changing : \n");
	printf("i = %d\n", pData->i);
	printf("f = %f\n", pData->f);
	printf("d = %lf\n", pData->d);

	if (pData)
	{
		free(pData);
		pData = NULL;
		printf("Memory allocated to struct has been successfully freed!\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void ChangeValues(struct MyData* pParam_Data)
{
	//code
	pParam_Data->i = 9;
	pParam_Data->f = 8.2f;
	pParam_Data->d = 6.1998;
}