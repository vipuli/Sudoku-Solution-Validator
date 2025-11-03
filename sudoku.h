#ifndef CARAT_H
#define CARAT_H

#define SIZE 9

#define NUM_THREADS 4


extern int sol[SIZE][SIZE];
extern int row[SIZE]; 
extern int col[SIZE]; 
extern int sub[SIZE]; 
extern int counter;      


extern pthread_mutex_t mutex;
extern pthread_cond_t cond;



void *Validate_Rows(void *arg);
void *Validate_Columns(void *arg);
void *Validate_Subgrids(void *arg);


#endif 

