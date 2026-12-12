/*
 * Negative control: the off-by-one must be reported by CBMC. run.sh treats a
 * successful verification here as a broken harness, not as a broken product.
 */

#include <assert.h>
#include <stddef.h>

#define ROWS 4
#define COLS 3

int main(void) {
  for (size_t i = 0; i < ROWS; ++i) {
    for (size_t j = 0; j < COLS; ++j) {
      const size_t offset = i * COLS + j;
      assert(offset + 1 < (size_t)ROWS * COLS);
    }
  }
  return 0;
}
