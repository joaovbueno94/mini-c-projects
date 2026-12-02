// Copyright 2026 João Vinícius Bueno

#include <math.h>
#include "rng.h"  // NOLINT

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

extern const float lay_xs[];
extern const float lay_ys[];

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

float rng_norm_new(void) {
  Bits x;
  while (1) {
    uint32_t roll = pcg32_random_r(&pcg32_global);
    uint32_t lay_idx = (roll >> 1) & RNG_ZIG_LAY_MASK;
    x.f = (roll >> 9) * 0x1.0p-23f * lay_xs[lay_idx];

    if (x.f > lay_xs[lay_idx + 1]) {
      float lay_height = lay_ys[lay_idx + 1] - lay_ys[lay_idx];
      float y = lay_ys[lay_idx] + rng_f() * lay_height;

      if (y > PROB_DENS(x.f)) {
        continue;
      }
    }

    x.u |= roll << 31;
    return x.f;
  }
}

float u_to_f(uint32_t u) {
  Bits bits = {1.0f};

  bits.u |= u >> 9;

  return bits.f - 1.0f;
}

float u_to_f_new(uint32_t u) { return (u >> 8) * 0x1.0p-24f; }
