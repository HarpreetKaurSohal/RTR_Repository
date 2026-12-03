#include<stdio.h>

typedef int MY_INT; //int has been redefined as MY_INT using typedef

int main(void)
{
	//function prototype
	MY_INT Add(MY_INT, MY_INT);

	//typedefs
	typedef int MY_INT;
	typedef float HKS_FLOAT;
	typedef char CHARACTER;
	typedef double MY_DOUBLE;

	//typedefs in win32sdk
	typedef unsigned int UINT;
	typedef UINT HANDLE;
	typedef HANDLE HWND;
	typedef HANDLE HINSTANCE;

	//variable declaration
	MY_INT a_hk = 10, i_hk;
	MY_INT iArray_hk[] = { 9, 18, 27, 36, 45, 54, 63, 72, 81, 90 };

	HKS_FLOAT f_hk = 30.9f;
	const HKS_FLOAT f_hk_pi = 3.14f;

	CHARACTER ch_hk = '*';
	CHARACTER chArray_01_hk[] = "Hello";
	CHARACTER chArray_02_hk[][10] = { "RTR", "Batch", "2024-25" };

	MY_DOUBLE d_hk = 8.42683488;

	UINT uint = 3456;
	HANDLE handle = 987;
	HWND hwnd = 979263;
	HINSTANCE hInstance = 14466;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Type MY_INT variable a = %d\n", a_hk);

	for (i_hk = 0; i_hk < (sizeof(iArray_hk) / sizeof(int)); i_hk++)
	{
		printf("Type MY_INT array variables iArray_hk[%d] = %d\n", i_hk, iArray_hk[i_hk]);
	}

	printf("\n\n");
	printf("Type HKS_FLOAT variable f_hk = %f\n", f_hk);
	printf("Type HKS_FLOAT variable f_hk_pi = %f\n", f_hk_pi);

	printf("\n\n");
	printf("Type MY_DOUBLE variable d_hk = %lf\n", d_hk);

	printf("\n\n");
	printf("Type CHARACTER variable ch_hk = %c\n", ch_hk);
	printf("Type CHARACTER variable chArray_01_hk = %s\n", chArray_01_hk);

	for (i_hk = 0; i_hk < (sizeof(chArray_02_hk) / sizeof(chArray_02_hk[0])); i_hk++)
	{
		printf("%s\t", chArray_02_hk[i_hk]);
	}

	printf("\n\n");
	printf("Type UINT variable uint = %u\n", uint);
	printf("Type HANDLE variable handle = %u\n", handle);
	printf("Type UWND variable hwnd = %u\n", hwnd);
	printf("Type HINSTANCE variable hInstance = %u\n", hInstance);

	MY_INT x_hk = 90;
	MY_INT y_hk = 90;
	MY_INT ret_hk;

	ret_hk = Add(x_hk, y_hk);
	printf("ret = %d", ret_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

MY_INT Add(MY_INT a, MY_INT b)
{
	//code
	MY_INT c_hk;
	c_hk = a + b;
	return(c_hk);
}