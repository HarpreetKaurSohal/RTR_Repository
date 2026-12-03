#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
	int* ptr_iArray = NULL;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Using Array name as a pointer : \n");
	printf("*(iArray_hk + 0) = %d \t at address (iArray_hk + 0) : %p\n", *(iArray_hk + 0), (iArray_hk + 0));
	printf("*(iArray_hk + 1) = %d \t at address (iArray_hk + 1) : %p\n", *(iArray_hk + 1), (iArray_hk + 1));
	printf("*(iArray_hk + 2) = %d \t at address (iArray_hk + 2) : %p\n", *(iArray_hk + 2), (iArray_hk + 2));
	printf("*(iArray_hk + 3) = %d \t at address (iArray_hk + 3) : %p\n", *(iArray_hk + 3), (iArray_hk + 3));
	printf("*(iArray_hk + 4) = %d \t at address (iArray_hk + 4) : %p\n", *(iArray_hk + 4), (iArray_hk + 4));
	printf("*(iArray_hk + 5) = %d \t at address (iArray_hk + 5) : %p\n", *(iArray_hk + 5), (iArray_hk + 5));
	printf("*(iArray_hk + 6) = %d \t at address (iArray_hk + 6) : %p\n", *(iArray_hk + 6), (iArray_hk + 6));
	printf("*(iArray_hk + 7) = %d \t at address (iArray_hk + 7) : %p\n", *(iArray_hk + 7), (iArray_hk + 7));
	printf("*(iArray_hk + 8) = %d \t at address (iArray_hk + 8) : %p\n", *(iArray_hk + 8), (iArray_hk + 8));
	printf("*(iArray_hk + 9) = %d \t at address (iArray_hk + 9) : %p\n\n", *(iArray_hk + 9), (iArray_hk + 9));

	ptr_iArray = iArray_hk;
	printf("Using pointer as array name : \n");
	printf("ptr_iArray[0] = %d \t at address &ptr_iArray[0] : %p\n", ptr_iArray[0], &ptr_iArray[0]);
	printf("ptr_iArray[1] = %d \t at address &ptr_iArray[1] : %p\n", ptr_iArray[1], &ptr_iArray[1]);
	printf("ptr_iArray[2] = %d \t at address &ptr_iArray[2] : %p\n", ptr_iArray[2], &ptr_iArray[2]);
	printf("ptr_iArray[3] = %d \t at address &ptr_iArray[3] : %p\n", ptr_iArray[3], &ptr_iArray[3]);
	printf("ptr_iArray[4] = %d \t at address &ptr_iArray[4] : %p\n", ptr_iArray[4], &ptr_iArray[4]);
	printf("ptr_iArray[5] = %d \t at address &ptr_iArray[5] : %p\n", ptr_iArray[5], &ptr_iArray[5]);
	printf("ptr_iArray[6] = %d \t at address &ptr_iArray[6] : %p\n", ptr_iArray[6], &ptr_iArray[6]);
	printf("ptr_iArray[7] = %d \t at address &ptr_iArray[7] : %p\n", ptr_iArray[7], &ptr_iArray[7]);
	printf("ptr_iArray[8] = %d \t at address &ptr_iArray[8] : %p\n", ptr_iArray[8], &ptr_iArray[8]);
	printf("ptr_iArray[9] = %d \t at address &ptr_iArray[9] : %p\n", ptr_iArray[9], &ptr_iArray[9]);
	
	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}