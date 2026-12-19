#include "../include/LazyMatrix.hpp"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

namespace {

using lm::Matrix;

/**
 * @brief Shared fixture for the Matrix container contract.
 *
 * Positive and edge scenarios use the same construction helpers so a failure
 * points at one invariant instead of at duplicated test setup.
 */
template <typename T> class MatrixTest : public ::testing::Test {
protected:
  using TestMatrix = Matrix<T, 2, 3>;

  static constexpr int kSingleValue = 42;

  static auto MakeSequential() -> TestMatrix {
    TestMatrix matrix;
    std::size_t value = 1;
    for (std::size_t i = 0; i < matrix.rows(); ++i) {
      for (std::size_t j = 0; j < matrix.cols(); ++j) {
        matrix(i, j) = static_cast<T>(value++);
      }
    }
    return matrix;
  }

  static auto SequentialValues() -> std::vector<T> {
    const TestMatrix matrix = MakeSequential();
    return std::vector<T>{matrix.cbegin(), matrix.cend()};
  }

  static void ExpectRowMajor(const TestMatrix &matrix,
                             const std::vector<T> &expected) {
    ASSERT_EQ(expected.size(), matrix.rows() * matrix.cols());
    for (std::size_t i = 0; i < matrix.rows(); ++i) {
      for (std::size_t j = 0; j < matrix.cols(); ++j) {
        EXPECT_EQ(matrix(i, j), expected[i * matrix.cols() + j]);
      }
    }
  }
};

using MatrixValueTypes = ::testing::Types<int, float, double>;
TYPED_TEST_SUITE(MatrixTest, MatrixValueTypes, );

TYPED_TEST(MatrixTest, DefaultConstructor_WriteThenRead_RoundTrips) {
  using MatrixType = typename TestFixture::TestMatrix;
  MatrixType matrix;

  for (std::size_t i = 0; i < matrix.rows(); ++i) {
    for (std::size_t j = 0; j < matrix.cols(); ++j) {
      EXPECT_EQ(matrix(i, j), TypeParam{});
      matrix(i, j) = static_cast<TypeParam>(i * matrix.cols() + j + 1);
    }
  }

  TestFixture::ExpectRowMajor(matrix, TestFixture::SequentialValues());
}

TYPED_TEST(MatrixTest, InitializerListConstructor_PreservesRowMajorValues) {
  using MatrixType = typename TestFixture::TestMatrix;
  // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers) - initializer-list data
  const MatrixType matrix{{TypeParam{1}, TypeParam{2}, TypeParam{3}},
                          {TypeParam{4}, TypeParam{5}, TypeParam{6}}};
  // NOLINTEND(cppcoreguidelines-avoid-magic-numbers)

  TestFixture::ExpectRowMajor(matrix, TestFixture::SequentialValues());
}

TYPED_TEST(MatrixTest, CopyAndAssignment_PreserveValues) {
  using MatrixType = typename TestFixture::TestMatrix;
  const MatrixType source = TestFixture::MakeSequential();
  // Copy-construction is the behaviour under test.
  // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
  const MatrixType copy{source};
  MatrixType assigned;
  assigned = source;

  for (std::size_t i = 0; i < source.rows(); ++i) {
    for (std::size_t j = 0; j < source.cols(); ++j) {
      EXPECT_EQ(copy(i, j), source(i, j));
      EXPECT_EQ(assigned(i, j), source(i, j));
    }
  }
}

TYPED_TEST(MatrixTest, Iterators_TraverseInRowMajorOrder) {
  using MatrixType = typename TestFixture::TestMatrix;
  const MatrixType matrix = TestFixture::MakeSequential();
  std::vector<TypeParam> visited{matrix.cbegin(), matrix.cend()};

  TestFixture::ExpectRowMajor(matrix, visited);
}

TYPED_TEST(MatrixTest, Dimensions_OneByOne_Works) {
  Matrix<TypeParam, 1, 1> matrix{{TypeParam{TestFixture::kSingleValue}}};

  EXPECT_EQ(matrix.rows(), 1);
  EXPECT_EQ(matrix.cols(), 1);
  EXPECT_EQ(matrix(0, 0), TypeParam{TestFixture::kSingleValue});
}

TYPED_TEST(MatrixTest, VectorConstructor_WrongSize_Throws) {
  using MatrixType = Matrix<TypeParam, 2, 3>;
  EXPECT_THROW(MatrixType{std::vector<TypeParam>(5, TypeParam{})},
               std::runtime_error);
}

TYPED_TEST(MatrixTest, InitializerListConstructor_WrongRowCount_Throws) {
  using MatrixType = Matrix<TypeParam, 2, 3>;
  EXPECT_THROW(([] -> void {
                 MatrixType matrix{{TypeParam{1}, TypeParam{2}, TypeParam{3}}};
                 (void)matrix;
               }()),
               std::invalid_argument);
}

TYPED_TEST(MatrixTest, InitializerListConstructor_WrongColumnCount_Throws) {
  using MatrixType = Matrix<TypeParam, 2, 3>;
  EXPECT_THROW(([] -> void {
                 MatrixType matrix{{TypeParam{1}, TypeParam{2}},
                                   {TypeParam{3}, TypeParam{4}}};
                 (void)matrix;
               }()),
               std::invalid_argument);
}

TYPED_TEST(MatrixTest, ZeroSizeMatrix_IteratorsAreEmpty) {
  Matrix<TypeParam, 0, 0> matrix;

  EXPECT_EQ(matrix.rows(), 0);
  EXPECT_EQ(matrix.cols(), 0);
  EXPECT_EQ(matrix.begin(), matrix.end());
}

} // namespace
