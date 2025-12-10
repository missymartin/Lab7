#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20
#define NUM_THREADS 10

int matA[MAX][MAX]; 
int matB[MAX][MAX]; 

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX]; 
int matProductResult[MAX][MAX]; 

//int MAX;

void fillMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i<MAX; i++) {
        for(int j = 0; j<MAX; j++) {
            matrix[i][j] = rand()%10+1;
        }
    }
}

void printMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i<MAX; i++) {
        for(int j = 0; j<MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the sum of the
// values at the coordinates of matA and matB.
void* computeSum(void* args) { // pass in the number of the ith thread
    int thread_id = *((int*)args);
    free(args);
    int total_cells = MAX * MAX;
    int cells_per_thread = total_cells/NUM_THREADS;
    int start_cell = thread_id * cells_per_thread;
    int end_cell = (thread_id == NUM_THREADS-1) ? total_cells : start_cell + cells_per_thread;
    for(int cell = start_cell; cell < end_cell; cell++){
        int i = cell /MAX;
        int j = cell % MAX;
        matSumResult[i][j] = matA[i][j] + matB[i][j];
    }
    return NULL;
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the difference of the
// values at the coordinates of matA and matB.
void* computeDiff(void* args) { // pass in the number of the ith thread
    int thread_id = *((int*)args);
    free(args);
    int total_cells = MAX * MAX;
    int cells_per_thread = total_cells/NUM_THREADS;
    int start_cell = thread_id * cells_per_thread;
    int end_cell = (thread_id == NUM_THREADS-1) ? total_cells : start_cell + cells_per_thread;
    for(int cell = start_cell; cell < end_cell; cell++){
        int i = cell /MAX;
        int j = cell % MAX;
        matDiffResult[i][j] = matA[i][j] - matB[i][j];
    }
    
    return NULL;
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the inner product
// of matA and matB.
void* computeProduct(void* args) { // pass in the number of the ith thread
    int thread_id = *((int*)args);
    free(args);
    int total_cells = MAX * MAX;
    int cells_per_thread = total_cells/NUM_THREADS;
    int start_cell = thread_id * cells_per_thread;
    int end_cell = (thread_id == NUM_THREADS-1) ? total_cells : start_cell + cells_per_thread;
    for(int cell = start_cell; cell < end_cell; cell++){
        int i = cell /MAX;
        int j = cell % MAX;
        matProductResult[i][j] = 0;
        for(int k = 0; k<MAX; k++){
            matProductResult[i][j] += matA[i][k] * matB[k][j];
        }

    }
    return NULL;
}


int main() {
    srand(time(0));  // Do Not Remove. Just ignore and continue below.
    
    
    
    // 1. Fill the matrices (matA and matB) with random values.
    fillMatrix(matA);
    fillMatrix(matB);
    // 2. Print the initial matrices.
    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);
    
    // 3. Create pthread_t objects for our threads.
    pthread_t threads[NUM_THREADS];

    // 4. Create a thread for each cell of each matrix operation.
    //compute sum
    for(int t = 0; t < NUM_THREADS; t++){
        int* thread_id = malloc(sizeof(int));
        *thread_id = t;
        pthread_create(&threads[t], NULL, computeSum, thread_id);
    }
    for(int i = 0; i < NUM_THREADS; i++){pthread_join(threads[i], NULL);}
    //compute difference
    for(int t = 0; t < NUM_THREADS; t++){
        int* thread_id = malloc(sizeof(int));
        *thread_id = t;
        pthread_create(&threads[t], NULL, computeDiff, thread_id);
    }
    for(int i = 0; i < NUM_THREADS; i++){pthread_join(threads[i], NULL);}

    //compute product
    for(int t = 0; t < NUM_THREADS; t++){
        int* thread_id = malloc(sizeof(int));
        *thread_id = t;
        pthread_create(&threads[t], NULL, computeProduct, thread_id);
    }
    for(int i = 0; i < NUM_THREADS; i++){pthread_join(threads[i], NULL);}
    
    
    // 5. Wait for all threads to finish.
    
    // 6. Print the results.
    printf("Results:\n");
    printf("Sum:\n");
    printMatrix(matSumResult);
    printf("Difference:\n");
    printMatrix(matDiffResult);
    printf("Product:\n");
    printMatrix(matProductResult);
    return 0;
  
}