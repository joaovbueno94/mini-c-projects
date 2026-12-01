// Copyright 2026 João Vinícius Bueno

#include "rng/rng.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RNG_FUN rng_u()

#define SAMPLE_COUNT (1u << 20u)

#define WIDTH 960
#define HEIGHT 540
#define DEPTH 3

#define BUF_LEN (WIDTH * HEIGHT * DEPTH)

int main(void) {
  uint8_t pix_buffer[BUF_LEN] = {0};

  // Generate random pixels
  double rand_max_inv = 1.0f / (UINT32_MAX + 1.0f);
  rng_seed(time(NULL));
  for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
    uint32_t roll_a = RNG_FUN << 1u;
    uint32_t roll_b = RNG_FUN << 1u;

    size_t pixel_idx = roll_a * rand_max_inv * WIDTH * HEIGHT;
    uint8_t *pixel = &pix_buffer[pixel_idx * DEPTH];

    double pixel_val = roll_b * rand_max_inv * 1.2 - 0.1;
    uint32_t pixel_color = pixel_val * (1u << 24u);
    memcpy(pixel, &pixel_color, DEPTH);
  }

  // Write PPM image
  FILE *fp = fopen("image.ppm", "wb");
  if (fp == NULL) {
    fputs("[error] Cannot open file", stderr);
    return EXIT_FAILURE;
  }

  fputs("P6\n", fp);
  fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
  fputs("255\n", fp);

  size_t pixels_written = fwrite(pix_buffer, DEPTH, WIDTH * HEIGHT, fp);
  printf("Wrote %zu pixels\n", pixels_written);

  fclose(fp);

  return EXIT_SUCCESS;
}
