#include "matrixfunc.h"
#include <locale.h>
#include <wchar.h>

/*
a Задать размер матрицы (строки, столбцы)
b Заполнить матрицу
c Представление матрицы (значения, адреса элементов)
d matrix_max - максимальный элемент матрицы
e matrix_col_min - минимальный элемент каждого столбца
f matrix_row_above_avg_count - количество элементов каждой строки выше среднего значения строки
g Выход
Выберите пункт: _
*/

static void clear_input(void){
    wint_t c;

    while ((c = getwchar()) != L'\n' && c != WEOF);
}

int main(void){
    wint_t choice;
    int i;
    int j;
    int rows = 0;
    int cols = 0;
    int is_filled = 0;
    int matrix[10000] = {0};

    setlocale(LC_ALL, "");
    print_menu();

    while (((choice = getwchar()) != WEOF) && (choice != L'g')){
        switch(choice){
            case L'\n':
            case L' ':
            break;

            case L'a':
            wprintf(L"Введите количество строк и столбцов (1-100): ");
            if (wscanf(L"%d %d", &rows, &cols) != 2 || rows < 1 || rows > 100 || cols < 1 || cols > 100){
                wprintf(L"Некорректный размер матрицы\n");
                rows = 0;
                cols = 0;
                clear_input();
            }
            is_filled = 0;
            print_menu();
            break;

            case L'b':
            if (rows == 0){
                wprintf(L"Вы не задали размер матрицы!\n");
            }
            else{
                wprintf(L"Введите элементы матрицы (всего %d):\n", rows * cols);
                is_filled = 1;
                for (i = 0; i < rows && is_filled; i++){
                    wprintf(L"Строка %d:\n", i + 1);
                    for (j = 0; j < cols; j++){
                        if (wscanf(L"%d", matrix + i * cols + j) != 1){
                            wprintf(L"Некорректный ввод элемента\n");
                            is_filled = 0;
                            clear_input();
                            break;
                        }
                    }
                }
            }
            print_menu();
            break;

            case L'c':
            if (rows == 0){
                wprintf(L"Вы не задали размер матрицы!\n");
            }
            else{
                wprintf(L"Матрица:\n");
                for (i = 0; i < rows; i++){
                    for (j = 0; j < cols; j++)
                        wprintf(L"%d\t", *(matrix + i * cols + j));
                    wprintf(L"\n");
                }
                wprintf(L"Адреса:\n");
                for (i = 0; i < rows; i++){
                    for (j = 0; j < cols; j++)
                        wprintf(L"%p ", (void *)(matrix + i * cols + j));
                    wprintf(L"\n");
                }
            }
            print_menu();
            break;

            case L'd':
            if (rows == 0){
                wprintf(L"Вы не задали размер матрицы!\n");
            }
            else if (!is_filled){
                wprintf(L"Вы не заполнили матрицу!\n");
            }
            else{
                wprintf(L"Максимальный элемент матрицы: %d\n", matrix_max(matrix, rows, cols));
            }
            print_menu();
            break;

            case L'e':
            if (rows == 0){
                wprintf(L"Вы не задали размер матрицы!\n");
            }
            else if (!is_filled){
                wprintf(L"Вы не заполнили матрицу!\n");
            }
            else{
                matrix_col_min(matrix, rows, cols);
            }
            print_menu();
            break;

            case L'f':
            if (rows == 0){
                wprintf(L"Вы не задали размер матрицы!\n");
            }
            else if (!is_filled){
                wprintf(L"Вы не заполнили матрицу!\n");
            }
            else{
                matrix_row_above_avg_count(matrix, rows, cols);
            }
            print_menu();
            break;

            default:
            wprintf(L"Нет такого пункта меню\n");
            clear_input();
            print_menu();
            break;
        }
    }
    wprintf(L"\n");
    return 0;
}