/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
	int x0,x1,x2,x3,x4,x5,x6,x7;
	for(int i=0;i<N;i+=8)
	{
		for(int j=0;j<M;j+=8)
		{
			for(int k=i;k<i+8;k++)
			{
				for(int l=j;l<j+8;l++)
				{
					C[k][l]=0;
				}
			}
			for(int k=0;k<M;k++)
			{
				x0=B[k][j];
				x1=B[k][j+1];
				x2=B[k][j+2];
				x3=B[k][j+3];
				x4=B[k][j+4];
				x5=B[k][j+5];
				x6=B[k][j+6];
				x7=B[k][j+7];
				for(int l=i;l<i+8;l++)
				{
					int x=A[l][k];
					C[l][j]+=x*x0;
					C[l][j+1]+=x*x1;
					C[l][j+2]+=x*x2;
					C[l][j+3]+=x*x3;
					C[l][j+4]+=x*x4;
					C[l][j+5]+=x*x5;
					C[l][j+6]+=x*x6;
					C[l][j+7]+=x*x7;
				}
			}
		}
	}
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
