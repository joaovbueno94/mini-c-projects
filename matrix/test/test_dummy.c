// Copyright 2026 João Vinícius Bueno

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void test_fail(void) {
  puts("something failed");
  assert(1);
}

int main(void) {
  test_fail();

  return EXIT_SUCCESS;
}
