#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/numeric.hpp

// NUM-01 誤差付き比較 / NUM-02 Kahan 加算 / NUM-03 Simpson 積分 / NUM-04 Newton 法 / NUM-05 オンライン平均と分散
// NUM-06 線形回帰 / NUM-07 最小二乗法 / NUM-08 確率分布の畳み込み
//
// - approx_equal(a, b, abs_eps = 1e-9, rel_eps = 1e-9)  |a - b| <= max(abs_eps, rel_eps × max(|a|, |b|))
//   sign(x, eps = 1e-9)  -1 / 0 / 1
// - KahanSum s  add(x)、value()。kahan_sum(v) は列の補償付き和。O(n)
// - simpson(f, a, b, n)  [a, b] を偶数 n 等分した Simpson 公式。f を n + 1 回評価
// - newton(f, df, x0, iter = 100, tol = 1e-12)  |f(x)| <= tol か更新幅が tol 以下になれば近似解、
//   導関数が 0 や反復切れなら std::nullopt。最大 iter 回の評価
// - RunningStats s  add(x)、count()、mean()、variance()（母分散）、sample_variance()（不偏分散、2 個以上）。
//   Welford 法で O(1)、空間 O(1)
// - linear_regression(xs, ys)  最小二乗の直線 {傾き, 切片}（x が全て同じなら assert）。O(n)
// - least_squares(A, y)  n×d（n >= d、列フルランク）で |A c - y|² を最小にする c。Householder QR で O(n d²)
// - convolve_distribution(p, q)  独立な Z = X + Y の分布（p[i] = P(X = i)）。O(nm)

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace amentorimaru {

/// |a − b| <= max(abs_eps, rel_eps × max(|a|, |b|)) か。O(1)
inline bool approx_equal(double a, double b, double abs_eps = 1e-9, double rel_eps = 1e-9) {
  return std::abs(a - b) <= std::max(abs_eps, rel_eps * std::max(std::abs(a), std::abs(b)));
}
/// 誤差 eps で 0 とみなした符号 −1 / 0 / 1 を返す。O(1)
inline int sign(double x, double eps = 1e-9) { return x < -eps ? -1 : x > eps ? 1 : 0; }

/// 補償付き（Kahan）の和
struct KahanSum {
  double sum = 0, comp = 0;
  /// x を足す。O(1)
  void add(double x) {
    double y = x - comp;
    double t = sum + y;
    comp = (t - sum) - y;
    sum = t;
  }
  /// 和を返す。O(1)
  double value() const { return sum; }
};
/// 列の補償付きの和を返す。O(n)
inline double kahan_sum(const std::vector<double>& v) {
  KahanSum s;
  for (double x : v) s.add(x);
  return s.value();
}

/// [a, b] を偶数 n 等分した Simpson 公式の積分値を返す。O(n) 回の評価
template <typename F>
double simpson(F f, double a, double b, int n) {
  assert(n > 0 && n % 2 == 0);
  const double h = (b - a) / n;
  double s = f(a) + f(b);
  for (int i = 1; i < n; i++) s += f(a + h * i) * (i % 2 ? 4 : 2);
  return s * h / 3;
}

/// Newton 法で f(x) = 0 の近似解を返す（失敗なら nullopt）。最大 iter 回の評価
template <typename F, typename D>
std::optional<double> newton(F f, D df, double x0, int iter = 100, double tol = 1e-12) {
  double x = x0;
  for (int i = 0; i < iter; i++) {
    double fx = f(x);
    if (std::abs(fx) <= tol) return x;
    double d = df(x);
    if (d == 0 || !std::isfinite(d)) return std::nullopt;
    double nx = x - fx / d;
    if (!std::isfinite(nx)) return std::nullopt;
    if (std::abs(nx - x) <= tol * std::max(1.0, std::abs(x))) return nx;
    x = nx;
  }
  return std::nullopt;
}

/// オンラインの平均・分散（Welford 法）
struct RunningStats {
  long long n = 0;
  double mu = 0, m2 = 0;
  /// x を加える。O(1)
  void add(double x) {
    n++;
    double d = x - mu;
    mu += d / static_cast<double>(n);
    m2 += d * (x - mu);
  }
  /// 個数を返す。O(1)
  long long count() const { return n; }
  /// 平均を返す。O(1)
  double mean() const { return mu; }
  /// 母分散を返す。O(1)
  double variance() const { return n ? m2 / static_cast<double>(n) : 0.0; }
  /// 不偏分散を返す（2 個以上）。O(1)
  double sample_variance() const {
    assert(n >= 2);
    return m2 / static_cast<double>(n - 1);
  }
};

/// 最小二乗の直線 {傾き, 切片} を返す。O(n)
inline std::pair<double, double> linear_regression(const std::vector<double>& xs, const std::vector<double>& ys) {
  assert(xs.size() == ys.size() && !xs.empty());
  const double n = static_cast<double>(xs.size());
  double mx = 0, my = 0;
  for (std::size_t i = 0; i < xs.size(); i++) mx += xs[i], my += ys[i];
  mx /= n, my /= n;
  double sxx = 0, sxy = 0;
  for (std::size_t i = 0; i < xs.size(); i++) sxx += (xs[i] - mx) * (xs[i] - mx), sxy += (xs[i] - mx) * (ys[i] - my);
  assert(sxx > 0);
  double slope = sxy / sxx;
  return {slope, my - slope * mx};
}

/// |A c − y|² を最小にする c を返す（n >= d、列フルランク）。O(n d²)
inline std::vector<double> least_squares(std::vector<std::vector<double>> A, std::vector<double> y) {
  const std::size_t n = A.size(), d = n ? A[0].size() : 0;
  assert(y.size() == n && n >= d);
  // Householder で A = QR、Q^T y を同時に計算
  for (std::size_t k = 0; k < d; k++) {
    double norm = 0;
    for (std::size_t i = k; i < n; i++) norm += A[i][k] * A[i][k];
    norm = std::sqrt(norm);
    assert(norm > 0);
    double alpha = A[k][k] > 0 ? -norm : norm;
    std::vector<double> v(n, 0.0);
    for (std::size_t i = k; i < n; i++) v[i] = A[i][k];
    v[k] -= alpha;
    double vv = 0;
    for (std::size_t i = k; i < n; i++) vv += v[i] * v[i];
    if (vv == 0) continue;
    for (std::size_t j = k; j < d; j++) {
      double s = 0;
      for (std::size_t i = k; i < n; i++) s += v[i] * A[i][j];
      s = 2 * s / vv;
      for (std::size_t i = k; i < n; i++) A[i][j] -= s * v[i];
    }
    double s = 0;
    for (std::size_t i = k; i < n; i++) s += v[i] * y[i];
    s = 2 * s / vv;
    for (std::size_t i = k; i < n; i++) y[i] -= s * v[i];
  }
  std::vector<double> c(d, 0.0);
  for (std::size_t k = d; k-- > 0;) {
    double s = y[k];
    for (std::size_t j = k + 1; j < d; j++) s -= A[k][j] * c[j];
    c[k] = s / A[k][k];
  }
  return c;
}

/// 独立な X + Y の分布を返す（p[i] = P(X = i)）。O(nm)
inline std::vector<double> convolve_distribution(const std::vector<double>& p, const std::vector<double>& q) {
  if (p.empty() || q.empty()) return {};
  std::vector<double> r(p.size() + q.size() - 1, 0.0);
  for (std::size_t i = 0; i < p.size(); i++)
    for (std::size_t j = 0; j < q.size(); j++) r[i + j] += p[i] * q[j];
  return r;
}

}  // namespace amentorimaru

// END cpp/include/math/numeric.hpp
