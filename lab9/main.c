#include <stdio.h>
#include "matrixfunc.h"

#define MAXSIZE 1000
char commands(void){
    char command;
    int n;

    while(1){
        printf("a-Задать размер матрицы(строки, столбцы)\n");
        printf("b-Заполнить матрицу\n");
        printf("с-Представление матрицы(значения,адреса элементов)\n");
        printf("d-Вычисление суммы всех элементов матрицы\n");
        printf("e-Вычисление суммы элементов, в диапазоне k-m\n");
        printf("f-Вычисление суммы элементов побочной диагонали матрицы\n");
        printf("g-Выход\n");
        printf("Выберите пункт: ");
        n = scanf(" %c",&command);
        clear();
        if (n == 1){
            if(command >= 'a' && command <= 'g'){
                return command;
            }
            else{
                printf("Неверный пункт\n");
            }
        }
        else if (n == EOF){
            return 'g';
        }
        else{
            printf("Неверный ввод\n");
        }
    }
}





int setsize(size_t *rows, size_t *cols){
    long long c1,c2;
    int n;
    while(1){
        printf("Введите количество строк и столбцов: ");
        n = scanf("%lld %lld",&c1,&c2);
        clear();
        if (n == 2){
            if(c1>0&& c1<=MAXSIZE && c2 > 0 && c2<=MAXSIZE){
                *rows = c1;
                *cols = c2;
                return 0;
            }
            else{
                printf("Размер должен быть от 1 до %d, попробуйте снова: \n", MAXSIZE);
            }
        }
        else if(n == EOF){
            return -1;
        }
        else{
            printf("Неверный ввод, попробуйте снова: \n");
        }
    }
}

int main(void){
    int matrix[MAXSIZE * MAXSIZE];
    int *matptr = matrix;
    size_t rows, cols;
    size_t t1=0, t2=0;
    int n_set = 0;
    int status;
    int filled=0;
    int k,m,n;
    long long result;
    char command;
    while(1){
        command = commands();
        switch(command){
            case 'a':
                status = setsize(&t1,&t2);
                if (status == -1){
                    return 0;
                }
                if ((t1>0) && (t2>0)){
                    rows=t1;
                    cols=t2;
                    n_set=1;
                    filled =0 ;
                }
                else {
                    printf("Размер должен быть больше 0");
                }
                break;

            case 'b':
                if (n_set == 0){
                    printf("Сначала установите размер\n");
                    break;
                }
                status = fill_matrix(matptr, rows, cols);
                if (status ==-1){
                    return 0;
                }
                filled =1;
                break;

            case 'c':
                if (n_set == 0 || filled == 0){
                    printf("Сначала установите размер и заполните матрицу\n");
                    break;
                }
                show_matrix(matptr, rows, cols);
                break;

            case 'd':
                if (n_set == 0 || filled == 0){
                    printf("Сначала установите размер и заполните матрицу\n");
                    break;
                }
                
                status = summatrix(matptr, rows, cols,&result);
                if (status == 1){
                    printf("Сумма элементов матрицы: %lld\n", result);
                }
                break;

            case 'e':
                if (n_set == 0 || filled == 0){
                    printf("Сначала установите размер и заполните матрицу\n");
                    break;
                }

                while(1){
                    printf("Введите границы k-m: ");

                    n=scanf("%d %d", &k,&m);
                    clear();

                    if(n==EOF){
                        return 0;
                    }

                    if(n==2 && k<=m){
                        break;
                    }
                    else{
                        printf("Неверный ввод.\n");
                    }
                }

                status= matrix_range(matptr, rows, cols, k, m, &result);

                if (status == 1){
                    printf("Сумма элементов в диапазоне [%d:%d]: %lld\n", k,m,result);
                }
                break;

            case 'f':
                if (n_set == 0 || filled == 0){
                    printf("Сначала установите размер и заполните матрицу\n");
                    break;
                }
                if (rows != cols){
                    printf("Матрица должна быть квадратной\n");
                    break;
                }
                status = sec_diag_sum(matptr,rows, cols,&result);
                if(status == 1){
                    printf("Сумма элементов побочной диагонали: %lld\n",result);
                }
                break;

            case 'g':
                return 0;

        }
    }
}























