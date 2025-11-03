#ifndef RESULT_H
#define RESULT_H

#define SIZE 9

#define NUM_THREADS 4 

extern int sol[SIZE][SIZE];
extern int row[SIZE]; 
extern int col[SIZE]; 
extern int sub[SIZE]; 
extern int counter;      


extern int thread_status[NUM_THREADS];


void print_results();


#endif 
