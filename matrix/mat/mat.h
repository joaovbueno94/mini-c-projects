// Copyright 2026 João Vinícius Bueno

#ifndef MATRIX_MAT_MAT_H_
#define MATRIX_MAT_MAT_H_

#include <stdint.h>

typedef struct {
  uint32_t rows, cols;
  float *data;
} Mat;

void mat_exec(Mat m, float (*func)(void));
void mat_mult(Mat res, const Mat a, const Mat b);
void mat_print(Mat m);

#endif  // MATRIX_MAT_MAT_H_
