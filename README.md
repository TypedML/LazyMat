<!-- ![Logo](img/LazyMatLogo.png -->

# LazyMat

[![Build and Test](https://github.com/TypedML/LazyMat/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/TypedML/LazyMat/actions/workflows/ci.yml)
[![Quality](https://github.com/TypedML/LazyMat/actions/workflows/quality.yml/badge.svg?branch=main)](https://github.com/TypedML/LazyMat/actions/workflows/quality.yml)
[![Coverage](https://github.com/TypedML/LazyMat/actions/workflows/coverage.yml/badge.svg?branch=main)](https://github.com/TypedML/LazyMat/actions/workflows/coverage.yml)

Experimenting with Generic Lazy Matrix implementation in Cpp

<p align="center">
  <img src="img/LazyMatLogo.png" alt="Image">
</p>

## Motivation, Goals, and Disclaimers

This is a personal project that aims to explore ideas of deferred execution and ought to
investigate how it can improve performance for vectorized expressions. I wrote this
project to educate myself on the subtle techniques of expression templates, and locality of reference.

The project aims to support vector and matrix operations. There is no long-term initiative
to maintain and continuously develop this code. You are welcome to submit an issue or suggest improvements.
The robustness of this codebase is only limited to its test coverage.
This is not recommended to be used in a production environment.

### Compiler and language support

| Standard | Status | Verified by |
|---|---|---|
| C++17 | Supported (baseline) | Linux GCC and Clang matrix |
| C++20 | Supported | Linux GCC and Clang matrix |
| C++23 | Provisional until both matrix legs are green | Linux GCC and Clang matrix |

The exact matrix is `{gcc, clang} × {17, 20, 23}` on `ubuntu-latest`, with warnings
treated as errors. Local macOS builds use the same CMake contract. Select a
standard explicitly:

```bash
cmake -S . -B build -DLAZYMAT_CXX_STANDARD=20 -DLAZYMAT_WERROR=ON
```

### CI gates

| Gate | What must pass |
|---|---|
| Build and Test | Six `compiler × standard` legs, a Debug leg, and an AddressSanitizer leg |
| Quality | `clang-format` on changed lines and zero `clang-tidy` findings |
| Coverage | `include/` line coverage at or above 70% (report uploaded) |
| Formal Verification | CBMC index-contract baseline plus a negative control; see `verify/cbmc/README.md` |
| Security | CodeQL SAST; error-severity findings block the run |
| Release | `v*` tags build TGZ/DEB packages, checksums, and uploads them to the release |

---

### Performance

Benchmark on Apple M2 8C MacOS 14.5 Release mode -- compiled on `arm64` build for Matmul.

```console
(venv) ➜  benchmark git:(dev-etparser) ✗ python linalg_libs/gflops.py
lib           gflop/s         secs  relative throughput    Size
----------  ---------  -----------  ---------------------  --------------
lazy_mat    2356.53    0.000911291  ---                    1024x1024x1024
numpy         67.4947  0.0318171    34.9143x               1024x1024x1024
pytorch       86.5684  0.0248068    27.2216x               1024x1024x1024
tensorflow    94.7282  0.02267      24.8767x               1024x1024x1024
(venv) ➜  benchmark git:(dev-etparser) ✗ python linalg_libs/gflops.py
lib           gflop/s       secs  relative throughput    Size
----------  ---------  ---------  ---------------------  --------------
lazy_mat    7470.82    0.0022996  ---                    2048x2048x2048
numpy         96.7968  0.177484   77.1804x               2048x2048x2048
pytorch      172.91    0.0993571  43.2063x               2048x2048x2048
tensorflow   156.748   0.109602   47.6613x               2048x2048x2048
(venv) ➜  benchmark git:(dev-etparser) ✗ python linalg_libs/gflops.py
lib           gflop/s      secs  relative throughput    Size
----------  ---------  --------  ---------------------  --------------
lazy_mat     6614.64   0.020778  ---                    4096x4096x4096
numpy         146.621  0.937376  45.1139x               4096x4096x4096
pytorch       277.298  0.495636  23.8539x               4096x4096x4096
tensorflow    158.817  0.865391  41.6494x               4096x4096x4096
```

---

Build for Debug:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DLAZYMAT_CXX_STANDARD=17
cmake --build build --parallel
```

Build for Release:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DLAZYMAT_CXX_STANDARD=17
cmake --build build --parallel
```

Running tests (unit, build contract, and package contract):

```bash
ctest --test-dir build --output-on-failure
```

Running executable:

```bash
./build/bin/LazyMat
```

Optional CMake inputs: `LAZYMAT_BUILD_APP`, `LAZYMAT_BUILD_TESTS`,
`LAZYMAT_WERROR`, `LAZYMAT_ENABLE_COVERAGE`, and `LAZYMAT_ENABLE_ASAN`.
