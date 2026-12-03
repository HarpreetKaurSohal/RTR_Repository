#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

#define NAME_LENGTH 100
#define MARITAL_LENGTH 10

struct Employee
{
	char name[NAME_LENGTH];
	int age;
	char sex;
	float salary;
	char marital_status;
};

int main(void)
{
	//function declaration
	void MyGetString(char[], int);

	//variable declaration
	struct Employee* pEmployeeRecord = NULL;
	int num_emp, i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter Number of employees whose details you want to record : ");
	scanf("%d", &num_emp);

	pEmployeeRecord = (struct Employee*)malloc(sizeof(struct Employee) * num_emp);
	if (pEmployeeRecord == NULL)
	{
		printf("Failed to allocate memory to struct Employee!! Exiting now..\n");
		exit(0);
	}
	else
		printf("Successfully allocated memory to struct Employee\n\n");

	//**********User input initialization of array of struct**********
	for (i_hk = 0; i_hk < num_emp; i_hk++)
	{
		printf("***************Data entry for employee number %d************\n", (i_hk + 1));
		printf("Enter employee name: ");
		MyGetString(pEmployeeRecord[i_hk].name, NAME_LENGTH);

		printf("\n");
		printf("Enter Employee's age(in yrs): ");
		scanf("%d", &pEmployeeRecord[i_hk].age);

		printf("\n");
		printf("Enter employee's sex (M/m for male, F/f for female):");
		pEmployeeRecord[i_hk].sex = getch();
		printf("%c", pEmployeeRecord[i_hk].sex);
		pEmployeeRecord[i_hk].sex = toupper(pEmployeeRecord[i_hk].sex);
		
		printf("\n");
		printf("Enter employee's salary:");
		scanf("%f", &pEmployeeRecord[i_hk].salary);
		
		printf("\n");
		printf("Is the employee married? (Y/y for yes, N/n for no) : ");
		pEmployeeRecord[i_hk].marital_status = getch();
		printf("%c", pEmployeeRecord[i_hk].marital_status);
		pEmployeeRecord[i_hk].marital_status = toupper(pEmployeeRecord[i_hk].marital_status);
		printf("\n");
	}

	//********DISPLAY***********
	printf("*******************DISPLAYING EMPLOYEE RECORD****************\n");
	for (i_hk = 0; i_hk < num_emp; i_hk++)
	{
		printf("*******************EMPLOYEE NUMBER %d*****************\n", (i_hk + 1));
		printf("Name : %s\n", pEmployeeRecord[i_hk].name);
		printf("Age : %dyrs\n", pEmployeeRecord[i_hk].age);
		if (pEmployeeRecord[i_hk].sex == 'M')
			printf("Sex : Male\n");
		else if (pEmployeeRecord[i_hk].sex == 'F')
			printf("Sex : Female\n");
		else
			printf("Sex : Invalid data entered");

		printf("Salary : Rs. %f\n", pEmployeeRecord[i_hk].salary);

		if (pEmployeeRecord[i_hk].marital_status == 'Y')
			printf("Marital Status : Married\n");
		else if (pEmployeeRecord[i_hk].marital_status == 'N')
			printf("Marital Status : Unmarried\n");
		else
			printf("Marital Status : Invalid data entered");
	}

	if (pEmployeeRecord)
	{
		free(pEmployeeRecord);
		pEmployeeRecord = NULL;
		printf("Memory allocated to %d employees has been successfully freed!\n", num_emp);
	}
	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void MyGetString(char str[], int str_size)
{
	//variable declaration
	int i_hk;
	char ch_hk = '\0';

	//code
	i_hk = 0;
	do
	{
		ch_hk = getch();
		str[i_hk] = ch_hk;
		printf("%c", str[i_hk]);
		i_hk++;
	} while ((ch_hk != '\r') && (i_hk < str_size));

	if (i_hk == str_size)
	{
		str[i_hk - 1] = '\0';
	}
	else
	{
		str[i_hk] = '\0';
	}
}