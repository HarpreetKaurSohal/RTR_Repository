//header files
#include<stdio.h>
#include<stdlib.h>

void test(void);

int main(void)
{
	test();
	return (EXIT_SUCCESS);
}

void test(void)
{
	//step1: allocate array of 5integers
	int* p_array = NULL;
	int size = 5;

	p_array = (int*)malloc(size* sizeof(int));
	if(NULL == p_array) 
	{
		puts("out of memory");
		exit(EXIT_FAILURE);
	}

	//step2: fill out the array of 5 integers
	int i;
	for(i = 0; i < size; ++i)
		p_array[i]=(i+1)*10;

	//step3: show the array of 5 integers
	for(i = 0;i<size; ++i)
	printf("p_array[%d]:%d\n", i, p_array[i]);

	//step4: resize array to hold 12 integers
	int new_dimensions_of_array = 12;
	int new_size_in_bytes = new_dimensions_of_array *sizeof(int);
	int* p_resized_block = NULL;

	//step5: resize existing array to hold 12 integers
	// in terms of bytes: previous bloak of 20 bytes
	// is now resized to 60 bytes
	p_resized_block = (int*)realloc(p_array, new_size_in_bytes);
	if(NULL ==p_resized_block)
	{
		puts("error in resizing");
		exit(EXIT_FAILURE);
	}

	//step6: ensure that the old data is intact.
	//(in our case it involves printing the first five integers)
	for(i=0;i<size;++i)
		printf("p_resized_block[%d]:%d\n", i, p_resized_block[i]);

	//step7: populate the newly allocated elements
	//ie, elements from index 5 to index 11
	for(i=5;i<new_dimensions_of_array;++i)
		p_resized_block[i] = (i+1) *10;

	// step8: print newly allocated array
	for(i=5;i<new_dimensions_of_array;++i)
		printf("p_resized_block[%d]:%d\n", i, p_resized_block[i]);

	//step9: free the resized memory block
	free(p_resized_block);
	p_resized_block = NULL;
}