#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX_SIZE 1024 // Use a power of 2 for better memory alignment

// Using static to avoid stack overflow for large matrices
static double A[MAX_SIZE][MAX_SIZE];
static double B[MAX_SIZE][MAX_SIZE];
static double B_transposed[MAX_SIZE][MAX_SIZE]; // To store the transposed matrix
static double C[MAX_SIZE][MAX_SIZE];

int main() {
    int n, num_threads;
    double start_time, time_taken;

    printf("Enter Matrix Size (e.g., 512, 1024): ");
    scanf("%d", &n);
    if (n > MAX_SIZE) {
        printf("Size exceeds MAX_SIZE. Exiting.\n");
        return 1;
    }

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    // Initialize matrices A and B with some values
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = (double)(i + j);
            B[i][j] = (double)(i - j);
            C[i][j] = 0.0;
        }
    }

    printf("\nPerforming Optimized Matrix-Matrix Multiplication...\n");
    start_time = omp_get_wtime();

    // --- Step 1: Transpose Matrix B (Sequential but fast memory access) ---
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            B_transposed[i][j] = B[j][i];
        }
    }

    // --- Step 2: Perform multiplication using the transposed matrix (Parallel part) ---
    // This is the main computational loop, parallelized with OpenMP.
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0; // Use a temporary variable for the sum
            for (int k = 0; k < n; k++) {
                // Accessing B_transposed row-wise is much faster
                sum += A[i][k] * B_transposed[j][k];
            }
            C[i][j] = sum;
        }
    }

    time_taken = omp_get_wtime() - start_time;

    printf("Matrix Size: %d x %d\n", n, n);
    printf("Threads used: %d\n", num_threads);
    printf("Execution Time: %f seconds\n", time_taken);
    //  Print a corner of the result matrix to verify correctness
    printf("Result C[0][0]: %f\n", C[0][0]);
    printf("Result C[%d][%d]: %f\n", n - 1, n - 1, C[n-1][n-1]);

    return 0;
}