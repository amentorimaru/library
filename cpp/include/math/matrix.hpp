#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/matrix.hpp

// MAT-01 固定長行列と 2×2・3×3 行列式 / MAT-02 動的行列と積 / MAT-03 行列累乗 / MAT-04 行列式 / MAT-05 逆行列
// MAT-06 掃き出し法と連立方程式 / MAT-07 階数と核の基底 / MAT-10 特性多項式 / MAT-11 疎行列とベクトルの積
// MAT-12 半環上の行列積 / MAT-13 アフィン変換
// 要素型 T の既定は long long。加減乗算・非負整数累乗・det2・det3・determinant は整数でも正しい。
// 掃き出し系（gaussian_elimination、inverse、solve_linear、matrix_rank、kernel_basis、characteristic_polynomial）は
// 体の上の演算を前提とし、組み込み整数型を渡すとコンパイルエラーにする（暗黙に double へは変換しない）。
// modint は素数法であること。浮動小数点型では絶対値最大の軸を選び、|x| <= eps を 0 とみなす（eps = 1e-12）。
//
// - FixedMatrix<T, N>（std::array）  identity()、* と pow(k)。StaticMatrix<N, T = long long> はその別名
//   （StaticMatrix<3> g は FixedMatrix<long long, 3>）。det2(a, b, c, d) = ad - bc、det3(m)。O(N³)
// - Matrix<T = long long> a(n, m, init = T())  型は省略可。Matrix a(2, 3) は long long、Matrix b(2, 3, 0.5) は double、
//   Matrix(二次元 vector) は要素型から推論（Matrix c(2, 3, 0) は int になるので Matrix<> c(2, 3, 0) と書く）。
//   a[i][j]、rows()、cols()、+ - *、Matrix<>::identity(n)、pow(k)（正方、k >= 0。最後の不要な二乗はしない）、
//   mul_vec(v)。積 O(nkm)、累乗 O(n³ log k)。中間積が T に収まることは利用者が保証する。
//   modint の積は、積を uint64_t に K = ⌊(2^64 − M) / (M − 1)²⌋ 回（998244353 なら 18 回）足すごとに剰余を取り、0 の要素は飛ばす
// - ModMatrix<M = 998244353>  Matrix<StaticModInt<M>> の別名（ModMatrix<> と ModMatrix<1000000007>）
// - determinant(a)  正方行列の行列式。体なら消去法。O(n³)
//   整数型（符号付き・符号なし・__int128 系。厳密な -std=c++20 でも同じ）は w を T のビット幅として
//   Z/2^w 上で割り算なしに近い消去をする（2 の指数が最小の要素を軸に選び、奇数部分の逆元だけを使う）。
//   途中で桁あふれの未定義動作は起きず、真の値が T に収まればその値、符号なし型では 2^w を法とした値。O(n³)
// - inverse(a)  逆行列（特異なら std::nullopt。0×0 は 0×0 を返す）。O(n³)
// - gaussian_elimination(a)  a を行簡約階段形へ（その場）。主成分のある列の番号の列を返す。O(nm min(n, m))
// - solve_linear(a, b)  a x = b。解なしなら std::nullopt、あれば {特殊解, 核の基底}（解は 特殊解 + 基底の一次結合）
// - matrix_rank(a)、kernel_basis(a)（a x = 0 の解空間の基底）
// - characteristic_polynomial(a)  det(x I - a) の係数（添字が次数、長さ n + 1、最高次 1）。Hessenberg 化で O(n³)
// - SparseMatrix<T = long long> s(n, m)  add(i, j, v) を積んでから mul(v)（O(n + 非零数)）。同じ位置の重複は和になる
// - semiring_mul(a, b, add, mul, zero)  (a ⊗ b)[i][j] = ⊕_k a[i][k] ⊗ b[k][j]。min_plus_mul(a, b) は
//   std::numeric_limits<T>::max() を ∞ として扱う最短路用。O(n³)
// - Affine2D<T = long long>  3×3 同次座標の変換。translate(dx, dy)、scale(sx, sy)、rotate(θ)（浮動小数点）、rotate90()（反時計回り）、
//   reflect_x()（x 軸に関する反転）、then(g)（自分の後に g）、apply(x, y)。合成 O(1)

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "modint.hpp"

