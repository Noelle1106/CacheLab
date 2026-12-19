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
    for (int jj = 0; jj+7 < N; jj += 8) {
      for (int kk = 0; kk < M; kk += 8) {
        for (int i = 0; i < N; ++i) {
            int x0=0, x1=0, x2=0, x3=0, x4=0, x5=0, x6=0, x7=0;
            if (kk != 0) {
                x0=C[i][jj]; x1=C[i][jj+1]; x2=C[i][jj+2]; x3=C[i][jj+3];
                x4=C[i][jj+4]; x5=C[i][jj+5]; x6=C[i][jj+6]; x7=C[i][jj+7];
            }
            for (int k = kk; k < M && k < kk+8; ++k) {
                int a = A[i][k];
                x0 += a*B[k][jj];   x1 += a*B[k][jj+1];
                x2 += a*B[k][jj+2]; x3 += a*B[k][jj+3];
                x4 += a*B[k][jj+4]; x5 += a*B[k][jj+5];
                x6 += a*B[k][jj+6]; x7 += a*B[k][jj+7];
            }
            C[i][jj]=x0; C[i][jj+1]=x1; C[i][jj+2]=x2; C[i][jj+3]=x3;
            C[i][jj+4]=x4; C[i][jj+5]=x5; C[i][jj+6]=x6; C[i][jj+7]=x7;
        }
      }
    }
    for (int j = N - N%8; j < N; ++j)
        for (int i = 0; i < N; ++i) {
            int sum = 0;
            for (int k = 0; k < M; ++k) sum += A[i][k]*B[k][j];
            C[i][j] = sum;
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
