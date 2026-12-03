#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[] = { 12, 24, 36, 48, 60, 72, 84, 96, 108, 120 };
	float fArray_hk[] = { 9.8f, 8.7f, 7.6f, 6.5f, 5.4f };
	double dArray_hk[] = { 1.222222, 2.3333333, 3.4444444 };
	char cArray_hk[] = { 'A', 'S', 'T', 'R', 'O', 'M', 'E', 'D', 'I', 'C', 'O', 'M', 'P', '\0'};

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Integer Array Elements and the addresses they occupy are as follows : \n");
	printf("iArray_hk[0] = %d \t at address : %p\n", *(iArray_hk + 0), (iArray_hk + 0));
	printf("iArray_hk[1] = %d \t at address : %p\n", *(iArray_hk + 1), (iArray_hk + 1));
	printf("iArray_hk[2] = %d \t at address : %p\n", *(iArray_hk + 2), (iArray_hk + 2));
	printf("iArray_hk[3] = %d \t at address : %p\n", *(iArray_hk + 3), (iArray_hk + 3));
	printf("iArray_hk[4] = %d \t at address : %p\n", *(iArray_hk + 4), (iArray_hk + 4));
	printf("iArray_hk[5] = %d \t at address : %p\n", *(iArray_hk + 5), (iArray_hk + 5));
	printf("iArray_hk[6] = %d \t at address : %p\n", *(iArray_hk + 6), (iArray_hk + 6));
	printf("iArray_hk[7] = %d \t at address : %p\n", *(iArray_hk + 7), (iArray_hk + 7));
	printf("iArray_hk[8] = %d \t at address : %p\n", *(iArray_hk + 8), (iArray_hk + 8));
	printf("iArray_hk[9] = %d \t at address : %p\n\n", *(iArray_hk + 9), (iArray_hk + 9));

	printf("Float Array Elements and the addresses they occupy are as follows : \n");
	printf("fArray_hk[0] = %f \t at address : %p\n", *(fArray_hk + 0), (fArray_hk + 0));
	printf("fArray_hk[1] = %f \t at address : %p\n", *(fArray_hk + 1), (fArray_hk + 1));
	printf("fArray_hk[2] = %f \t at address : %p\n", *(fArray_hk + 2), (fArray_hk + 2));
	printf("fArray_hk[3] = %f \t at address : %p\n", *(fArray_hk + 3), (fArray_hk + 3));
	printf("fArray_hk[4] = %f \t at address : %p\n\n", *(fArray_hk + 4), (fArray_hk + 4));

	printf("Double Array Elements and the addresses they occupy are as follows : \n");
	printf("dArray_hk[0] = %lf \t at address : %p\n", *(dArray_hk + 0), (dArray_hk + 0));
	printf("dArray_hk[1] = %lf \t at address : %p\n", *(dArray_hk + 1), (dArray_hk + 1));
	printf("dArray_hk[2] = %lf \t at address : %p\n\n", *(dArray_hk + 2), (dArray_hk + 2));

	printf("Char Array Elements and the addresses they occupy are as follows : \n");
	printf("cArray_hk[0] = %c \t at address : %p\n", *(cArray_hk + 0), (cArray_hk + 0));
	printf("cArray_hk[1] = %c \t at address : %p\n", *(cArray_hk + 1), (cArray_hk + 1));
	printf("cArray_hk[2] = %c \t at address : %p\n", *(cArray_hk + 2), (cArray_hk + 2));
	printf("cArray_hk[3] = %c \t at address : %p\n", *(cArray_hk + 3), (cArray_hk + 3));
	printf("cArray_hk[4] = %c \t at address : %p\n", *(cArray_hk + 4), (cArray_hk + 4));
	printf("cArray_hk[5] = %c \t at address : %p\n", *(cArray_hk + 5), (cArray_hk + 5));
	printf("cArray_hk[6] = %c \t at address : %p\n", *(cArray_hk + 6), (cArray_hk + 6));
	printf("cArray_hk[7] = %c \t at address : %p\n", *(cArray_hk + 7), (cArray_hk + 7));
	printf("cArray_hk[8] = %c \t at address : %p\n", *(cArray_hk + 8), (cArray_hk + 8));
	printf("cArray_hk[9] = %c \t at address : %p\n", *(cArray_hk + 9), (cArray_hk + 9));
	printf("cArray_hk[10] = %c \t at address : %p\n", *(cArray_hk + 10), (cArray_hk + 10));
	printf("cArray_hk[11] = %c \t at address : %p\n", *(cArray_hk + 11), (cArray_hk + 11));
	printf("cArray_hk[12] = %c \t at address : %p\n", *(cArray_hk + 12), (cArray_hk + 12));
	printf("cArray_hk[13] = %c \t at address : %p\n", *(cArray_hk + 13), (cArray_hk + 13));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}