namespace amentorimaru {

namespace mat_detail {
template <typename T>
bool is_zero(const T& x) {
  if constexpr (std::is_floating_point_v<T>) return std::abs(x) <= static_cast<T>(1e-12);
  else return x == T();
}
// 組み込み整数（__int128 系を含む。厳密な -std=c++20 では std::is_integral_v<__int128> が偽になるため別に判定）
template <typename T>
constexpr bool int_like_v = std::is_integral_v<std::remove_cv_t<T>> || std::is_same_v<std::remove_cv_t<T>, __int128> ||
                            std::is_same_v<std::remove_cv_t<T>, unsigned __int128>;
template <typename T>
constexpr bool field_like_v = !int_like_v<T>;
template <typename T>
struct to_unsigned {
  using type = std::make_unsigned_t<T>;
};
template <>
struct to_unsigned<__int128> {
  using type = unsigned __int128;
};
template <>
struct to_unsigned<unsigned __int128> {
  using type = unsigned __int128;
};
// 奇数 u の 2^w を法とする逆元（ニュートン法。1 回で正しいビット数が倍になる）
template <typename W>
W inv_odd(W u) {
  W x = u;  // u·u ≡ 1 (mod 8)
  for (int i = 0; i < 7; i++) x = static_cast<W>(x * static_cast<W>(W(2) - static_cast<W>(u * x)));
  return x;
}
// Z/2^w 上の行列式（w は W のビット幅）。符号なし演算のみなので桁あふれは剰余として正しく扱われる
template <typename W>
W det_mod_pow2(std::vector<std::vector<W>> a) {
  const std::size_t n = a.size();
  W det = W(1);
  for (std::size_t k = 0; k < n; k++) {
    // 残りの小行列で最下位の立っているビットが最小の要素を探す（奇数が見つかれば即決）
    std::size_t pi = n, pj = n;
    W best = W();
    for (std::size_t i = k; i < n && best != W(1); i++)
      for (std::size_t j = k; j < n; j++) {
        const W x = a[i][j];
        if (x == W()) continue;
        const W low = static_cast<W>(x & static_cast<W>(~x + W(1)));
        if (pi == n || low < best) {
          best = low, pi = i, pj = j;
          if (best == W(1)) break;
        }
      }
    if (pi == n) return W();
    if (pi != k) std::swap(a[pi], a[k]), det = static_cast<W>(W() - det);
    if (pj != k) {
      for (std::size_t i = 0; i < n; i++) std::swap(a[i][pj], a[i][k]);
      det = static_cast<W>(W() - det);
    }
    const W p = a[k][k];
    det = static_cast<W>(det * p);
    int v = 0;
    while (((best >> v) & W(1)) == W()) v++;
    const W uinv = inv_odd(static_cast<W>(p >> v));
    for (std::size_t i = k + 1; i < n; i++) {
      if (a[i][k] == W()) continue;
      // a[i][k] は 2^v の倍数なので f·p = a[i][k]（mod 2^w）
      const W f = static_cast<W>(static_cast<W>(a[i][k] >> v) * uinv);
      for (std::size_t j = k; j < n; j++) a[i][j] = static_cast<W>(a[i][j] - static_cast<W>(f * a[k][j]));
    }
  }
  return det;
}
template <typename T>
double magnitude(const T& x) {
  if constexpr (std::is_floating_point_v<T>) return static_cast<double>(std::abs(x));
  else return is_zero(x) ? 0.0 : 1.0;
}
}  // namespace mat_detail

/// N × N の固定長行列（std::array）
template <typename T, std::size_t N>
struct FixedMatrix {
  std::array<std::array<T, N>, N> a{};
  /// i 行目を返す。O(1)
  std::array<T, N>& operator[](std::size_t i) { return a[i]; }
  const std::array<T, N>& operator[](std::size_t i) const { return a[i]; }
  /// 単位行列を返す。O(N²)
  static FixedMatrix identity() {
    FixedMatrix r;
    for (std::size_t i = 0; i < N; i++) r.a[i][i] = T(1);
    return r;
  }
  /// 行列の積を返す。O(N³)
  FixedMatrix operator*(const FixedMatrix& b) const {
    FixedMatrix r;
    for (std::size_t i = 0; i < N; i++)
      for (std::size_t k = 0; k < N; k++)
        for (std::size_t j = 0; j < N; j++) r.a[i][j] += a[i][k] * b.a[k][j];
    return r;
  }
  /// k 乗を返す。O(N³ log k)
  FixedMatrix pow(std::uint64_t k) const {
    FixedMatrix r = identity(), x = *this;
    while (k) {
      if (k & 1) r = r * x;
      k >>= 1;
      if (k) x = x * x;  // 残りがあるときだけ二乗する
    }
    return r;
  }
};

/// FixedMatrix<T, N> の別名（T の既定は long long）
template <std::size_t N, typename T = long long>
using StaticMatrix = FixedMatrix<T, N>;

/// ad − bc を返す。O(1)
template <typename T>
T det2(const T& a, const T& b, const T& c, const T& d) {
  return a * d - b * c;
}
/// 3 × 3 の行列式を返す。O(1)
template <typename T>
T det3(const FixedMatrix<T, 3>& m) {
  return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
         m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

/// n × m の動的行列
template <typename T = long long>
struct Matrix {
  std::size_t n = 0, m = 0;
  std::vector<std::vector<T>> a;
  Matrix() = default;
  /// n × m を init で埋めて作る。O(nm)
  Matrix(std::size_t n_, std::size_t m_, T init = T()) : n(n_), m(m_), a(n_, std::vector<T>(m_, init)) {}
  /// 二次元 vector から作る。O(nm)
  explicit Matrix(const std::vector<std::vector<T>>& v) : n(v.size()), m(v.empty() ? 0 : v[0].size()), a(v) {}
  /// 行数を返す。O(1)
  std::size_t rows() const { return n; }
  /// 列数を返す。O(1)
  std::size_t cols() const { return m; }
  /// i 行目を返す。O(1)
  std::vector<T>& operator[](std::size_t i) { return a[i]; }
  const std::vector<T>& operator[](std::size_t i) const { return a[i]; }
  /// n × n の単位行列を返す。O(n²)
  static Matrix identity(std::size_t n) {
    Matrix r(n, n);
    for (std::size_t i = 0; i < n; i++) r.a[i][i] = T(1);
    return r;
  }
  /// 和を返す。O(nm)
  Matrix operator+(const Matrix& b) const {
    assert(n == b.n && m == b.m);
    Matrix r = *this;
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < m; j++) r.a[i][j] += b.a[i][j];
    return r;
  }
  /// 差を返す。O(nm)
  Matrix operator-(const Matrix& b) const {
    assert(n == b.n && m == b.m);
    Matrix r = *this;
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < m; j++) r.a[i][j] -= b.a[i][j];
    return r;
  }
  /// 積を返す（modint は剰余をまとめて取る）。O(nkm)
  Matrix operator*(const Matrix& b) const {
    assert(m == b.n);
    Matrix r(n, b.m);
    if constexpr (std::is_base_of_v<ModIntBase<T>, T>) {
      // modint：積 x·y <= (M−1)² を uint64_t に K 回まで足してから剰余を取る。剰余の直後は M − 1 以下なので
      // K = ⌊(2^64 − 1 − (M − 1)) / (M − 1)²⌋ とすれば M − 1 + K (M − 1)² <= 2^64 − 1 であふれない
      // （998244353 なら K = 18、2^31 未満の任意の法でも K >= 3）。0 の要素は飛ばす
      const std::uint64_t M = T::mod();
      if (M == 1) return r;
      const std::uint64_t sq = (M - 1) * (M - 1);
      const std::uint64_t K = (UINT64_MAX - (M - 1)) / sq;
      std::vector<std::uint64_t> acc(b.m);
      for (std::size_t i = 0; i < n; i++) {
        std::fill(acc.begin(), acc.end(), 0);
        std::uint64_t cnt = 0;
        for (std::size_t k = 0; k < m; k++) {
          const std::uint64_t x = a[i][k].val();
          if (x == 0) continue;
          const T* bk = b.a[k].data();
          for (std::size_t j = 0; j < b.m; j++) acc[j] += x * bk[j].val();
          if (++cnt == K) {
            for (auto& v : acc) v %= M;
            cnt = 0;
          }
        }
        for (std::size_t j = 0; j < b.m; j++) r.a[i][j] = T::raw(static_cast<std::uint32_t>(acc[j] % M));
      }
      return r;
    }
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t k = 0; k < m; k++) {
        const T x = a[i][k];
        if (x == T()) continue;
        for (std::size_t j = 0; j < b.m; j++) r.a[i][j] += x * b.a[k][j];
      }
    return r;
  }
  /// 行列とベクトルの積を返す。O(nm)
  std::vector<T> mul_vec(const std::vector<T>& v) const {
    assert(v.size() == m);
    std::vector<T> r(n, T());
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < m; j++) r[i] += a[i][j] * v[j];
    return r;
  }
  /// k 乗を返す（正方）。O(n³ log k)
  Matrix pow(std::uint64_t k) const {
    assert(n == m);
    Matrix r = identity(n), x = *this;
    while (k) {
      if (k & 1) r = r * x;
      k >>= 1;
      if (k) x = x * x;  // 残りがあるときだけ二乗する
    }
    return r;
  }
};

