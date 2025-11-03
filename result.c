#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "result.h"

// Check invalidity 
int invalid_rows = 0;
int invalid_cols = 0;
int invalid_subgrids = 0;
int valid_count;


void print_results() 
{
    int x;
     
    
    for (x = 0; x < SIZE; x++) 
    {
        if (row[x] == 0) 
        {
            printf("Thread ID-%d: row %d is invalid\n", x / 3 + 1, x + 1);
            invalid_rows++;
        }
        if (col[x] == 0) 
        {
            printf("Thread ID-%d: column %d is invalid\n", 4, x + 1);
            invalid_cols++;
        }
        if (sub[x] == 0) 
        {
            printf("Thread ID-%d: sub-grid %d is invalid\n", x / 3 + 1, x + 1);
            invalid_subgrids++;
        }
    
    }
    

    // Print thread validation statuses
    printf("Thread ID-1: %s\n", thread_status[0] ? "valid" : "invalid");
    
    printf("Thread ID-2: %s\n", thread_status[1] ? "valid" : "invalid");
    
    printf("Thread ID-3: %s\n", thread_status[2] ? "valid" : "invalid");
    
    printf("Thread ID-4: %s\n", thread_status[3] ? "valid" : "invalid");

    
    

    // Print total count
    valid_count = SIZE * 3 - invalid_rows - invalid_cols - invalid_subgrids;
    
    printf("There are in total %d valid rows, columns, and sub-grids\n", valid_count);
    
    
    
    if (invalid_rows + invalid_cols + invalid_subgrids > 0) 
    {
    
        printf("The solution is invalid.\n");
    
    } 
    
    else 
    {
    
        printf("The solution is valid.\n");
    }

}

