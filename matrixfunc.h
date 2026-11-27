#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

void print_menu(void);
int matrix_max(int *matptr, size_t rows, size_t cols);
void matrix_col_min(int *matptr, size_t rows, size_t cols);
void matrix_row_above_avg_count(int *matptr, size_t rows, size_t cols);

#endif