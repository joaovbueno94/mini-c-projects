// Copyright 2026 João Vinícius Bueno

#ifndef GAUSSIAN_RNG_RNG_H_
#define GAUSSIAN_RNG_RNG_H_

#include <math.h>
#include <stddef.h>
#include <stdint.h>

// *Really* minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apache License 2.0 (NO WARRANTY, etc. see website)

#define PCG32_INITIALIZER {0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL}

typedef struct {
  uint64_t state;
  uint64_t inc;
} pcg32_random_t;

uint32_t pcg32_random_r(pcg32_random_t *rng);
void pcg32_srandom_r(pcg32_random_t *rng, uint64_t initstate, uint64_t initseq);
void pcg32_srandom(uint64_t seed, uint64_t seq);

// rng functions

#define RNG_ZIG_LAY_BITS 8
#define RNG_ZIG_LAY_MASK ((1u << RNG_ZIG_LAY_BITS) - 1)
#define PROB_DENS(x) (expf((-0.5f * (x * x))))
#define PROB_DENS_INV(y) (sqrtf((-2.0f * (logf(y)))))

typedef union {
  float f;
  uint32_t u;
} Bits;

void rng_seed(uint64_t seed);
uint32_t rng_u(void);
float rng_f(void);
float rng_f_new(void);
float rng_norm(void);
float rng_norm_n(size_t rounds);
float rng_norm_new(void);
float u_to_f(uint32_t u);
float u_to_f_new(uint32_t u);

#endif  // GAUSSIAN_RNG_RNG_H_ NOLINT
