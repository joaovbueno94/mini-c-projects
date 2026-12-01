// Copyright 2026 João Vinícius Bueno

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mat/mat.h"
#include "rng/rng.h"

#define MAT_SIZE 512
#define BEST_OF_N 8

int main(void) {
  struct timespec ts_start;
  struct timespec ts_end;
  float *mat_data = malloc(MAT_SIZE * MAT_SIZE * 3 * sizeof(*mat_data));

  Mat a = {.rows = MAT_SIZE,
           .cols = MAT_SIZE,
           .data = mat_data + 0 * MAT_SIZE * MAT_SIZE};
  Mat b = {.rows = MAT_SIZE,
           .cols = MAT_SIZE,
           .data = mat_data + 1 * MAT_SIZE * MAT_SIZE};
  Mat c = {.rows = MAT_SIZE,
           .cols = MAT_SIZE,
           .data = mat_data + 2 * MAT_SIZE * MAT_SIZE};

  mat_exec(a, rng_norm);
  mat_exec(b, rng_norm);

  uint64_t fastest_ns = UINT64_MAX;
  for (size_t i = 0; i < BEST_OF_N; ++i) {
    clock_gettime(CLOCK_MONOTONIC, &ts_start);
    mat_mult(c, a, b);
    clock_gettime(CLOCK_MONOTONIC, &ts_end);
    uint64_t dur_ns = ts_end.tv_nsec - ts_start.tv_nsec;
    if (dur_ns < fastest_ns) {
      fastest_ns = dur_ns;
    }
  }

  double dur_s = (double)fastest_ns / 1e9;
  printf("mat_mult time: %f s\n", dur_s);

  return EXIT_SUCCESS;
}