/// Matrix<StaticModInt<M>> の別名
template <std::uint32_t M = 998244353>
using ModMatrix = Matrix<StaticModInt<M>>;

/// 行簡約階段形にし（その場）、主成分のある列の番号を返す（体のみ）。O(nm min(n, m))
template <typename T>
std::vector<std::size_t> gaussian_elimination(Matrix<T>& a) {
  static_assert(mat_detail::field_like_v<T>, "gaussian_elimination: 体の要素型（modint、double など）が必要。整数行列は割り算が切り捨てになる");
  std::vector<std::size_t> piv;
  std::size_t r = 0;
  for (std::size_t c = 0; c < a.m && r < a.n; c++) {
    std::size_t p = r;
    for (std::size_t i = r + 1; i < a.n; i++)
      if (mat_detail::magnitude(a[i][c]) > mat_detail::magnitude(a[p][c])) p = i;
    if (mat_detail::is_zero(a[p][c])) continue;
    std::swap(a.a[p], a.a[r]);
    const T inv = T(1) / a[r][c];
    for (std::size_t j = c; j < a.m; j++) a[r][j] *= inv;
    for (std::size_t i = 0; i < a.n; i++) {
      if (i == r || mat_detail::is_zero(a[i][c])) continue;
      const T f = a[i][c];
      for (std::size_t j = c; j < a.m; j++) a[i][j] -= f * a[r][j];
    }
    piv.push_back(c);
    r++;
  }
  return piv;
}

