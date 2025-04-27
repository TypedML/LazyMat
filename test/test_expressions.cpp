#include "../include/LazyExpr.hpp"
#include "../include/LazyMatrix.hpp"
#include "../include/LazyOps.hpp"
#include <cmath>
#include <gtest/gtest.h>

using namespace lm;

class ExpressionTest : public ::testing::Test {
protected:
  static constexpr size_t test_size = 2;
  Matrix<double, test_size, test_size> m1;
  Matrix<double, test_size, test_size> m2;

  void SetUp() override {
    // Initialize matrices with known values
    m1 = Matrix<double, test_size, test_size>{{1.0, 2.0}, {3.0, 4.0}};
    m2 = Matrix<double, test_size, test_size>{{5.0, 6.0}, {7.0, 8.0}};
  }

  // void
  // verify_matrix_equality(const Matrix<double, test_size, test_size> &actual,
  //                        const Matrix<double, test_size, test_size>
  //                        &expected, double tolerance = 1e-10) {
  //   for (size_t i = 0; i < test_size; ++i) {
  //     for (size_t j = 0; j < test_size; ++j) {
  //       EXPECT_NEAR(actual(i, j), expected(i, j), tolerance)
  //           << "Mismatch at (" << i << "," << j << ")";
  //     }
  //   }
  // }

  // Matrix<double, test_size, test_size>
  // compute_expected(const std::function<double(double)> &op) {
  //   Matrix<double, test_size, test_size> expected;
  //   for (size_t i = 0; i < test_size; ++i) {
  //     for (size_t j = 0; j < test_size; ++j) {
  //       expected(i, j) = op(m1(i, j));
  //     }
  //   }
  //   return expected;
  // }

  // Matrix<double, test_size, test_size>
  // compute_expected(const std::function<double(double, double)> &op,
  //                  const Matrix<double, test_size, test_size> &rhs) {
  //   Matrix<double, test_size, test_size> expected;
  //   for (size_t i = 0; i < test_size; ++i) {
  //     for (size_t j = 0; j < test_size; ++j) {
  //       expected(i, j) = op(m1(i, j), rhs(i, j));
  //     }
  //   }
  //   return expected;
  // }
};

// Binary Expression Tests
TEST_F(ExpressionTest, BinaryExpr_Addition) {
  auto m = m1 + m2;
  for (std::size_t i = 0; i < test_size; i++) {
    for (std::size_t j = 0; j < test_size; j++) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) + m2(i, j));
    }
  }
}

TEST_F(ExpressionTest, BinaryExprSubtraction) {
  auto m = m1 - m2;
  for (std::size_t i = 0; i < test_size; i++) {
    for (std::size_t j = 0; j < test_size; j++) {
      EXPECT_DOUBLE_EQ(m(i, j), m1(i, j) - m2(i, j));
    }
  }
}
// TEST_F(ExpressionTest, BinaryExpr_ElementWiseMultiplication) {
//   Matrix<double, test_size, test_size> result = m1 * m2;
//   auto expected = compute_expected(std::multiplies<double>{}, m2);
//   verify_matrix_equality(result, expected);
// }

// TEST_F(ExpressionTest, BinaryExpr_ScalarMultiplication) {
//   Matrix<double, test_size, test_size> result;
//   result = m1 * 2.0;
//   EXPECT_DOUBLE_EQ(result(0, 0), 2.0);
//   EXPECT_DOUBLE_EQ(result(0, 1), 4.0);
//   EXPECT_DOUBLE_EQ(result(1, 0), 6.0);
//   EXPECT_DOUBLE_EQ(result(1, 1), 8.0);

//   // Test commutative property
//   Matrix<double, test_size, test_size> result2;
//   result2 = 2.0 * m1;
//   EXPECT_EQ(result, result2);
// }

// TEST_F(ExpressionTest, BinaryExpr_MatrixMultiplication) {
//   Matrix<double, test_size, test_size> result = matmul(m1, m2);
//   Matrix<double, test_size, test_size> expected;

