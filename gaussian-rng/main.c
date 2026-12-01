// Copyright 2026 João Vinícius Bueno

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "plt.h"  // NOLINT
#include "rng.h"  // NOLINT

#define SAMPLE_COUNT 2000000
#define ROWS 24
#define BEST_OF_N 4

int main(void) {
  float data[SAMPLE_COUNT];
  double mean = 0.0f;
  double var = 0.0f;
  double kur = 0.0f;
  struct timespec start_tp, end_tp;
  uint64_t best_time_ns = UINT64_MAX;

  rng_seed(time(NULL));

  // Sample random numbers
  for (size_t i = 0; i < BEST_OF_N; ++i) {
    clock_gettime(CLOCK_MONOTONIC, &start_tp);
    for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
      data[i] = rng_norm_new();
    }
    clock_gettime(CLOCK_MONOTONIC, &end_tp);
    uint64_t sample_time_ns = end_tp.tv_nsec - start_tp.tv_nsec;
    if (sample_time_ns < best_time_ns) {
      best_time_ns = sample_time_ns;
    }
  }
  double ns_per_sample = (double)best_time_ns / SAMPLE_COUNT;

  for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
    mean += data[i];
  }
  mean /= SAMPLE_COUNT;

  for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
    double dev = data[i] - mean;
    double dev_sq = dev * dev;
    var += dev_sq;
    kur += dev_sq * dev_sq;
  }
  var /= SAMPLE_COUNT;
  kur /= SAMPLE_COUNT;
  double std = sqrt(var);

  plt_hist(data, SAMPLE_COUNT, ROWS);
  printf("mean = %.3f | var = %.3f | std = %.3f | kur = %.3f\n", mean, var, std,
         kur - 3.0f);
  printf("sample time = %.2f ns\n", ns_per_sample);

  return EXIT_SUCCESS;
}
