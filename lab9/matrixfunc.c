#include <stdio.h>
#include "matrixfunc.h"

void clear(void){
    int k;
    while((k = getchar()) != '\n' && k != EOF);
}

void show_matrix(int *matptr, size_t rows, size_t cols){
    for (int i = 0; i<rows;i++){
        printf("Ряд %d:\n", i);
        for (int j = 0; j<cols;j++){
            int *element= matptr+i * cols +j;
            printf("Столбец %d: %d, адрес: %p\n",j,*element,*element);
        }
        printf("\n");
    }
}

int fill_matrix(int *matptr, size_t rows, size_t cols){
    int r,val;
    for (int i= 0; i<rows;i++){
        for (int j = 0;j<cols;j++){

            while(1){
                printf("Матрица[%d][%d] = ",i,j);
                r = scanf("%d", &val);
                if(r == 1){
                    *(matptr +i * cols + j) = val;
                    break;
                }
                else if (r == EOF){
                    return -1;
                }
                else{
                    printf("Попробуйте снова\n");
                    clear();
                }
            }
        }
        printf("\n");
    }
    return 0;
}

//5
int summatrix(int *matptr, size_t rows, size_t cols, long long *result){
    long long sum = 0;
    for (int i = 0;i<rows;i++){
        for (int j = 0;j<cols;j++){
            sum += *(matptr + i * cols + j);
        }
    }
    *result = sum;
    return 1;
}

//17
int matrix_range(int *matptr, size_t rows, size_t cols,int k, int m, long long *result){
    long long sum = 0;
    int value;
    for (int i=0;i<rows;i++){
        for (int j = 0;j<cols;j++){
            value = *(matptr + i * cols + j);

            if (value >=k && value <=m){
                sum+=value;
            }
        }
    }
    *result = sum;
    return 1;
}

//26
int sec_diag_sum(int *matptr, size_t rows,size_t cols, long long *result){
    long long sum = 0;
    if (rows!=cols){
        return 0;
    }
    for (int i = 0;i<rows;i++){
        sum += *(matptr + i * cols + (cols - 1 -i));
    }
    *result=sum;
    return 1;
}



