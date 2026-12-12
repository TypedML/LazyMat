/*
 * Bounded index-contract model for Matrix::operator() and
 * MatMulExpr::operator(). CBMC 6.11 cannot parse the C++17 production headers,
 * so this harness proves the arithmetic invariant the templates rely on:
 * every in-range (i, j) and contraction (i, k, j) produces an in-bound
 * row-major offset. Production conformance is asserted by test_matrix and the
 * MatMul cases in test/unittest.cpp.
 */

#include <assert.h>
#include <stddef.h>

#define LHS_ROWS 4
#define LHS_COLS 3
#define RHS_COLS 5

int main(void) {
  /* Matrix<T, ROWS, COLS>::operator()(i, j) -> data[i * COLS + j] */
  for (size_t i = 0; i < LHS_ROWS; ++i) {
    for (size_t j = 0; j < LHS_COLS; ++j) {
      assert(i * LHS_COLS + j < (size_t)LHS_ROWS * LHS_COLS);
    }
  }

  /* MatMulExpr(lhs 4x3, rhs 3x5): lhs(i, k) and rhs(k, j) for k < 3 */
  for (size_t i = 0; i < LHS_ROWS; ++i) {
    for (size_t j = 0; j < RHS_COLS; ++j) {
      for (size_t k = 0; k < LHS_COLS; ++k) {
        assert(i * LHS_COLS + k < (size_t)LHS_ROWS * LHS_COLS);
        assert(k * RHS_COLS + j < (size_t)LHS_COLS * RHS_COLS);
      }
    }
  }

  /* 1x1 edge shape */
  assert(0 * 1 + 0 < (size_t)1 * 1);
  return 0;
}
