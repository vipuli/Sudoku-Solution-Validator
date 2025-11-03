#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "sudoku.h"

int thread_status[NUM_THREADS];

int thread_id;
int row_start;
int valid_rows;
int valid_columns;
int subgrid_start;
int valid_subgrids;
int num;



void *Validate_Rows(void *arg) 
{
    int x, y;
    
    thread_id = *((int *)arg);
    row_start = (thread_id - 1) * 3;
    valid_rows = 0;
    
    
    for (x = row_start; x < row_start + 3; x++) 
    {
        for (y = 0; y < SIZE; y++) 
        {
            num = sol[x][y];
            
            if (row[x] & (1 << (num - 1))) 
            {
                printf("Thread ID-%d: Duplicate found in row %d\n", thread_id, x + 1);
                pthread_exit(NULL);
            
             }
            
            row[x] |= (1 << (num - 1));
        }
        
        valid_rows++;
    }

   
    pthread_mutex_lock(&mutex);
    counter += valid_rows;
    thread_status[thread_id - 1] = 1;
    
    if (counter == SIZE * 3) {
        printf("Thread ID-%d is the last thread.\n", thread_id);
        pthread_cond_signal(&cond);
    
    }
    
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);

}


void *Validate_Columns(void *arg) 
{
    int x, y;
    
    thread_id = *((int *)arg);
    valid_columns = 0;

    
    for (y = 0; y < SIZE; y++) 
    {
        for (x = 0; x < SIZE; x++) 
        {
            num = sol[x][y];
            
            if (col[y] & (1 << (num - 1))) 
            {
                printf("Thread ID-%d: Duplicate found in column %d\n", thread_id, y + 1);
                pthread_exit(NULL);
            }
            
            col[y] |= (1 << (num - 1));
        }
        
        valid_columns++;
    
    }

    
    pthread_mutex_lock(&mutex);
    counter += valid_columns;
    thread_status[thread_id - 1] = 1;
    
    if (counter == SIZE * 3) {
        printf("Thread ID-%d is the last thread.\n", thread_id);
        pthread_cond_signal(&cond);
    
    }
    
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);

}



void *Validate_Subgrids(void *arg) 
{

    int x, y;
    
    thread_id = *((int *)arg);
    subgrid_start = (thread_id - 1) * 3;
    valid_subgrids = 0;
    

    
    for (x = subgrid_start; x < subgrid_start + 3; x++) 
    {
        for (y = 0; y < SIZE; y++) 
        {
            num = sol[x][y];
            
            if (sub[x] & (1 << (num - 1))) 
            {
                printf("Thread ID-%d: Duplicate found in sub-grid %d\n", thread_id, x + 1);
                pthread_exit(NULL);
            }
            
            sub[x] |= (1 << (num - 1));
        }
        
        valid_subgrids++;
    
    }

    
    pthread_mutex_lock(&mutex);
    counter += valid_subgrids;
    thread_status[thread_id - 1] = 1;
    
    if (counter == SIZE * 3) {
        printf("Thread ID-%d is the last thread.\n", thread_id);
        pthread_cond_signal(&cond);
    
    }
    
    pthread_mutex_unlock(&mutex);
    
    
    pthread_exit(NULL);

}





