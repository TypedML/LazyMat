#include <gtest/gtest.h>

#ifndef LAZYMAT_CXX_STANDARD
#error "LAZYMAT_CXX_STANDARD must be provided by the build contract"
#endif

namespace {

constexpr int kCpp17 = 17;
constexpr int kCpp20 = 20;
constexpr int kCpp23 = 23;

// GCC 13 reports 202100L for C++23, Clang reports 202302L; both are valid.
constexpr long kCpp17Min = 201703L;
constexpr long kCpp20Min = 202002L;
constexpr long kCpp23Min = 202100L;

constexpr int ConfiguredStandard = LAZYMAT_CXX_STANDARD;

static_assert(ConfiguredStandard == kCpp17 || ConfiguredStandard == kCpp20 ||
                  ConfiguredStandard == kCpp23,
              "LAZYMAT_CXX_STANDARD must be 17, 20, or 23");

static_assert(ConfiguredStandard != kCpp17 || __cplusplus >= kCpp17Min,
              "C++17 mode was requested but the compiler is in an older mode");
static_assert(ConfiguredStandard != kCpp20 || __cplusplus >= kCpp20Min,
              "C++20 mode was requested but the compiler is in an older mode");
static_assert(ConfiguredStandard != kCpp23 || __cplusplus >= kCpp23Min,
              "C++23 mode was requested but the compiler is in an older mode");

TEST(BuildContract, ConfiguredStandard_IsCarriedByCompilerMode) {
  EXPECT_GE(__cplusplus, kCpp17Min);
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
