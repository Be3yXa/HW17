#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "../src/arrays.h"

static void test_found_middle(void) {
    double src[] = { 1.0, 5.0, 3.0, 5.0, 9.0 };
    int out_size = -1;
    double* res = copy_from_first_x(src, 5, 5.0, &out_size);
    assert(res != NULL);
    assert(out_size == 4);
    assert(fabs(res[0] - 5.0) < 1e-6);
    assert(fabs(res[1] - 3.0) < 1e-6);
    assert(fabs(res[2] - 5.0) < 1e-6);
    assert(fabs(res[3] - 9.0) < 1e-6);
    free(res);
}

static void test_found_last(void) {
    double src[] = { -5.0, 0.0, 12.0 };
    int out_size = -1;
    double* res = copy_from_first_x(src, 3, 12.0, &out_size);
    assert(res != NULL);
    assert(out_size == 1);
    assert(fabs(res[0] - 12.0) < 1e-6);
    free(res);
}

static void test_not_found(void) {
    double src[] = { 1.0, 2.0, 3.0 };
    int out_size = 99;
    double* res = copy_from_first_x(src, 3, 42.0, &out_size);
    assert(res == NULL);
    assert(out_size == 0);
}

static void test_empty_or_null(void) {
    int out_size = 5;
    assert(copy_from_first_x(NULL, 3, 1.0, &out_size) == NULL);
    assert(out_size == 0);
    double src[] = { 1.0 };
    out_size = 5;
    assert(copy_from_first_x(src, 0, 1.0, &out_size) == NULL);
    assert(out_size == 0);
}

int main(void) {
    test_found_middle();
    test_found_last();
    test_not_found();
    test_empty_or_null();
    printf("All tests passed successfully!\n");
    return 0;
}