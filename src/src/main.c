#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "arrays.h"

int main(void) {
    setlocale(LC_ALL, "RUS");
    int size;
    puts("Введите размер массива:");
    scanf("%d", &size);
    double* ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("Ошибка выделения памяти.");
        return -1;
    }
    full_elements(ptr_array, size);
    double* new_ptr_array = calc_elements(ptr_array, size);
    if (new_ptr_array == NULL) {
        puts("Ошибка выделения памяти под новый массив.");
        free(ptr_array);
        return -1;
    }
    printf("\nИсходный массив (y = x^3 + 3x^2 - 3sin(x)):\n");
    put_elements(ptr_array, size);
    printf("\nНовый массив (без дробной части):\n");
    put_elements(new_ptr_array, size);
    selectionSort(new_ptr_array, size);
    printf("\nНовый массив после сортировки selectionSort:\n");
    put_elements(new_ptr_array, size);
    new_ptr_array = insert_before_first_neg(new_ptr_array, &size);
    printf("\nМассив после попытки вставки -999 перед первым отрицательным (размер %d эл.):\n", size);
    put_elements(new_ptr_array, size);
    int current_size = delete_less_than_avg(new_ptr_array, size);
    printf("\nМассив после удаления элементов меньше среднего (осталось %d эл.):\n", current_size);
    put_elements(new_ptr_array, current_size);
    double x;
    printf("\nВведите число X для формирования нового массива (с первого вхождения X до конца): ");
    scanf("%lf", &x);
    int sub_size = 0;
    double* sub_array = copy_from_first_x(new_ptr_array, current_size, x, &sub_size);
    if (sub_array == NULL) {
        printf("Элемент %.2lf не найден в массиве (возвращён NULL, размер = %d).\n", x, sub_size);
    }
    else {
        printf("Новый динамический массив (размер %d эл.):\n", sub_size);
        put_elements(sub_array, sub_size);
        free(sub_array);
    }
    free(ptr_array);
    free(new_ptr_array);
    return 0;
}