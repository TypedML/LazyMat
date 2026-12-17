#ifndef __LAZYEXPR_H__
#define __LAZYEXPR_H__

#include "../include/LazyMatrix.hpp"

#include <cassert>
#include <functional>
#include <type_traits>
#include <utility>

namespace lm {

template <typename Derived> class MatExpr {
public:
  auto operator()(std::size_t i, std::size_t j) const -> decltype(auto) {
    return static_cast<const Derived &>(*this)(i, j);
  }

  auto rows() const -> std::pair<std::size_t, std::size_t> {
    return static_cast<const Derived &>(*this).rows();
  }

  auto cols() const -> std::pair<std::size_t, std::size_t> {
    return static_cast<const Derived &>(*this).cols();
  }

  auto operator()(std::size_t i) const -> decltype(auto) {
    return static_cast<const Derived &>(*this)(i);
  }
};

/**
 * @brief Template functor for binary expressions. Contains an abstract
 * representation of binary ops and an API for recursively calling eval via
 * `operator()` overload.
 *
 * @tparam Op Operator type specified in `LazyOps.hpp`
 * @tparam Lhs Left hand side of the expr.
 * @tparam Rhs Righ hand side of the expr.
 */
template <typename Op, typename Lhs, typename Rhs, typename = void>
class BinaryExpr : public MatExpr<BinaryExpr<Op, Lhs, Rhs>> {

public:
  BinaryExpr(const Lhs &lhs_expr, const Rhs &rhs_expr)
      : lhs(lhs_expr), rhs(rhs_expr) {}

  auto operator()(std::size_t i, std::size_t j) const noexcept {
    return op(lhs(i, j), rhs(i, j));
  }

  auto rows() const -> std::pair<std::size_t, std::size_t> {
    return {lhs.rows(), rhs.rows()};
  }

  auto cols() const -> std::pair<std::size_t, std::size_t> {
    return {rhs.cols(), lhs.cols()};
  }

private:
  Lhs lhs;
  Rhs rhs;
  Op op;
};

template <typename Op, typename T, std::size_t Rows1, std::size_t Cols1,
          std::size_t Rows2, std::size_t Cols2>
class BinaryExpr<Op, Matrix<T, Rows1, Cols1>, Matrix<T, Rows2, Cols2>>
    : public MatExpr<
          BinaryExpr<Op, Matrix<T, Rows1, Cols1>, Matrix<T, Rows2, Cols2>>> {

public:
  BinaryExpr(const Matrix<T, Rows1, Cols1> &lhs_matrix,
             const Matrix<T, Rows2, Cols2> &rhs_matrix)
      : lhs(lhs_matrix), rhs(rhs_matrix) {
#ifdef DEBUG
    assert(Rows1 == Rows2 && Cols1 == Cols2 && "Dimensions mismatch");
#else
    static_assert(Rows1 == Rows2 && Cols1 == Cols2, "Dimensions mismatch");
#endif
  }

  auto operator()(std::size_t i, std::size_t j) const noexcept {
    return op(lhs.get()(i, j), rhs.get()(i, j));
  }

  auto rows() const -> std::pair<std::size_t, std::size_t> {
    return {lhs.get().rows(), rhs.get().rows()};
  }

private:
  std::reference_wrapper<const Matrix<T, Rows1, Cols1>> lhs;
  std::reference_wrapper<const Matrix<T, Rows2, Cols2>> rhs;
  Op op;
};
template <typename Op, typename Lhs, typename Rhs>
class BinaryExpr<Op, Lhs, Rhs, std::enable_if_t<std::is_arithmetic<Rhs>::value>>
    : public MatExpr<BinaryExpr<Op, Lhs, Rhs>> {
public:
  BinaryExpr(const Lhs &lhs_expr, const Rhs &rhs_expr)
      : lhs(lhs_expr), rhs(rhs_expr) {}

  auto operator()(std::size_t i, std::size_t j) const noexcept {
    return op(lhs(i, j), rhs);
  }

  auto rows() const -> std::pair<std::size_t, std::size_t> {
    return {lhs.rows(), 1};
  }

  auto cols() const -> std::pair<std::size_t, std::size_t> {
    return {lhs.cols(), 1};
  }

private:
  Lhs lhs;
  Rhs rhs;
  Op op;
};

template <typename Op, typename Lhs, typename Rhs>
class BinaryExpr<Op, Lhs, Rhs, std::enable_if_t<std::is_arithmetic<Lhs>::value>>
    : public MatExpr<BinaryExpr<Op, Lhs, Rhs>> {
public:
  BinaryExpr(const Lhs &lhs_expr, const Rhs &rhs_expr)
      : lhs(lhs_expr), rhs(rhs_expr) {}

  auto operator()(std::size_t i, std::size_t j) const noexcept {
    return op(lhs, rhs(i, j));
  }

  auto rows() const -> std::pair<std::size_t, std::size_t> {
    return {1, rhs.rows()};
  }

  auto cols() const -> std::pair<std::size_t, std::size_t> {
    return {1, rhs.cols()};
  }

private:
  Lhs lhs;
  Rhs rhs;
  Op op;
};
/**
 * @brief Template functor for unary expressions. Contains an abstract
 * representation of unary ops and an API for recursively calling eval via
 * `operator()` overload.
 *
 * @tparam Op Operator type specified in `LazyOps.hpp`
 * @tparam Expr Unary expression
 */
template <typename Op, typename Expr>
class UnaryExpr : public MatExpr<UnaryExpr<Op, Expr>> {
public:
  UnaryExpr(const Expr &unary_expr) : expr(unary_expr) {}

