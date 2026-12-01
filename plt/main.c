// Copyright 2026 João Vinícius Bueno

#include "plt.h"    // NOLINT
#include <stddef.h> // NOLINT
#include <stdio.h>  // NOLINT
#include <stdlib.h> // NOLINT

#define SAMPLE_COUNT 1000000
#define ROWS 24

int main(void) {
  // Generate data
  float data[SAMPLE_COUNT];
  for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
    float roll_a = (float)random() / RAND_MAX - 0.5f;
    float roll_b = (float)random() / RAND_MAX - 0.5f;
    data[i] = roll_a + roll_b;
  }

  plt_hist(data, SAMPLE_COUNT, ROWS);

  return EXIT_SUCCESS;
}