//   for (size_t i = 0; i < test_size; ++i) {
//     for (size_t j = 0; j < test_size; ++j) {
//       expected(i, j) = 0.0;
//       for (size_t k = 0; k < test_size; ++k) {
//         expected(i, j) += m1(i, k) * m2(k, j);
//       }
//     }
//   }

//   verify_matrix_equality(result, expected);
// }

// Unary Expression Tests
// TEST_F(ExpressionTest, UnaryExpr_Negation) {
//   Matrix<double, test_size, test_size> result;
//   result = -m1;
//   EXPECT_DOUBLE_EQ(result(0, 0), -1.0);
//   EXPECT_DOUBLE_EQ(result(0, 1), -2.0);
//   EXPECT_DOUBLE_EQ(result(1, 0), -3.0);
//   EXPECT_DOUBLE_EQ(result(1, 1), -4.0);
// }

// TEST_F(ExpressionTest, UnaryExpr_Trigonometric) {
//   Matrix<double, test_size, test_size> result;

//   result = sin(m1);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::sin(1.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::sin(2.0));

//   result = cos(m1);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::cos(1.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::cos(2.0));

//   result = tan(m1);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::tan(1.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::tan(2.0));
// }

// TEST_F(ExpressionTest, UnaryExpr_Exponential) {
//   Matrix<double, test_size, test_size> result;

//   result = exp(m1);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::exp(1.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::exp(2.0));

//   result = log(m1);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::log(1.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::log(2.0));
// }

// TEST_F(ExpressionTest, UnaryExpr_Power) {
//   Matrix<double, test_size, test_size> result;
//   result = pow(m1, 2.0);
//   EXPECT_DOUBLE_EQ(result(0, 0), std::pow(1.0, 2.0));
//   EXPECT_DOUBLE_EQ(result(0, 1), std::pow(2.0, 2.0));
//   EXPECT_DOUBLE_EQ(result(1, 0), std::pow(3.0, 2.0));
//   EXPECT_DOUBLE_EQ(result(1, 1), std::pow(4.0, 2.0));
// }

// // Complex Expression Tests
// TEST_F(ExpressionTest, ComplexExpr_ChainedOperations) {
//   Matrix<double, test_size, test_size> result;
//   result = 2.0 * (m1 + m2) - sin(m1);

//   Matrix<double, test_size, test_size> expected;
//   for (size_t i = 0; i < test_size; ++i) {
//     for (size_t j = 0; j < test_size; ++j) {
//       expected(i, j) = 2.0 * (m1(i, j) + m2(i, j)) - std::sin(m1(i, j));
//     }
//   }

//   for (size_t i = 0; i < test_size; ++i) {
//     for (size_t j = 0; j < test_size; ++j) {
//       EXPECT_NEAR(result(i, j), expected(i, j), 1e-10);
//     }
//   }
// }

// // Error Cases
// TEST_F(ExpressionTest, MatrixMultiplication_ThrowsOnInvalidDimensions) {
//   Matrix<double, 2, 3> m3{{1, 2, 3}, {4, 5, 6}};
//   Matrix<double, 2, 2> m4{{1, 2}, {3, 4}};

// #ifdef DEBUG
//   EXPECT_DEATH(matmul(m3, m4), "Dimensions mismatch");
// #else
// // Should fail at compile time with static_assert
// // No runtime test needed
// #endif
// }

// TEST_F(ExpressionTest, ElementWiseOperation_ThrowsOnInvalidDimensions) {
//   Matrix<double, 2, 3> m3{{1, 2, 3}, {4, 5, 6}};

// #ifdef DEBUG
//   EXPECT_DEATH(m1 + m3, "Dimensions mismatch");
//   EXPECT_DEATH(m1 - m3, "Dimensions mismatch");
//   EXPECT_DEATH(m1 * m3, "Dimensions mismatch");
// #endif
// }
