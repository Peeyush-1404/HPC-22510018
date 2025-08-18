#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX_SIZE 2048

// Using static to avoid stack overflow for large matrices/vectors
static double A[MAX_SIZE][MAX_SIZE];
static double x[MAX_SIZE];
static double y[MAX_SIZE];

// The function performs the multiplication and returns the execution time
double matrix_vector_mul(int size) {
    // Initialize matrix A and vector x
    for (int i = 0; i < size; i++) {
        x[i] = i * 0.5;
        for (int j = 0; j < size; j++) {
            A[i][j] = i + j;
        }
    }

    double start_time = omp_get_wtime();

    // The 'parallel for' directive splits the outer loop iterations (rows) among threads.
    // Each thread calculates a different subset of the 'y' vector elements.
    #pragma omp parallel for
    for (int i = 0; i < size; i++) {
        y[i] = 0.0; // Initialize the element of the result vector
        for (int j = 0; j < size; j++) {
            y[i] += A[i][j] * x[j];
        }
    }

    // Return the calculated time
    return omp_get_wtime() - start_time;
}

int main() {
    int sizes[] = {512, 1024, 2048};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int max_threads;
    double time_sequential, time_parallel, speedup;

    printf("Enter the maximum number of threads to test: ");
    scanf("%d", &max_threads);

    // --- Experiment 1: Performance vs. Data Size ---
    printf("\n--- Analyzing Performance vs. Data Size (Threads fixed at %d) ---\n", max_threads);
    omp_set_num_threads(max_threads);
    for (int i = 0; i < num_sizes; i++) {
        time_parallel = matrix_vector_mul(sizes[i]);
        printf("Size: %d x %d, Threads: %d, Time: %f s\n", sizes[i], sizes[i], max_threads, time_parallel);
    }

    // --- Experiment 2: Performance vs. Threads ---
    int fixed_size = 2048;
    printf("\n--- Analyzing Performance vs. Threads (Size fixed at %d x %d) ---\n", fixed_size, fixed_size);
    
    // Get the sequential baseline time
    omp_set_num_threads(1);
    time_sequential = matrix_vector_mul(fixed_size);
    printf("Threads: 1, Time: %f s (Baseline)\n", time_sequential);

    // Test with increasing numbers of threads
    for (int t = 2; t <= max_threads; t *= 2) {
        omp_set_num_threads(t);
        time_parallel = matrix_vector_mul(fixed_size);
        speedup = time_sequential / time_parallel;
        printf("Threads: %d, Time: %f s, Speedup: %.2fx\n", t, time_parallel, speedup);
    }
    
    return 0;
}