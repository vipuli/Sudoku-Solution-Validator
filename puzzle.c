#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "sudoku.h"
#include "result.h"


pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;


int sol[SIZE][SIZE];
int row[SIZE] = {0}; 
int col[SIZE] = {0}; 
int sub[SIZE] = {0}; 
int counter = 0;      

int x;
int y;

int delay;
int thread_args[NUM_THREADS];

int main(int argc, char *argv[]) 
{

    
     
    if (argc != 3) 
    {
        fprintf(stderr, "Usage: %s solution delay\n", argv[0]);
        return 1;
    }

    
    FILE *puzzle = fopen(argv[1], "r");
    if (puzzle == NULL) 
    {
        perror("Error opening file");
        return 1;
    }

    
    for (x = 0; x < SIZE; x++) 
    {
        for (y = 0; y < SIZE; y++) 
        {
            if (fscanf(puzzle, "%d", &sol[x][y]) != 1) 
            {
                fprintf(stderr, "Error, cannot read from the file\n");
                fclose(puzzle);
                return 1;
            }
        }
    }
    
    fclose(puzzle);
    
    
    
    printf("puzzle:\n");
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            printf("%d ", sol[x][y]);
    }
        printf("\n");
}


    // Initialize thread attributes
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
    
    
    delay = atoi(argv[2]);         // Convert delay argument to integer
    if (delay < 1 || delay > 10) 
    {
        fprintf(stderr, "Delay must be an integer from 1 to 10\n");
        return 1;
    }
    
    sleep(delay);
    pthread_t threads[NUM_THREADS * 2];
    
    
    
    
     
    thread_args[0] = 1;                  // Create Thread 1
    
    pthread_create(&threads[0], NULL, Validate_Subgrids, &thread_args[0]);
    
    pthread_create(&threads[1], NULL, Validate_Rows, &thread_args[0]);

    
    
    thread_args[1] = 2;                 // Create Thread 2 
    
    pthread_create(&threads[2], NULL, Validate_Subgrids, &thread_args[1]);
    
    pthread_create(&threads[3], NULL, Validate_Rows, &thread_args[1]);

    
    
    thread_args[2] = 3;              // Create Thread 3 
    
    pthread_create(&threads[4], NULL, Validate_Subgrids, &thread_args[2]);
    
    pthread_create(&threads[5], NULL, Validate_Rows, &thread_args[2]);

    
    
    
    thread_args[3] = 4;       // Create Thread 4 
    
    pthread_create(&threads[6], NULL, Validate_Columns, &thread_args[3]);

    
    for (x = 0; x < NUM_THREADS * 2; x++)     
    {
    
        pthread_join(threads[x], NULL);
    
    }
    
    
    pthread_mutex_lock(&mutex);           // Wait for child threads to finish 
    while (counter < NUM_THREADS * 2) 
    
    {
        pthread_cond_wait(&cond, &mutex);

    } 

    print_results();

    
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}

