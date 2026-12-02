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
    int i, j, k, k0;
    int c0, c1, c2, c3, c4, c5, c6, c7;
    int d0, d1, d2, d3, d4, d5, d6, d7;

    if (N % 2) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                c0 = 0;
                for (k = 0; k < M; k++)
                    c0 += A[i][k] * B[k][j];
                C[i][j] = c0;
            }
        }
        return;
    }

    for (j = 0; j < N; j += 8) {
        for (k0 = 0; k0 < M; k0 += 8) {
            for (i = 0; i + 1 < N; i += 2) {
                c0 = c1 = c2 = c3 = c4 = c5 = c6 = c7 = 0;
                d0 = d1 = d2 = d3 = d4 = d5 = d6 = d7 = 0;

                for (k = k0; k < k0 + 8 && k < M; k++) {
                    c0 += A[i][k]     * B[k][j + 0];
                    c1 += A[i][k]     * B[k][j + 1];
                    c2 += A[i][k]     * B[k][j + 2];
                    c3 += A[i][k]     * B[k][j + 3];
                    c4 += A[i][k]     * B[k][j + 4];
                    c5 += A[i][k]     * B[k][j + 5];
                    c6 += A[i][k]     * B[k][j + 6];
                    c7 += A[i][k]     * B[k][j + 7];

                    d0 += A[i + 1][k] * B[k][j + 0];
                    d1 += A[i + 1][k] * B[k][j + 1];
                    d2 += A[i + 1][k] * B[k][j + 2];
                    d3 += A[i + 1][k] * B[k][j + 3];
                    d4 += A[i + 1][k] * B[k][j + 4];
                    d5 += A[i + 1][k] * B[k][j + 5];
                    d6 += A[i + 1][k] * B[k][j + 6];
                    d7 += A[i + 1][k] * B[k][j + 7];
                }

                if (k0 == 0) {
                    C[i][j + 0] = c0;
                    C[i][j + 1] = c1;
                    C[i][j + 2] = c2;
                    C[i][j + 3] = c3;
                    C[i][j + 4] = c4;
                    C[i][j + 5] = c5;
                    C[i][j + 6] = c6;
                    C[i][j + 7] = c7;
                    C[i + 1][j + 0] = d0;
                    C[i + 1][j + 1] = d1;
                    C[i + 1][j + 2] = d2;
                    C[i + 1][j + 3] = d3;
                    C[i + 1][j + 4] = d4;
                    C[i + 1][j + 5] = d5;
                    C[i + 1][j + 6] = d6;
                    C[i + 1][j + 7] = d7;
                } else {
                    C[i][j + 0] += c0;
                    C[i][j + 1] += c1;
                    C[i][j + 2] += c2;
                    C[i][j + 3] += c3;
                    C[i][j + 4] += c4;
                    C[i][j + 5] += c5;
                    C[i][j + 6] += c6;
                    C[i][j + 7] += c7;
                    C[i + 1][j + 0] += d0;
                    C[i + 1][j + 1] += d1;
                    C[i + 1][j + 2] += d2;
                    C[i + 1][j + 3] += d3;
                    C[i + 1][j + 4] += d4;
                    C[i + 1][j + 5] += d5;
                    C[i + 1][j + 6] += d6;
                    C[i + 1][j + 7] += d7;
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
