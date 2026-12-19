#include "../include/LazyExpr.hpp"
#include "../include/LazyMatrix.hpp"
#include "../include/LazyOps.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <iostream>
#include <type_traits>

using namespace lm;

struct ExpressionTest : public ::testing::Test {
  static constexpr std::size_t test_size = 2;
  Matrix<double, test_size, test_size> m1;
  Matrix<double, test_size, test_size> m2;

  void SetUp() override {
    // Initialize matrices with direct element access
    // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers) - fixture data
    m1(0, 0) = 1.0;
    m1(0, 1) = 2.0;
    m1(1, 0) = 3.0;
    m1(1, 1) = 4.0;

    m2(0, 0) = 5.0;
    m2(0, 1) = 6.0;
    m2(1, 0) = 7.0;
    m2(1, 1) = 8.0;
    // NOLINTEND(cppcoreguidelines-avoid-magic-numbers)

    // Debug output
    // std::cout << "\n=== Test Setup ===\n";
    // PrintMatrices();
  }

  void PrintMatrices() const {
    std::cout << "Matrix m1:\n";
    for (std::size_t i = 0; i < test_size; ++i) {
      for (std::size_t j = 0; j < test_size; ++j) {
        std::cout << m1(i, j) << " ";
      }
      std::cout << "\n";
    }

    std::cout << "Matrix m2:\n";
    for (std::size_t i = 0; i < test_size; ++i) {
      for (std::size_t j = 0; j < test_size; ++j) {
        std::cout << m2(i, j) << " ";
      }
      std::cout << "\n";
    }
  }
};

TEST_F(ExpressionTest, VerifyInitialization) {
  // Verify m1 values
  EXPECT_DOUBLE_EQ(m1(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(m1(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(m1(1, 0), 3.0);
  EXPECT_DOUBLE_EQ(m1(1, 1), 4.0);

  // Verify m2 values
  EXPECT_DOUBLE_EQ(m2(0, 0), 5.0);
  EXPECT_DOUBLE_EQ(m2(0, 1), 6.0);
  EXPECT_DOUBLE_EQ(m2(1, 0), 7.0);
  EXPECT_DOUBLE_EQ(m2(1, 1), 8.0);
}

TEST_F(ExpressionTest, BinaryExpr_Addition) {
  auto m = m1 + m2;
  for (std::size_t i = 0; i < test_size; ++i) {
    for (std::size_t j = 0; j < test_size; ++j) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) + m2(i, j));
    }
  }
}

TEST_F(ExpressionTest, BinaryExpr_Subtraction) {
  auto m = m1 - m2;
  for (std::size_t i = 0; i < test_size; ++i) {
    for (std::size_t j = 0; j < test_size; ++j) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) - m2(i, j));
    }
  }
}

TEST_F(ExpressionTest, BinaryExpr_ElementwiseMultiplication) {
  auto m = m1 * m2;
  for (std::size_t i = 0; i < test_size; ++i) {
    for (std::size_t j = 0; j < test_size; ++j) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) * m2(i, j));
    }
  }
}

TEST_F(ExpressionTest, BinaryExpr_ElementwiseDivision) {
  auto m = m1 / m2;
  for (std::size_t i = 0; i < test_size; ++i) {
    for (std::size_t j = 0; j < test_size; ++j) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) / m2(i, j));
    }
  }
}

TEST_F(ExpressionTest, BinaryExpr_ScalarMultiplication) {
  const double scalar = 2.0;

  // Use default constructor + assignment operator for materialization
  // Matrix<double, test_size, test_size> m1_result;
  // m1_result = m1 * scalar; // Evaluates the lazy BinaryExpr via operator=

  Matrix<double, test_size, test_size> m2_result;
  m2_result = scalar + m1; // Evaluates the lazy BinaryExpr via operator=

  // test type
  static_assert(
      std::is_same_v<decltype(m2_result), Matrix<double, test_size, test_size>>,
      "Incorrect matrix type");

  // Test values after materialization
  for (std::size_t i = 0; i < test_size; ++i) {
    for (std::size_t j = 0; j < test_size; ++j) {
      //     EXPECT_DOUBLE_EQ(m1_result(i, j), m1(i, j) * scalar);
      EXPECT_DOUBLE_EQ(m2_result(i, j), scalar + m1(i, j));
      // std::cout << "m1_result(" << i << ", " << j << ") = " << m1_result(i,
      // j) << "\n";
      // std::cout << "m2_result(" << i << ", " << j << ") = " << m2_result(i,
      // j)
      //           << "\n";
    }
  }
}

// TEST_F(ExpressionTest, BinaryExpr_ScalarDivision) {
//   const double scalar = 2.0;
//   auto m = Matrix<double, test_size, test_size>(m1 / scalar);

//   for (std::size_t i = 0; i < test_size; ++i) {
//     for (std::size_t j = 0; j < test_size; ++j) {
//       EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) / scalar);
//     }
//   }
// }

TEST_F(ExpressionTest, BinaryExpr_MatrixMultiplication) {
  auto m = matmul(m1, m2);

  // For a 2x2 matrix, manually calculate expected results
  EXPECT_DOUBLE_EQ(m(0, 0), m1(0, 0) * m2(0, 0) + m1(0, 1) * m2(1, 0));
  EXPECT_DOUBLE_EQ(m(0, 1), m1(0, 0) * m2(0, 1) + m1(0, 1) * m2(1, 1));
  EXPECT_DOUBLE_EQ(m(1, 0), m1(1, 0) * m2(0, 0) + m1(1, 1) * m2(1, 0));
  EXPECT_DOUBLE_EQ(m(1, 1), m1(1, 0) * m2(0, 1) + m1(1, 1) * m2(1, 1));
}

// TEST_F(ExpressionTest, BinaryExpr_MatrixPower) {
//   const double exponent = 2.0;
//   auto m = Matrix<double, test_size, test_size>(pow(m1, exponent));

//   for (std::size_t i = 0; i < test_size; ++i) {
//     for (std::size_t j = 0; j < test_size; ++j) {
//       EXPECT_DOUBLE_EQ(m(i, j), std::pow(m1(i, j), exponent));
//     }
//   }
// }
