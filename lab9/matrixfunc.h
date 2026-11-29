#include <stddef.h>

void clear(void);

void show_matrix(int *matptr, size_t rows, size_t cols);

int fill_matrix(int *matptr, size_t rows, size_t cols);

int summatrix(int *matptr, size_t rows, size_t cols, long long *result);

int matrix_range(int *matptr, size_t rows, size_t cols,int k, int m, long long *result);

int sec_diag_sum(int *matptr, size_t rows,size_t cols, long long *result);