/// 行列式を返す（体は消去法。整数型は割り算なしで、真の値が T に収まればその値、符号なし型は 2^w を法とした値）。O(n³)
template <typename T>
T determinant(Matrix<T> a) {
  assert(a.n == a.m);
  if constexpr (mat_detail::int_like_v<T>) {
    static_assert(!std::is_same_v<std::remove_cv_t<T>, bool>, "determinant: bool 行列は対象外");
    using U = typename mat_detail::to_unsigned<std::remove_cv_t<T>>::type;
    // unsigned short などは int に昇格して符号付きの桁あふれになるので、unsigned int 以上の幅で計算する
    using W = std::conditional_t<(sizeof(U) < sizeof(unsigned)), unsigned, U>;
    std::vector<std::vector<W>> w(a.n, std::vector<W>(a.n));
    for (std::size_t i = 0; i < a.n; i++)
      for (std::size_t j = 0; j < a.n; j++) w[i][j] = static_cast<W>(static_cast<U>(a[i][j]));
    return static_cast<T>(static_cast<U>(mat_detail::det_mod_pow2(std::move(w))));
  } else {
    T det = T(1);
    for (std::size_t c = 0; c < a.n; c++) {
      std::size_t p = c;
      for (std::size_t i = c + 1; i < a.n; i++)
        if (mat_detail::magnitude(a[i][c]) > mat_detail::magnitude(a[p][c])) p = i;
      if (mat_detail::is_zero(a[p][c])) return T();
      if (p != c) std::swap(a.a[p], a.a[c]), det = -det;
      det *= a[c][c];
      const T inv = T(1) / a[c][c];
      for (std::size_t i = c + 1; i < a.n; i++) {
        if (mat_detail::is_zero(a[i][c])) continue;
        const T f = a[i][c] * inv;
        for (std::size_t j = c; j < a.n; j++) a[i][j] -= f * a[c][j];
      }
    }
    return det;
  }
}

/// 逆行列を返す（特異なら nullopt、体のみ）。O(n³)
template <typename T>
std::optional<Matrix<T>> inverse(const Matrix<T>& a) {
  static_assert(mat_detail::field_like_v<T>, "inverse: 体の要素型（modint、double など）が必要");
  assert(a.n == a.m);
  const std::size_t n = a.n;
  if (n == 0) return Matrix<T>(0, 0);
  Matrix<T> b(n, 2 * n);
  for (std::size_t i = 0; i < n; i++) {
    for (std::size_t j = 0; j < n; j++) b[i][j] = a[i][j];
    b[i][n + i] = T(1);
  }
  auto piv = gaussian_elimination(b);
  if (piv.size() < n || piv[n - 1] != n - 1) return std::nullopt;
  Matrix<T> r(n, n);
  for (std::size_t i = 0; i < n; i++)
    for (std::size_t j = 0; j < n; j++) r[i][j] = b[i][n + j];
  return r;
}

