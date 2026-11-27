#include "matrixfunc.h"
#include <stdio.h>
#include <wchar.h>

void print_menu(void){
    wprintf(L"\n");
    wprintf(L"a Задать размер матрицы (строки, столбцы)\n");
    wprintf(L"b Заполнить матрицу\n");
    wprintf(L"c Представление матрицы (значения, адреса элементов)\n");
    wprintf(L"d matrix_max - максимальный элемент матрицы\n");
    wprintf(L"e matrix_col_min - минимальный элемент каждого столбца\n");
    wprintf(L"f matrix_row_above_avg_count - количество элементов каждой строки выше среднего значения строки\n");
    wprintf(L"g Выход\n");
    wprintf(L"Выберите пункт: ");
    fflush(stdout);
}

int matrix_max(int *matptr, size_t rows, size_t cols){
    size_t i;
    size_t j;
    int max;

    if (rows == 0 || cols == 0)
        return 0;
    max = *matptr;
    for (i = 0; i < rows; i++){
        for (j = 0; j < cols; j++){
            if (*(matptr + i * cols + j) > max)
                max = *(matptr + i * cols + j);
        }
    }
    return max;
}

void matrix_col_min(int *matptr, size_t rows, size_t cols){
    size_t i;
    size_t j;
    int min;

    for (j = 0; j < cols; j++){
        min = *(matptr + j);
        for (i = 1; i < rows; i++){
            if (*(matptr + i * cols + j) < min)
                min = *(matptr + i * cols + j);
        }
        wprintf(L"Столбец %zu: минимум %d\n", j + 1, min);
    }
}

void matrix_row_above_avg_count(int *matptr, size_t rows, size_t cols){
    size_t i;
    size_t j;
    double sum;
    double average;
    int count;

    for (i = 0; i < rows; i++){
        sum = 0;
        for (j = 0; j < cols; j++)
            sum += *(matptr + i * cols + j);
        average = sum / cols;
        count = 0;
        for (j = 0; j < cols; j++){
            if (*(matptr + i * cols + j) > average)
                count++;
        }
        wprintf(L"Строка %zu: элементов выше среднего %d\n", i + 1, count);
    }
}