#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

FILE *fp2;
    
#define XDIM 1000
#define YDIM 1000

// We return the pointer
double **alloc_matrix(void) /* Allocate the array */
{

    double **array= calloc((int)XDIM, sizeof(double *));
    unsigned short int i;
    
    for(i = 0; i < XDIM; i++)
        array[i] = calloc((int)YDIM, sizeof(double));


    return array;
}


void fill(double** arr) {
    /* fill the array with random values */
    unsigned short int i, j;
    srand ( 10 );

    for(i = 0 ; i < XDIM ; i++)
        for(j = 0 ; j < YDIM ; j++)
            arr[i][j] = (double)(rand() % 100);
}

void compute(double** arr){
    /* Computes the kernell */
    __int8_t kern[3][3] = {{0, -1, 0},{-1, 5, -1},{0, -1, 0}};
    double tmp_sum[9];
    double accum=0;
    unsigned short int i, j;
    for(i=0; i<XDIM; i++){
        for(j=0; j<YDIM; j++){
            
            if(i >= 1 && j >=1 && i < XDIM-1 && j <YDIM-1){
                tmp_sum[0] = (2*(2*kern[0][0] * arr[i - 1][j - 1])/1000 + 1);
                tmp_sum[1] = (2*(2*kern[0][1] * arr[i - 1][j])/1000+ 1);
                tmp_sum[2] = (2*(2*kern[0][2] * arr[i - 1][j + 1])/1000 + 1);
                tmp_sum[3] = (2*(2*kern[1][0] * arr[i][j - 1])/1000 + 1);
                tmp_sum[4] = (2*(2*kern[1][1] * arr[i][j])/1000 + 1);
                tmp_sum[5] = (2*(2*kern[1][2] * arr[i][j + 1])/1000 + 1);
                tmp_sum[6] = (2*(2*kern[2][0] * arr[i + 1][j - 1])/1000 + 1);
                tmp_sum[7] = (2*(2*kern[2][1] * arr[i + 1][j])/1000 + 1);
                tmp_sum[8] = (2*(2*kern[2][2] * arr[i + 1][j + 1])/1000 + 1);

                accum=0;
                accum = tmp_sum[0] + tmp_sum[1] + tmp_sum[2] + tmp_sum[3] + tmp_sum[4] + tmp_sum[5] + tmp_sum[6] + tmp_sum[7] + tmp_sum[8];  
            }
        
            arr[i][j] = accum;
        }
    }   
}



void print(double** arr) {
    /* Print the array */
    fp2 = fopen("log_opt.txt", "a");

    unsigned short int i, j;
    for(i = 0 ; i < XDIM ; i++)
        for(j = 0 ; j < YDIM ; j++)
            fprintf(fp2, "array[%d][%d] = %f\n", i, j, arr[i][j]);
}

void free_matrix(double** arr){

    unsigned short int i;
    for(i=0; i<XDIM; i++){
        free(arr[i]);

    }
    free(arr);
}




int main(void)
{

    double **arr;

    arr = alloc_matrix();
    fill(arr);
    compute(arr);
    print(arr);
    
    free_matrix(arr);
    return 0;
}