/// a x = b を解き {特殊解, 核の基底} を返す（解なしは nullopt、体のみ）。O(nm min(n, m))
template <typename T>
std::optional<std::pair<std::vector<T>, std::vector<std::vector<T>>>> solve_linear(const Matrix<T>& a, const std::vector<T>& b) {
  static_assert(mat_detail::field_like_v<T>, "solve_linear: 体の要素型（modint、double など）が必要");
  assert(a.n == b.size());
  const std::size_t n = a.n, m = a.m;
  Matrix<T> aug(n, m + 1);
  for (std::size_t i = 0; i < n; i++) {
    for (std::size_t j = 0; j < m; j++) aug[i][j] = a[i][j];
    aug[i][m] = b[i];
  }
  auto piv = gaussian_elimination(aug);
  if (!piv.empty() && piv.back() == m) return std::nullopt;
  std::vector<T> x(m, T());
  std::vector<char> is_piv(m, 0);
  for (std::size_t r = 0; r < piv.size(); r++) x[piv[r]] = aug[r][m], is_piv[piv[r]] = 1;
  std::vector<std::vector<T>> basis;
  for (std::size_t f = 0; f < m; f++) {
    if (is_piv[f]) continue;
    std::vector<T> v(m, T());
    v[f] = T(1);
    for (std::size_t r = 0; r < piv.size(); r++) v[piv[r]] = -aug[r][f];
    basis.push_back(v);
  }
  return std::make_pair(x, basis);
}

/// 階数を返す（体のみ）。O(nm min(n, m))
template <typename T>
std::size_t matrix_rank(Matrix<T> a) {
  static_assert(mat_detail::field_like_v<T>, "matrix_rank: 体の要素型（modint、double など）が必要");
  return gaussian_elimination(a).size();
}
/// a x = 0 の解空間の基底を返す（体のみ）。O(nm min(n, m))
template <typename T>
std::vector<std::vector<T>> kernel_basis(const Matrix<T>& a) {
  return solve_linear(a, std::vector<T>(a.n, T()))->second;
}

/// 特性多項式 det(xI − a) の係数（添字が次数）を返す（体のみ）。O(n³)
template <typename T>
std::vector<T> characteristic_polynomial(Matrix<T> a) {
  static_assert(mat_detail::field_like_v<T>, "characteristic_polynomial: 体の要素型（modint、double など）が必要");
  assert(a.n == a.m);
  const std::size_t n = a.n;
  // 上 Hessenberg 形へ相似変換
  for (std::size_t j = 0; j + 2 <= n; j++) {
    std::size_t p = j + 1;
    for (std::size_t i = j + 2; i < n; i++)
      if (mat_detail::magnitude(a[i][j]) > mat_detail::magnitude(a[p][j])) p = i;
    if (mat_detail::is_zero(a[p][j])) continue;
    if (p != j + 1) {
      std::swap(a.a[p], a.a[j + 1]);
      for (std::size_t i = 0; i < n; i++) std::swap(a[i][p], a[i][j + 1]);
    }
    const T inv = T(1) / a[j + 1][j];
    for (std::size_t i = j + 2; i < n; i++) {
      if (mat_detail::is_zero(a[i][j])) continue;
      const T f = a[i][j] * inv;
      for (std::size_t k = 0; k < n; k++) a[i][k] -= f * a[j + 1][k];
      for (std::size_t k = 0; k < n; k++) a[k][j + 1] += f * a[k][i];
    }
  }
  // p[k] = 先頭 k×k の特性多項式
  std::vector<std::vector<T>> p(n + 1);
  p[0] = {T(1)};
  for (std::size_t k = 0; k < n; k++) {
    // p[k+1] = (x - a[k][k]) p[k] - Σ_{i<k} a[i][k] (Π_{i<j<=k} a[j][j-1]) p[i]
    std::vector<T> q(k + 2, T());
    for (std::size_t d = 0; d <= k; d++) q[d + 1] += p[k][d], q[d] -= a[k][k] * p[k][d];
    T prod = T(1);
    for (std::size_t i = k; i-- > 0;) {
      prod *= a[i + 1][i];
      const T coef = a[i][k] * prod;
      if (mat_detail::is_zero(coef)) continue;
      for (std::size_t d = 0; d < p[i].size(); d++) q[d] -= coef * p[i][d];
    }
    p[k + 1] = q;
  }
  return p[n];
}

