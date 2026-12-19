# CBMC baseline

`run.sh` is the CI gate. It proves the row-major index contract used by
`Matrix::operator()` and the contraction bounds used by `MatMulExpr`, then runs
a deliberate off-by-one harness and requires CBMC to report it. The negative
control catches a gate that has silently stopped checking anything.

## Scope and why the harness is a model

CBMC 6.11’s C++ frontend only accepts C++98/03/11 syntax and does not support
`constexpr` or trailing return types, so it cannot parse LazyMat’s C++17
headers. The baseline therefore proves the arithmetic invariant the templates
rely on:

- `i * COLS + j < ROWS * COLS` for every `i < ROWS`, `j < COLS`
- `i * LHS_COLS + k` and `k * RHS_COLS + j` stay in bounds for a rectangular
  `MatMulExpr`

Production conformance is asserted separately: `test/test_matrix.cpp` checks
row-major access and `test/unittest.cpp` checks the same rectangular matmul
shape. The CI `asan` job runs the real test binaries under AddressSanitizer.

Upgrade path: when CBMC can parse C++17, replace `matrix_index.c` with a
harness that includes `LazyMatrix.hpp`/`LazyExpr.hpp` directly; the gate command
stays the same.

## Run locally

```bash
brew install cbmc   # or install the pinned Linux .deb used by CI
bash verify/cbmc/run.sh
```
