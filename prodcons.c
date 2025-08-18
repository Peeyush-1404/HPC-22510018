#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define BUFFER_SIZE 5
#define MAX_ITEMS 20 // Total items to produce/consume

// Shared resources
int buffer[BUFFER_SIZE];
int count = 0; // Number of items in the buffer
int in = 0;    // Index to produce next item
int out = 0;   // Index to consume next item

int main() {
    omp_set_num_threads(2); // We need at least 2 threads

    // This directive creates two parallel sections of work.
    // One thread will be assigned to the producer, another to the consumer.
    #pragma omp parallel sections
    {
        // --- PRODUCER SECTION ---
        #pragma omp section
        {
            int produced_count = 0;
            while (produced_count < MAX_ITEMS) {
                // Busy-wait if the buffer is full
                while (count == BUFFER_SIZE);

                // The 'critical' section ensures only one thread (producer or consumer)
                // can access the shared buffer and counters at a time.
                #pragma omp critical
                {
                    // Produce an item and add it to the buffer
                    int item = rand() % 100;
                    buffer[in] = item;
                    in = (in + 1) % BUFFER_SIZE;
                    count++;
                    produced_count++;
                    printf("Producer produced item %d (Buffer size: %d)\n", item, count);
                }
            }
        }

        // --- CONSUMER SECTION ---
        #pragma omp section
        {
            int consumed_count = 0;
            while (consumed_count < MAX_ITEMS) {
                // Busy-wait if the buffer is empty
                while (count == 0);
                
                #pragma omp critical
                {
                    // Consume an item from the buffer
                    int item = buffer[out];
                    out = (out + 1) % BUFFER_SIZE;
                    count--;
                    consumed_count++;
                    printf("--> Consumer consumed item %d (Buffer size: %d)\n", item, count);
                }
            }
        }
    }
    return 0;
}