/// 疎行列（ベクトルとの積用）
template <typename T = long long>
struct SparseMatrix {
  std::size_t n, m;
  std::vector<std::pair<std::size_t, std::pair<std::size_t, T>>> raw;
  std::vector<std::size_t> start;
  std::vector<std::pair<std::size_t, T>> ent;
  bool built = false;
  /// n × m の零行列を作る
  SparseMatrix(std::size_t n_, std::size_t m_) : n(n_), m(m_) {}
  /// (i, j) に v を加える（同じ位置は和）。O(1)
  void add(std::size_t i, std::size_t j, T v) {
    assert(i < n && j < m);
    raw.push_back({i, {j, v}});
    built = false;
  }
  void build() {
    start.assign(n + 1, 0);
    for (auto& e : raw) start[e.first + 1]++;
    for (std::size_t i = 0; i < n; i++) start[i + 1] += start[i];
    ent.assign(raw.size(), {0, T()});
    std::vector<std::size_t> pos(start.begin(), start.end() - 1);
    for (auto& e : raw) ent[pos[e.first]++] = e.second;
    built = true;
  }
  /// 行列とベクトルの積を返す。O(n + 非零数)
  std::vector<T> mul(const std::vector<T>& v) {
    assert(v.size() == m);
    if (!built) build();
    std::vector<T> r(n, T());
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t k = start[i]; k < start[i + 1]; k++) r[i] += ent[k].second * v[ent[k].first];
    return r;
  }
};

/// 半環上の行列積 ⊕_k a[i][k] ⊗ b[k][j] を返す。O(n³)
template <typename T, typename Add, typename Mul>
std::vector<std::vector<T>> semiring_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b, Add add, Mul mul, T zero) {
  const std::size_t n = a.size(), k = b.size(), m = b.empty() ? 0 : b[0].size();
  std::vector<std::vector<T>> r(n, std::vector<T>(m, zero));
  for (std::size_t i = 0; i < n; i++) {
    assert(a[i].size() == k);
    for (std::size_t t = 0; t < k; t++)
      for (std::size_t j = 0; j < m; j++) r[i][j] = add(r[i][j], mul(a[i][t], b[t][j]));
  }
  return r;
}

/// (min, +) の行列積を返す（max() を ∞ として扱う）。O(n³)
template <typename T>
std::vector<std::vector<T>> min_plus_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b) {
  const T INF = std::numeric_limits<T>::max();
  return semiring_mul(
      a, b, [](const T& x, const T& y) { return std::min(x, y); }, [INF](const T& x, const T& y) { return x == INF || y == INF ? INF : x + y; },
      INF);
}

/// 3 × 3 同次座標による平面のアフィン変換
template <typename T = long long>
struct Affine2D {
  // [[a, b, c], [d, e, f], [0, 0, 1]]
  T a = T(1), b = T(), c = T(), d = T(), e = T(1), f = T();
  /// 平行移動を返す。O(1)
  static Affine2D translate(T dx, T dy) { return {T(1), T(), dx, T(), T(1), dy}; }
  /// 拡大縮小を返す。O(1)
  static Affine2D scale(T sx, T sy) { return {sx, T(), T(), T(), sy, T()}; }
  /// 角 theta の回転を返す（浮動小数点）。O(1)
  static Affine2D rotate(T theta) {
    static_assert(std::is_floating_point_v<T>);
    return {std::cos(theta), -std::sin(theta), T(), std::sin(theta), std::cos(theta), T()};
  }
  /// 反時計回り 90° の回転を返す。O(1)
  static Affine2D rotate90() { return {T(), T(-1), T(), T(1), T(), T()}; }
  /// x 軸に関する反転を返す。O(1)
  static Affine2D reflect_x() { return {T(1), T(), T(), T(), T(-1), T()}; }
  // 自分を適用した後に g
  /// 自分の後に g を適用する変換を返す。O(1)
  Affine2D then(const Affine2D& g) const {
    return {g.a * a + g.b * d, g.a * b + g.b * e, g.a * c + g.b * f + g.c, g.d * a + g.e * d, g.d * b + g.e * e, g.d * c + g.e * f + g.f};
  }
  /// 点 (x, y) を変換した座標を返す。O(1)
  std::pair<T, T> apply(T x, T y) const { return {a * x + b * y + c, d * x + e * y + f}; }
};

}  // namespace amentorimaru

// END cpp/include/math/matrix.hpp
