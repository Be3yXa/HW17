#ifndef ARRAYS_H
#define ARRAYS_H

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
void selectionSort(double* a, int n);
double* insert_k(double* ptr_arr, int* size, int k, double num);
double* insert_before_first_neg(double* ptr_arr, int* size);
int delete_k(double* ptr_arr, int size, int k);
int delete_less_than_avg(double* ptr_arr, int size);
double* copy_from_first_x(const double* ptr_arr, int size, double x, int* out_size);

#endif