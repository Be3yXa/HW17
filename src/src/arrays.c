#define _CRT_SECURE_NO_WARNINGS
#include "arrays.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define EPS 1e-6

void selectionSort(double* a, int n) {
    if (a == NULL || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        double* min_ptr = a + i;
        for (double* curr = a + i + 1; curr < a + n; curr++) {
            if (*curr < *min_ptr) {
                min_ptr = curr;
            }
        }
        if (min_ptr != a + i) {
            double temp = *(a + i);
            *(a + i) = *min_ptr;
            *min_ptr = temp;
        }
    }
}

double* full_elements(double* ptr_array, int size) {
    if (ptr_array == NULL || size <= 0) {
        return NULL;
    }
    double a = 0.0;
    double b = 2.0;
    double h = (size > 1) ? (b - a) / (size - 1) : 0.0;
    printf("Вычисленный шаг h = %.4lf\n", h);
    for (int i = 0; i < size; i++) {
        double x = a + i * h;
        *(ptr_array + i) = pow(x, 3) + 3.0 * pow(x, 2) - 3.0 * sin(x);
    }
    ptr_array[0] = -5.0;
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    if (ptr_array == NULL || size <= 0) {
        return NULL;
    }
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        *(new_array + i) = trunc(*(ptr_array + i));
    }
    return new_array;
}

int put_elements(double* ptr_array, int size) {
    if (ptr_array == NULL || size <= 0) {
        printf("(пустой массив)\n");
        return -1;
    }
    for (int i = 0; i < size; i++) {
        printf("%.2lf, ", *(ptr_array + i));
    }
    printf("\n");
    return 0;
}

double* insert_k(double* ptr_arr, int* size, int k, double num) {
    if (ptr_arr == NULL || size == NULL || k < 0 || k > *size) {
        return ptr_arr;
    }
    double* temp = (double*)realloc(ptr_arr, (*size + 1) * sizeof(double));
    if (temp == NULL) {
        return ptr_arr;
    }
    ptr_arr = temp;
    for (int i = *size; i > k; i--) {
        *(ptr_arr + i) = *(ptr_arr + i - 1);
    }
    *(ptr_arr + k) = num;
    (*size)++;
    return ptr_arr;
}

double* insert_before_first_neg(double* ptr_arr, int* size) {
    if (ptr_arr == NULL || size == NULL) {
        return ptr_arr;
    }
    for (int i = 0; i < *size; i++) {
        if (*(ptr_arr + i) < 0.0) {
            return insert_k(ptr_arr, size, i, -999.0);
        }
    }
    puts("\nОтрицательных элементов в массиве нет, вставка -999 не выполнена.");
    return ptr_arr;
}

int delete_k(double* ptr_arr, int size, int k) {
    if (ptr_arr == NULL || k < 0 || k >= size) {
        return size;
    }
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}
int delete_less_than_avg(double* ptr_arr, int size) {
    if (ptr_arr == NULL || size <= 0) {
        return 0;
    }
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += *(ptr_arr + i);
    }
    double avg = sum / size;
    printf("\nСреднее арифметическое: %.2lf\n", avg);

    for (int i = 0; i < size; ) {
        if (*(ptr_arr + i) < avg) {
            size = delete_k(ptr_arr, size, i);
        }
        else {
            i++;
        }
    }
    return size;
}

double* copy_from_first_x(const double* ptr_arr, int size, double x, int* out_size) {
    if (out_size != NULL) {
        *out_size = 0;
    }
    if (ptr_arr == NULL || size <= 0 || out_size == NULL) {
        return NULL;
    }
    double* res = NULL;
    int count = 0;
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (!found && fabs(ptr_arr[i] - x) < EPS) {
            found = 1;
        }

        if (found) {
            double* temp = (double*)realloc(res, (count + 1) * sizeof(double));
            if (temp == NULL) {
                free(res);
                *out_size = 0;
                return NULL;
            }
            res = temp;
            res[count] = ptr_arr[i];
            count++;
        }
    }
    if (!found) {
        *out_size = 0;
        return NULL;
    }
    *out_size = count;
    return res;
}