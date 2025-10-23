#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

FILE *fp;
    
#define XDIM 1000
#define YDIM 1000

// We return the pointer
float **alloc_matrix(void) /* Allocate the array */
{

    float **array= calloc((size_t)XDIM, sizeof(float *));
    unsigned short int i;
    
    for(i = 0; i < XDIM; i++)
        array[i] = calloc((size_t)YDIM, sizeof(float));


    return array;
}


void fill(float** arr) {
    /* fill the array with random values */
    unsigned short int i, j;
    srand((unsigned)time(NULL));

    for(i = 0 ; i < XDIM ; i++)
        for(j = 0 ; j < YDIM ; j++)
            arr[i][j] = (float)(rand() % 100);
}

void compute(float** arr){
    /* Computes the kernell */
    __int8_t kern[3][3] = {{0, -1, 0},{-1, 5, -1},{0, -1, 0}};
    double tmp_sum[9];
    float accum= 0;
    unsigned short int i, j;
    for(i=0; i<XDIM; i++){
        for(j=0; j<YDIM; j++){
            if(i >= 1 && j >=1 && i < XDIM-1 && j <YDIM-1){
                tmp_sum[0] = (2*(2*kern[0][0] * arr[i - 1][j - 1])/1000 + 1);
                tmp_sum[1] = (2*(2*kern[0][1] * arr[i - 1][j])/1000 + 1);
                tmp_sum[2] = (2*(2*kern[0][2] * arr[i - 1][j + 1])/1000 + 1);
                tmp_sum[3] = (2*(2*kern[1][0] * arr[i][j - 1])/1000 + 1);
                tmp_sum[4] = (2*(2*kern[1][1] * arr[i][j])/1000 + 1);
                tmp_sum[5] = (2*(2*kern[1][2] * arr[i][j + 1])/1000 + 1);
                tmp_sum[6] = (2*(2*kern[2][0] * arr[i + 1][j - 1])/1000 + 1);
                tmp_sum[7] = (2*(2*kern[2][1] * arr[i + 1][j])/1000 + 1);
                tmp_sum[8] = (2*(2*kern[2][2] * arr[i + 1][j + 1])/1000 + 1);

                accum = tmp_sum[0] + tmp_sum[1] + tmp_sum[2] + tmp_sum[3] + tmp_sum[4] + tmp_sum[5] + tmp_sum[6] + tmp_sum[7] + tmp_sum[8];  
            }
        
            arr[i][j] = accum;
        }
    }   
}



void print(float** arr) {
    /* Print the array */
    fp = fopen("log.txt", "a");

    unsigned short int i, j;
    for(i = 0 ; i < XDIM ; i++)
        for(j = 0 ; j < YDIM ; j++)
            fprintf(fp, "array[%d][%d] = %f\n", i, j, arr[i][j]);

    fclose(fp);
}

void free_matrix(float** arr){

    unsigned short int i;
    for(i=0; i<XDIM; i++){
        free(arr[i]);

    }
    free(arr);
}


int main(void)
{

    float **arr;

    arr = alloc_matrix();
    fill(arr);
    compute(arr);
    print(arr);
    free_matrix(arr);

    return 0;
}