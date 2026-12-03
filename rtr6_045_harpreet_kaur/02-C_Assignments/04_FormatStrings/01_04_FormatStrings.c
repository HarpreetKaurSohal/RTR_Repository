#include<stdio.h>

int main(void)
{
	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Hello World !!");

	int HK_a = 30;
	printf("Integer decimal value of 'HK_a' = %d\n", HK_a);
	printf("Integer octal value of 'HK_a' = %o\n", HK_a);
	printf("Integer hexa-decimal value of 'HK_a' (hexadecimal letters in lower case) = %x\n", HK_a);
	printf("Integer decimal value of 'HK_a' (hexadecimal letters in upper case) = %X\n\n", HK_a);

	char HK_ch = 'H';
	printf("Character 'HK_ch' = %c\n\n", HK_ch);

	char HK_str[] = "Astromedicomp's RTR Batch-2024";
	printf("String 'HK_str' = %s\n\n", HK_str);

	long HK_num = 30081999L;
	printf("Long integer 'HK_num' = %ld\n\n", HK_num);

	unsigned int HK_b = 5;
	printf("Unsigned integer 'HK_b' = %u\n\n", HK_b);

	float HK_f_num = 3008.1999f;
	printf("Floating point number with just %%f 'HK_f_num' = %f\n", HK_f_num);
	printf("Floating point number with %%4.2f 'HK_f_num' = %4.2f\n", HK_f_num);
	printf("Floating point number with %%6.5f 'HK_f_num' = %6.5f\n\n", HK_f_num);

	double HK_d_pi = 3.14159264677842875675;
	printf("Double precision floating point number without exponential = %g\n", HK_d_pi);
	printf("Double precision floating point number with exponential(lower case) = %e\n", HK_d_pi);
	printf("Double precision floating point number without exponential(upper case) = %E\n", HK_d_pi);
	printf("Double hexadecimal value of 'HK_d_pi'(hexadecimal letters in lower case) = %a\n", HK_d_pi);
	printf("Double hexadecimal value of 'HK_d_pi'(hexadecimal letters in upper case) = %A\n\n", HK_d_pi);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}