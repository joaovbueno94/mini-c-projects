// Copyright 2026 João Vinícius Bueno

#ifndef MATRIX_TEST_HELPERS_H_
#define MATRIX_TEST_HELPERS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "../src/mat/mat.h"

static inline bool mat_eq(Mat a, Mat b) {
  if (a.rows != b.rows) {
    fprintf(stderr, "rows mismatch (a: %u != b: %u)\n", a.rows, b.rows);
    return false;
  }

  if (a.cols != b.cols) {
    fprintf(stderr, "cols mismatch (a: %u != b: %u)\n", a.cols, b.cols);
    return false;
  }

  for (size_t i = 0; i < b.rows * b.cols; ++i) {
    if (a.data[i] != b.data[i]) {
      fputs("a:\n", stderr);
      mat_print(a, stderr);
      fputs("b:\n", stderr);
      mat_print(b, stderr);
      fprintf(stderr, "data mismatch @%zu (a: %f != b: %f)\n", i, a.data[i],
              b.data[i]);
      return false;
    }
  }

  return true;
}

#endif  // MATRIX_TEST_HELPERS_H_
