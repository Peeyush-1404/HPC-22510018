#include <stdio.h>
#include <omp.h>

#define SIZE 20000000

static int vec[SIZE];
static int res1[SIZE];
static int res2[SIZE];

int main() {
    double start_time, time;
    int chunk_sizes[] = {1, 100, 10000, 100000, 1000000}; // Added more chunk sizes
    int num_chunks = sizeof(chunk_sizes) / sizeof(chunk_sizes[0]);

    omp_set_num_threads(4);

    // --- STATIC Scheduling Analysis ---
    printf("--- STATIC Scheduling Analysis ---\n");
    for (int i = 0; i < num_chunks; i++) {
        start_time = omp_get_wtime();
        #pragma omp parallel for schedule(static, chunk_sizes[i])
        for(int j = 0; j < SIZE; j++) {
            vec[j] = j; 
        }
        time = omp_get_wtime() - start_time;
        printf("Schedule: static,  Chunk: %-7d, Time: %f\n", chunk_sizes[i], time);
    }

    // --- DYNAMIC Scheduling Analysis ---
    printf("\n--- DYNAMIC Scheduling Analysis ---\n");
    for (int i = 0; i < num_chunks; i++) {
        start_time = omp_get_wtime();
        #pragma omp parallel for schedule(dynamic, chunk_sizes[i])
        for(int j = 0; j < SIZE; j++) {
            vec[j] = j; 
        }
        time = omp_get_wtime() - start_time;
        printf("Schedule: dynamic, Chunk: %-7d, Time: %f\n", chunk_sizes[i], time);
    }

    // --- NOWAIT Demonstration ---
    printf("\n--- NOWAIT Demonstration ---\n");
    start_time = omp_get_wtime();
    #pragma omp parallel
    {
        // First loop: Threads that finish early will NOT wait at the end
        #pragma omp for nowait
        for(int i = 0; i < SIZE; i++) {
            res1[i] = vec[i] * 2;
        }

        // Second loop: Threads immediately start this work
        #pragma omp for
        for(int i = 0; i < SIZE; i++) {
            res2[i] = vec[i] + 5;
        }
    }
    time = omp_get_wtime() - start_time;
    printf("Two consecutive loops with nowait took %f seconds.\n", time);
    printf("(Without nowait, this time might be slightly longer as threads would wait at a barrier)\n");

    return 0;
}