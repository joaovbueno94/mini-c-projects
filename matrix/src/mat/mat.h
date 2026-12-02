// Copyright 2026 João Vinícius Bueno

#ifndef MATRIX_MAT_MAT_H_
#define MATRIX_MAT_MAT_H_

#ifdef __cplusplus
#if defined(__GNUC__) || defined(__clang__)
#define restrict __restrict__
#elif defined(_MSC_VER)
#define restrict __restrict
#else
#define restrict
#endif
#endif

#include <stdint.h>
#include <stdio.h>

typedef struct {
  uint32_t rows, cols;
  float *data;
} Mat;

void mat_exec(Mat m, float (*func)(void));
void mat_mult(Mat res, const Mat a, const Mat b);
void mat_print(Mat m, FILE *restrict stream);

#endif  // MATRIX_MAT_MAT_H_
