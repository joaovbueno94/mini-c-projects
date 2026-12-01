// Copyright 2026 João Vinícius Bueno

#include "plt.h" // NOLINT
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

static const char *const blocks[] = {" ",      "\u2581", "\u2582",
                                     "\u2583", "\u2584", "\u2585",
                                     "\u2586", "\u2587", "\u2588"};

void plt_hist(const float *data, const size_t len, const size_t rows) {
  // Get window size
  struct winsize w;
  int code = ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  if (code == -1) {
    fprintf(stderr, "[error] Failed to get the window size. Error no. %d\n",
            errno);
    exit(EXIT_FAILURE);
  }
  const size_t cols = w.ws_col;

  // Get the x range
  float x_min = data[0], x_max = data[0];
  for (size_t i = 1; i < len; ++i) {
    float val = data[i];

    if (val < x_min) {
      x_min = val;
    }
    if (val > x_max) {
      x_max = val;
    }
  }

  // Keep track of bucket counts
  size_t buckets[cols] = {};
  size_t bucket_max = 0;
  const float x_range_inv = 1.0f / (x_max - x_min);
  for (size_t i = 0; i < len; ++i) {
    size_t bucket_idx = (data[i] - x_min) * x_range_inv * cols;
    bucket_idx = bucket_idx > cols - 1 ? cols - 1 : bucket_idx;

    buckets[bucket_idx]++;

    if (buckets[bucket_idx] > bucket_max) {
      bucket_max = buckets[bucket_idx];
    }
  }

  const size_t block_counts = sizeof(blocks) / sizeof(*blocks) - 1;

  // Scale height
  for (size_t i = 0; i < cols; ++i) {
    buckets[i] = buckets[i] * rows * block_counts / bucket_max;
  }

  // Plotting
  for (size_t i = 0; i < rows; ++i) {
    size_t height = (rows - 1 - i) * block_counts;
    for (size_t j = 0; j < cols; ++j) {
      int block_idx = buckets[j] - height;
      block_idx = block_idx < 0 ? 0 : block_idx;
      block_idx = block_idx > (int)block_counts ? (int)block_counts : block_idx;

      printf("%s", blocks[block_idx]);
    }
    puts("");
  }
  printf("x range = [%.4f, %.4f]\n", x_min, x_max);
}