  auto operator()(std::size_t i, std::size_t j) const { return op(expr(i, j)); }

  auto rows() const { return expr.rows(); }
  auto cols() const { return expr.cols(); }

private:
  Expr expr;
  Op op;
};

/**
 * @brief Template functor for matrix multiplication expressions. Contains an
 * operator() for evaluating the expression lazily. Works with `matmul(Expr,
 * Expr)` types to represent MatMulExpr<Ops,Ops> computation *
 * @tparam Lhs Left hand side of the expr.
 * @tparam Rhs Right hand side of the expr.
 */
template <typename Lhs, typename Rhs>
class MatMulExpr : public MatExpr<MatMulExpr<Lhs, Rhs>> {
public:
  MatMulExpr(const Lhs &lhs_expr, const Rhs &rhs_expr)
      : m_lhs(lhs_expr), m_rhs(rhs_expr) {}

  auto operator()(std::size_t i, std::size_t j) const {
    auto result = m_lhs(i, 0) * m_rhs(0, j);
#ifdef __clang__
#pragma clang loop vectorize(enable)
#endif
    for (std::size_t k = 1; k < m_lhs.cols(); ++k) {
      result += m_lhs(i, k) * m_rhs(k, j);
    }
    return result;
  }

  auto rows() const -> std::size_t { return m_lhs.rows(); }
  auto cols() const -> std::size_t { return m_rhs.cols(); }

private:
  Lhs m_lhs;
  Rhs m_rhs;
};

template <typename T, std::size_t Rows1, std::size_t Cols1, std::size_t Rows2,
          std::size_t Cols2>
class MatMulExpr<Matrix<T, Rows1, Cols1>, Matrix<T, Rows2, Cols2>> {
public:
  MatMulExpr(const Matrix<T, Rows1, Cols1> &lhs_matrix,
             const Matrix<T, Rows2, Cols2> &rhs_matrix)
      : m_lhs(lhs_matrix), m_rhs(rhs_matrix) {
#ifdef DEBUG
    assert(Cols1 == Rows2 && "Dimensions mismatch");
#else
    static_assert(Cols1 == Rows2, "Dimensions mismatch");
#endif
  }

  auto operator()(std::size_t i, std::size_t j) const {
    auto result = m_lhs.get()(i, 0) * m_rhs.get()(0, j);
#ifdef __clang__
#pragma clang loop vectorize(enable)
#endif
    for (std::size_t k = 1; k < Cols1; ++k) {
      result += m_lhs.get()(i, k) * m_rhs.get()(k, j);
    }
    return result;
  }

  auto rows() const -> std::size_t { return Rows1; }
  auto cols() const -> std::size_t { return Cols2; }

private:
  std::reference_wrapper<const Matrix<T, Rows1, Cols1>> m_lhs;
  std::reference_wrapper<const Matrix<T, Rows2, Cols2>> m_rhs;
};

} // namespace lm

#endif // __LAZYEXPR_H__