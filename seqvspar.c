#include <stdio.h>
#include <omp.h>

int main() {
    int num_threads;

    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    
    printf("\nSequential Hello:\n");
    for (int i = 0; i < num_threads; i++) {
        printf("Hello from thread %d (Sequential)\n", i);
    }

    printf("\nParallel Hello:\n");
    omp_set_num_threads(num_threads);

    #pragma omp parallel //--> instructs OpenMP to create a team of threads. The number of threads is set by the user's input.
    {
        int tid = omp_get_thread_num();  //--> assigns each thread its unique ID, which it then prints.
       
        printf("Hello from thread %d (Parallel)\n", tid); 
        //--> After the block is finished, the threads "join" back, and the program continues with a single thread
    }

    return 0;
}