#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n, num_threads;
    double start_time, time_taken;

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    // Allocate memory for the arrays
    int *input = (int*)malloc(n * sizeof(int));
    int *output = (int*)malloc(n * sizeof(int));
    // This array will hold the sum of each thread's block
    int *block_sums = (int*)malloc(num_threads * sizeof(int));

    // Initialize input array
    for (int i = 0; i < n; i++) {
        input[i] = 1; // Using 1 for easy verification (output should be 1, 2, 3...)
    }

    printf("\nCalculating Prefix Sum with %d threads...\n", num_threads);
    start_time = omp_get_wtime();

    // --- The Two-Pass Algorithm ---
    #pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
        int chunk_size = n / num_threads;
        int start = thread_id * chunk_size;
        int end = (thread_id == num_threads - 1) ? n : start + chunk_size;
        
        // --- Pass 1: Local Prefix Sums ---
        output[start] = input[start];
        for (int i = start + 1; i < end; i++) {
            output[i] = output[i - 1] + input[i];
        }

        // Store the total sum of this thread's block
        block_sums[thread_id] = output[end - 1];

        // Implicit barrier: all threads wait here until everyone has finished Pass 1
        #pragma omp barrier

        // --- Pass 2: Adjust with offsets (Correction Step) ---
        // A single thread could do this, but we can parallelize it too.
        // Each thread calculates the offset for its block.
        int offset = 0;
        for (int i = 0; i < thread_id; i++) {
            offset += block_sums[i];
        }

        // Add the offset to every element in this thread's block
        for (int i = start; i < end; i++) {
            output[i] += offset;
        }
    }

    time_taken = omp_get_wtime() - start_time;

    printf("Execution Time: %f seconds\n", time_taken);
    //  Print a few values to verify correctness
    printf("Result: output[0]=%d, output[1]=%d, output[%d]=%d\n", 
           output[0], output[1], n - 1, output[n - 1]);
    
    free(input);
    free(output);
    free(block_sums);

    return 0;
}