#include "../include/LazyOps.hpp"
#include "../include/LazyParser.hpp"
#include <gtest/gtest.h>
#include <string>

using namespace lm;

class ParserTest : public ::testing::Test {
protected:
  static constexpr size_t test_size = 2;
  Matrix<double, test_size, test_size> m1;
  Matrix<double, test_size, test_size> m2;
  Sym s1{"A"};
  Sym s2{"B"};

  void SetUp() override {
    m1 = Matrix<double, test_size, test_size>{{1.0, 2.0}, {3.0, 4.0}};
    m2 = Matrix<double, test_size, test_size>{{5.0, 6.0}, {7.0, 8.0}};
  }
};

// Symbol Tests
TEST_F(ParserTest, Symbol_DefaultConstructor) {
  Sym s;
  EXPECT_EQ(s.get_name(), "X");
}

TEST_F(ParserTest, Symbol_NamedConstructor) {
  Sym s{"test"};
  EXPECT_EQ(s.get_name(), "test");
}

// Binary Expression Parsing Tests
TEST_F(ParserTest, BinaryExpr_Addition) {
  auto expr = BinaryExpr<std::plus<>, Sym, Sym>(s1, s2);
  std::string result = Parser<decltype(expr)>::parse(expr);
  EXPECT_EQ(result, "A + B");
}

TEST_F(ParserTest, BinaryExpr_Subtraction) {
  auto expr = BinaryExpr<std::minus<>, Sym, Sym>(s1, s2);
  std::string result = Parser<decltype(expr)>::parse(expr);
  EXPECT_EQ(result, "A - B");
}

TEST_F(ParserTest, BinaryExpr_Multiplication) {
  auto expr = BinaryExpr<std::multiplies<>, Sym, Sym>(s1, s2);
  std::string result = Parser<decltype(expr)>::parse(expr);
  EXPECT_EQ(result, "A * B");
}

TEST_F(ParserTest, BinaryExpr_Division) {
  auto expr = BinaryExpr<std::divides<>, Sym, Sym>(s1, s2);
  std::string result = Parser<decltype(expr)>::parse(expr);
  EXPECT_EQ(result, "A / B");
}

// Unary Expression Parsing Tests
TEST_F(ParserTest, UnaryExpr_Negation) {
  auto expr = UnaryExpr<std::negate<>, Sym>(s1);
  std::string result = Parser<decltype(expr)>::parse(expr);
  EXPECT_EQ(result, "-A");
}

TEST_F(ParserTest, UnaryExpr_Trigonometric) {
  {
    auto expr = sin(s1);
    std::string result = Parser<decltype(expr)>::parse(expr);
    EXPECT_EQ(result, "sin(A)");
  }
  {
    auto expr = cos(s1);
    std::string result = Parser<decltype(expr)>::parse(expr);
    EXPECT_EQ(result, "cos(A)");
  }
  {
    auto expr = tan(s1);
    std::string result = Parser<decltype(expr)>::parse(expr);
    EXPECT_EQ(result, "tan(A)");
  }
}

TEST_F(ParserTest, UnaryExpr_Exponential) {
  {
    auto expr = exp(s1);
    std::string result = Parser<decltype(expr)>::parse(expr);
    EXPECT_EQ(result, "exp(A)");
  }
  {
    auto expr = log(s1);
    std::string result = Parser<decltype(expr)>::parse(expr);
    EXPECT_EQ(result, "log(A)");
  }
}

// Complex Expression Parsing Tests
TEST_F(ParserTest, ComplexExpr_ChainedOperations) {
  Sym s3{"C"};
  auto inner = BinaryExpr<std::plus<>, Sym, Sym>(s1, s2);
  auto outer = BinaryExpr<std::multiplies<>, decltype(inner), Sym>(inner, s3);
  std::string result = Parser<decltype(outer)>::parse(outer);
  EXPECT_EQ(result, "(A + B) * C");
}

TEST_F(ParserTest, ComplexExpr_NestedFunctions) {
  auto inner = sin(s1);
  auto outer = cos(inner);
  std::string result = Parser<decltype(outer)>::parse(outer);
  EXPECT_EQ(result, "cos(sin(A))");
}

// Matrix Expression Parsing Tests
TEST_F(ParserTest, MatrixExpr_BasicOperations) {
  // Test matrix parsing
  std::string result = Parser<Matrix<double, test_size, test_size>>::parse(m1);
  // The actual format will depend on your Matrix::parse implementation
  EXPECT_FALSE(result.empty());
}

TEST_F(ParserTest, MatrixExpr_ComplexOperations) {
  auto expr = matmul(m1, m2);
  std::string result = Parser<decltype(expr)>::parse(expr);
  // The actual format will depend on your implementation
  EXPECT_FALSE(result.empty());
}
