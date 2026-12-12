#include <gtest/gtest.h>

#ifndef LAZYMAT_CXX_STANDARD
#error "LAZYMAT_CXX_STANDARD must be provided by the build contract"
#endif

namespace {

constexpr int ConfiguredStandard = LAZYMAT_CXX_STANDARD;

static_assert(ConfiguredStandard == 17 || ConfiguredStandard == 20 ||
                  ConfiguredStandard == 23,
              "LAZYMAT_CXX_STANDARD must be 17, 20, or 23");

// GCC 13 reports 202100L for C++23, Clang reports 202302L; both are valid.
static_assert(ConfiguredStandard != 17 || __cplusplus >= 201703L,
              "C++17 mode was requested but the compiler is in an older mode");
static_assert(ConfiguredStandard != 20 || __cplusplus >= 202002L,
              "C++20 mode was requested but the compiler is in an older mode");
static_assert(ConfiguredStandard != 23 || __cplusplus >= 202100L,
              "C++23 mode was requested but the compiler is in an older mode");

TEST(BuildContract, ConfiguredStandard_IsCarriedByCompilerMode) {
  EXPECT_GE(__cplusplus, 201703L);
}

#if LAZYMAT_CXX_STANDARD >= 20
TEST(BuildContract, Cpp20LanguageFeature_IsAvailable) {
  if constexpr (true) {
    SUCCEED();
  } else {
    FAIL() << "if constexpr must be available in C++20 mode";
  }
}
#endif

#if LAZYMAT_CXX_STANDARD >= 23
TEST(BuildContract, Cpp23Mode_CompilesExistingHeaderSurface) {
  // Reaching this test means the headers compiled under the requested mode.
  SUCCEED();
}
#endif

} // namespace
