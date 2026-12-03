#include<stdio.h>

//calling only two functions in main rest of the function trace their call indirectly to main()
int main(int argc, char* argv[], char* envp[])
{
	//function prototype;
	void display_information(void);
	void Function_Country(void);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	display_information();
	Function_Country();

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void display_information(void)
{
	//function prototypes
	void Function_My(void);
	void Function_Name(void);
	void Function_Is(void);
	void Function_FirstName(void);
	void Function_Middlename(void);
	void Function_Surname(void);
	void Function_OfAMC(void);

	//code
	Function_My();
	Function_Name();
	Function_Is();
	Function_FirstName();
	Function_Middlename();
	Function_Surname();
	Function_OfAMC();
}

void Function_My(void)
{
	//code
	printf("\n\n");
	printf("My");
}

void Function_Name(void)
{
	//code
	printf("\n\n");
	printf("Name");
}

void Function_Is(void)
{
	//code
	printf("\n\n");
	printf("Is");
}

void Function_FirstName(void)
{
	//code
	printf("\n\n");
	printf("Harpreet");
}

void Function_Middlename(void)
{
	//code
	printf("\n\n");
	printf("Kaur");
}

void Function_Surname(void)
{
	//code
	printf("\n\n");
	printf("Sohal");
}

void Function_OfAMC(void)
{
	//code
	printf("\n\n");
	printf("Of ASTROMEDICOMP");
}

void Function_Country(void)
{
	//code
	printf("\n\n");
	printf("I live in India!");
}