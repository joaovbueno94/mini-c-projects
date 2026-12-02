// Copyright 2026 João Vinícius Bueno

#include <assert.h>
#include <stdlib.h>
#include "../src/mat/mat.h"
#include "helpers.h"  // NOLINT

void test_mat_mult_square(void) {
  Mat a = {2, 2, (float[]){1, 2, 3, 4}};
  Mat b = {2, 2, (float[]){4, 3, 2, 1}};
  Mat res = {2, 2, (float[4]){0}};
  Mat exp = {2, 2, (float[]){8, 5, 20, 13}};

  mat_mult(res, a, b);

  assert(mat_eq(res, exp));
}

void test_mat_mult_vec(void) {
  Mat a = {3, 1, (float[]){3, 2, 1}};
  Mat b = {1, 4, (float[]){1, 2, 3, 4}};
  Mat res = {3, 4, (float[3 * 4]){0}};
  Mat exp = {3, 4, (float[]){3, 6, 9, 12, 2, 4, 6, 8, 1, 2, 3, 4}};

  mat_mult(res, a, b);

  assert(mat_eq(res, exp));
}

int main(void) {
  test_mat_mult_square();
  test_mat_mult_vec();

  return EXIT_SUCCESS;
}
