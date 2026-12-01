// Copyright 2026 João Vinícius Bueno

#include "rng.h"    // NOLINT
#include <math.h>   // NOLINT
#include <stdint.h> // NOLINT

// *Really* minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apache License 2.0 (NO WARRANTY, etc. see website)

static pcg32_random_t pcg32_global = PCG32_INITIALIZER;

uint32_t pcg32_random_r(pcg32_random_t *rng) {
  uint64_t oldstate = rng->state;
  // Advance internal state
  rng->state = oldstate * 6364136223846793005ULL + (rng->inc | 1);
  // Calculate output function (XSH RR), uses old state for max ILP
  uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
  uint32_t rot = oldstate >> 59u;
  return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

void pcg32_srandom_r(pcg32_random_t *rng, uint64_t initstate,
                     uint64_t initseq) {
  rng->state = 0U;
  rng->inc = (initseq << 1u) | 1u;
  pcg32_random_r(rng);
  rng->state += initstate;
  pcg32_random_r(rng);
}

void pcg32_srandom(uint64_t seed, uint64_t seq) {
  pcg32_srandom_r(&pcg32_global, seed, seq);
}

// rng functions

void rng_seed(uint64_t seed) { pcg32_srandom(seed, 1); }

uint32_t rng_u(void) { return pcg32_random_r(&pcg32_global); }

float rng_f(void) {
  return pcg32_random_r(&pcg32_global) / (UINT32_MAX + 1.0f);
}

float rng_f_new(void) {
  return (pcg32_random_r(&pcg32_global) >> 8) * 0x1.0p-24f;
}

float rng_norm(void) {
  float result = -6.0f;

  for (size_t i = 0; i < 12; ++i) {
    result += rng_f_new();
  }

  return result;
}

float rng_norm_n(size_t rounds) {
  float result = -0.5f * rounds;

  for (size_t i = 0; i < rounds; ++i) {
    result += rng_f_new();
  }

  return result * sqrtf(12.0f / rounds);
}

float u_to_f(uint32_t u) {
  Bits bits = {1.0f};

  bits.u |= u >> 9;

  return bits.f - 1.0f;
}

float u_to_f_new(uint32_t u) { return (u >> 8) * 0x1.0p-24f; }
