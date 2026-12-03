#include<stdio.h>

int main(void)
{
	//variable declaartion
	char chArray_01_hk[] = { 'A', 'S', 'T', 'R', 'O', 'M', 'E', 'D', 'I', 'C', 'O', 'M', 'P', '\0' };
	char chArray_02_hk[9] = { 'W', 'E', 'L', 'C', 'O', 'M', 'E', 'S', '\0' };
	char chArray_03_hk[] = { 'Y', 'O', 'U', '\0'};
	char chArray_04_hk[] = "To";
	char chArray_05_hk[] = "Real Time Rendering Batch 2k24";
	char chArray_withoutNullTerminator[] = { 'H', 'e', 'l', 'l', 'o' };

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Size of chArray_01_hk : %zu \n", sizeof(chArray_01_hk));
	printf("Size of chArray_02_hk : %zu \n", sizeof(chArray_02_hk));
	printf("Size of chArray_03_hk : %zu \n", sizeof(chArray_03_hk));
	printf("Size of chArray_04_hk : %zu \n", sizeof(chArray_04_hk));
	printf("Size of chArray_05_hk : %zu \n", sizeof(chArray_05_hk));

	printf("\n\n");
	printf("The strings are: \n\n");
	printf("chArray_01_hk : %s\n", chArray_01_hk);
	printf("chArray_02_hk : %s\n", chArray_02_hk);
	printf("chArray_03_hk : %s\n", chArray_03_hk);
	printf("chArray_04_hk : %s\n", chArray_04_hk);
	printf("chArray_05_hk : %s\n", chArray_05_hk);

	printf("\n\n");
	printf("Size of chArray_withoutNullTerminator : %zu\n", sizeof(chArray_withoutNullTerminator));
	printf("chArray_withoutNullTerminator : %s\n", chArray_withoutNullTerminator);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);

}