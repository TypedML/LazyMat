#include "../include/LazyMatrix.hpp"
#include <gtest/gtest.h>

using namespace lm;

class MatrixTest : public ::testing::Test {
protected:
  static constexpr size_t test_rows = 3;
  static constexpr size_t test_cols = 3;
  Matrix<int, test_rows, test_cols> matrix;

  void SetUp() override {
    // Common initialization if needed
  }

  void TearDown() override {
    // Common cleanup if needed
  }

  // Helper to fill matrix with sequential values
  void fill_matrix_sequential() {
    for (size_t i = 0; i < test_rows; ++i) {
      for (size_t j = 0; j < test_cols; ++j) {
        matrix(i, j) = i * test_cols + j + 1;
      }
    }
  }
};

// Construction Tests
TEST_F(MatrixTest, DefaultConstructor_CreatesEmptyMatrix) {
  Matrix<int, 2, 2> m;
  EXPECT_EQ(m(0, 0), 0);
  EXPECT_EQ(m(0, 1), 0);
  EXPECT_EQ(m(1, 0), 0);
  EXPECT_EQ(m(1, 1), 0);
}

TEST_F(MatrixTest, InitializerListConstructor_CreatesFilledMatrix) {
  Matrix<int, 2, 2> m{{1, 2}, {3, 4}};
  EXPECT_EQ(m(0, 0), 1);
  EXPECT_EQ(m(0, 1), 2);
  EXPECT_EQ(m(1, 0), 3);
  EXPECT_EQ(m(1, 1), 4);
}

TEST_F(MatrixTest, VectorConstructor_CreatesFilledMatrix) {
  std::vector<int> data = {1, 2, 3, 4};
  Matrix<int, 2, 2> m(data);
  EXPECT_EQ(m(0, 0), 1);
  EXPECT_EQ(m(0, 1), 2);
  EXPECT_EQ(m(1, 0), 3);
  EXPECT_EQ(m(1, 1), 4);
}

TEST_F(MatrixTest, InitializerListConstructor_ThrowsOnInvalidDimensions) {
  EXPECT_THROW((Matrix<int, 2, 2>{{1, 2, 3}, {4, 5, 6}}),
               std::invalid_argument);
}

// Access Tests
TEST_F(MatrixTest, ElementAccess_AllowsReadWrite) {
  matrix(0, 0) = 42;
  EXPECT_EQ(matrix(0, 0), 42);
}

TEST_F(MatrixTest, ConstElementAccess_AllowsRead) {
  fill_matrix_sequential();
  const auto &const_matrix = matrix;
  EXPECT_EQ(const_matrix(0, 0), 1);
}

// Iterator Tests
TEST_F(MatrixTest, Iterator_AllowsTraversal) {
  fill_matrix_sequential();
  int expected = 1;
  for (const auto &value : matrix) {
    EXPECT_EQ(value, expected++);
  }
}

TEST_F(MatrixTest, ConstIterator_AllowsTraversal) {
  fill_matrix_sequential();
  const auto &const_matrix = matrix;
  int expected = 1;
  for (const auto &value : const_matrix) {
    EXPECT_EQ(value, expected++);
  }
}

// Dimension Tests
TEST_F(MatrixTest, Dimensions_ReturnCorrectValues) {
  EXPECT_EQ(matrix.rows(), test_rows);
  EXPECT_EQ(matrix.cols(), test_cols);
}

// Type Tests
TEST_F(MatrixTest, Matrix_SupportsCustomTypes) {
  struct TestType {
    int value;
    TestType() : value(0) {}
    TestType(int v) : value(v) {}
    bool operator==(const TestType &other) const {
      return value == other.value;
    }
  };

  Matrix<TestType, 2, 2> custom_matrix;
  custom_matrix(0, 0) = TestType(42);
  EXPECT_EQ(custom_matrix(0, 0).value, 42);
}

// Expression Assignment Tests
TEST_F(MatrixTest, ExpressionAssignment_AssignsCorrectValues) {
  Matrix<int, 2, 2> m{{1, 2}, {3, 4}};
  Matrix<int, 2, 2> result;
  result = m; // Tests the expression template assignment
  EXPECT_EQ(result(0, 0), 1);
  EXPECT_EQ(result(0, 1), 2);
  EXPECT_EQ(result(1, 0), 3);
  EXPECT_EQ(result(1, 1), 4);
}
