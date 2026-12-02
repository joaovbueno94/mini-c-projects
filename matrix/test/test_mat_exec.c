// Copyright 2026 João Vinícius Bueno

#include <assert.h>
#include <stdlib.h>
#include "../src/mat/mat.h"
#include "helpers.h"  // NOLINT

float one(void) { return 1.0f; }

void test_mat_exec_ones(void) {
  Mat res = {2, 2, (float[4]){0}};
  Mat exp = {2, 2, (float[]){1, 1, 1, 1}};

  mat_exec(res, one);

  assert(mat_eq(res, exp));
}

int main(void) {
  test_mat_exec_ones();

  return EXIT_SUCCESS;
}
