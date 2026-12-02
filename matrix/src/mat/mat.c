// Copyright 2026 João Vinícius Bueno

#include "mat.h"  // NOLINT

void mat_exec(Mat m, float (*func)(void)) {
  for (size_t i = 0; i < m.rows * m.cols; ++i) {
    m.data[i] = func();
  }
}

void mat_mult(Mat res, const Mat a, const Mat b) {
  for (size_t i = 0; i < res.rows; ++i) {
    for (size_t k = 0; k < a.cols; ++k) {
      for (size_t j = 0; j < res.cols; ++j) {
        res.data[i * res.cols + j] +=
            a.data[i * a.cols + k] * b.data[k * b.cols + j];
      }
    }
  }
}

void mat_print(Mat m, FILE *restrict stream) {
  for (size_t i = 0; i < m.rows; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      fprintf(stream, " %6.2f", m.data[i * m.cols + j]);
    }
    fputs("\n", stream);
  }
}
