#include<stdio.h>

int main(void)
{
	//variable declarations
	int i, j;
	char ch_01, ch_02;

	int a, result_int;
	float f, result_float;

	int i_explicit;
	float f_explicit;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//inter conversion and implicit type-casting between "char" and "int" types
	i = 70;
	ch_01 = i;
	printf("I = %d\n", i);
	printf("Character 1(after ch_01 = i) = %c\n\n", ch_01);

	ch_02 = 'Q';
	j = ch_02;
	printf("Charater 2 = %c\n", ch_02);
	printf("J (after j = ch_02) = %d\n\n", j);

	//implicit convertion of "int" to "float"
	a = 5;
	f = 7.8f;
	result_float = a + f;
	printf("Integer a = %d and floating point number f = %f added gives floating point result- %f\n\n", a, f, result_float);

	result_int = a + f;
	printf("Integer a = %d and floating point number f = %f added gives integer result- %d\n\n", a, f, result_int);

	//explicit type casting using cast operator
	f_explicit = 30.1219f;
	i_explicit = (int)f_explicit;
	printf("Floating point number which will be type casted explicitly = %f\n", f_explicit);
	printf("Resultant integer after explicit type casting of %f = %d\n\n", f_explicit, i_explicit);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}