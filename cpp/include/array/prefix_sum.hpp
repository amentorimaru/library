#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/array/prefix_sum.hpp

// SUM-01 一次元累積和 / SUM-02 二次元累積和 / SUM-04 一次元いもす / SUM-05 二次元いもす
// SUM-03 三次元累積和 / SUM-06 斜め累積和 / SUM-07 円環累積和 / SUM-08 等差数列の区間加算
// SUM-09 座標圧縮付き長方形加算
// 区間はすべて半開区間。添字は 0 始まり。
//
// - PrefixSum<T> s(v)            s.sum(l, r) = v[l] + ... + v[r-1]。0 <= l <= r <= n。構築 O(n)、質問 O(1)
//   s.data は先頭の 0 を含む累積和。例 [3,1,4,1] → [0,3,4,8,9]、sum(1,3) = 5
// - PrefixSum2D<T> s(m)          s.sum(r0, c0, r1, c1) = [r0,r1)×[c0,c1) の和。構築 O(HW)、質問 O(1)
// - Imos<T> im(n)                im.add(l, r, x) で [l,r) に x を加え、im.build() で各位置の値。O(n + q)
// - Imos2D<T> im(h, w)           im.add(r0, c0, r1, c1, x)、im.build()。O(HW + q)
// - PrefixSum3D<T> s(a)           s.sum(x0, y0, z0, x1, y1, z1) は直方体 [x0,x1)×[y0,y1)×[z0,z1) の和。構築 O(全要素数)
// - DiagonalSum<T> s(m)          s.down(r, c, k) は (r,c), (r+1,c+1), …, (r+k-1,c+k-1) の和、
//                                s.anti(r, c, k) は (r,c), (r+1,c-1), … の和（k 個、盤内であること）。構築 O(HW)、質問 O(1)
// - CircularSum<T> s(v)          s.sum(start, len) は start から len 個を円環で（len >= 0、n 周を超えてもよい）。O(1)
// - ArithmeticImos<T> im(n)      im.add(l, r, a, d) で i ∈ [l, r) に a + d (i - l) を加え、im.build()。O(n + q)
// - RectangleAdd<X, T> ra        ra.add(x0, y0, x1, y1, w) で [x0,x1)×[y0,y1) に w。ra.build() は xs・ys（圧縮座標）と
//                                cell[i][j]（[xs[i],xs[i+1])×[ys[j],ys[j+1]) の値）。O(q log q + 圧縮後の面積)
// T は和が型に収まること。T を省略すると long long（RectangleAdd は X, T とも long long）。
// 列から作るものは型を省略すると入力の要素型から集計型を推論する（整数は 64 bit。vector<int> でも long long で足す）。
// 小数や modint を集計するときは PrefixSum<double> のように明示してもよい。build() の後に add しない。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 一次元累積和
template <typename T = long long>
struct PrefixSum {
  std::vector<T> data;

  PrefixSum() : data(1, T()) {}
  /// 列 v から作る。O(n)
  template <typename U>
  explicit PrefixSum(const std::vector<U>& v) : data(v.size() + 1, T()) {
    for (std::size_t i = 0; i < v.size(); i++) data[i + 1] = data[i] + static_cast<T>(v[i]);
  }
  int size() const { return static_cast<int>(data.size()) - 1; }
  /// v[l] + … + v[r−1] を返す。O(1)
  T sum(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    return data[static_cast<std::size_t>(r)] - data[static_cast<std::size_t>(l)];
  }
};

/// 二次元累積和
template <typename T = long long>
struct PrefixSum2D {
  int h = 0, w = 0;
  std::vector<std::vector<T>> data;

  /// 行列 m から作る。O(HW)
  template <typename U>
  explicit PrefixSum2D(const std::vector<std::vector<U>>& m)
      : h(static_cast<int>(m.size())), w(m.empty() ? 0 : static_cast<int>(m[0].size())) {
    data.assign(static_cast<std::size_t>(h) + 1, std::vector<T>(static_cast<std::size_t>(w) + 1, T()));
    for (std::size_t i = 0; i < m.size(); i++) {
      assert(static_cast<int>(m[i].size()) == w);
      for (std::size_t j = 0; j < m[i].size(); j++) {
        data[i + 1][j + 1] = data[i][j + 1] + data[i + 1][j] - data[i][j] + static_cast<T>(m[i][j]);
      }
    }
  }
  /// [r0, r1) × [c0, c1) の和を返す。O(1)
  T sum(int r0, int c0, int r1, int c1) const {
    assert(0 <= r0 && r0 <= r1 && r1 <= h);
    assert(0 <= c0 && c0 <= c1 && c1 <= w);
    auto at = [&](int r, int c) { return data[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]; };
    return at(r1, c1) - at(r0, c1) - at(r1, c0) + at(r0, c0);
  }
};

/// 一次元いもす法（区間加算をまとめて反映）
template <typename T = long long>
struct Imos {
  std::vector<T> diff;
  bool built = false;

  /// 長さ n で作る。O(n)
  explicit Imos(int n = 0) : diff(static_cast<std::size_t>(n) + 1, T()) { assert(0 <= n); }
  int size() const { return static_cast<int>(diff.size()) - 1; }
  /// [l, r) に x を加える。O(1)
  void add(int l, int r, T x) {
    assert(!built);
    assert(0 <= l && l <= r && r <= size());
    diff[static_cast<std::size_t>(l)] += x;
    diff[static_cast<std::size_t>(r)] -= x;
  }
  /// 各位置の値を返す（以後 add しない）。O(n)
  std::vector<T> build() {
    built = true;
    std::vector<T> res(static_cast<std::size_t>(size()));
    T cur = T();
    for (std::size_t i = 0; i < res.size(); i++) res[i] = cur += diff[i];
    return res;
  }
};

/// 二次元いもす法
template <typename T = long long>
struct Imos2D {
  int h, w;
  std::vector<std::vector<T>> diff;
  bool built = false;

  /// h × w で作る。O(HW)
  Imos2D(int h_, int w_)
      : h(h_), w(w_), diff(static_cast<std::size_t>(h_) + 1, std::vector<T>(static_cast<std::size_t>(w_) + 1, T())) {
    assert(0 <= h && 0 <= w);
  }
  /// [r0, r1) × [c0, c1) に x を加える。O(1)
  void add(int r0, int c0, int r1, int c1, T x) {
    assert(!built);
    assert(0 <= r0 && r0 <= r1 && r1 <= h);
    assert(0 <= c0 && c0 <= c1 && c1 <= w);
    auto R0 = static_cast<std::size_t>(r0), R1 = static_cast<std::size_t>(r1);
    auto C0 = static_cast<std::size_t>(c0), C1 = static_cast<std::size_t>(c1);
    diff[R0][C0] += x;
    diff[R0][C1] -= x;
    diff[R1][C0] -= x;
    diff[R1][C1] += x;
  }
  /// 各マスの値を返す。O(HW)
  std::vector<std::vector<T>> build() {
    built = true;
    for (auto& row : diff)
      for (std::size_t j = 1; j < row.size(); j++) row[j] += row[j - 1];
    for (std::size_t i = 1; i < diff.size(); i++)
      for (std::size_t j = 0; j < diff[i].size(); j++) diff[i][j] += diff[i - 1][j];
    std::vector<std::vector<T>> res(static_cast<std::size_t>(h));
    for (std::size_t i = 0; i < res.size(); i++) res[i].assign(diff[i].begin(), diff[i].begin() + w);
    return res;
  }
};

/// 三次元累積和
template <typename T = long long>
struct PrefixSum3D {
  int X = 0, Y = 0, Z = 0;
  std::vector<T> data;  // (X+1)(Y+1)(Z+1)
  std::size_t id(int x, int y, int z) const {
    return (static_cast<std::size_t>(x) * static_cast<std::size_t>(Y + 1) + static_cast<std::size_t>(y)) * static_cast<std::size_t>(Z + 1) +
           static_cast<std::size_t>(z);
  }
  /// 三次元配列 a から作る。O(XYZ)
  template <typename U>
  explicit PrefixSum3D(const std::vector<std::vector<std::vector<U>>>& a) {
    X = static_cast<int>(a.size());
    Y = X ? static_cast<int>(a[0].size()) : 0;
    Z = Y ? static_cast<int>(a[0][0].size()) : 0;
    data.assign(static_cast<std::size_t>(X + 1) * static_cast<std::size_t>(Y + 1) * static_cast<std::size_t>(Z + 1), T());
    for (int x = 0; x < X; x++) {
      assert(static_cast<int>(a[static_cast<std::size_t>(x)].size()) == Y);
      for (int y = 0; y < Y; y++) {
        assert(static_cast<int>(a[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)].size()) == Z);
        for (int z = 0; z < Z; z++) {
          data[id(x + 1, y + 1, z + 1)] = static_cast<T>(a[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)][static_cast<std::size_t>(z)]) +
                                          data[id(x, y + 1, z + 1)] + data[id(x + 1, y, z + 1)] + data[id(x + 1, y + 1, z)] -
                                          data[id(x, y, z + 1)] - data[id(x, y + 1, z)] - data[id(x + 1, y, z)] + data[id(x, y, z)];
        }
      }
    }
  }
  /// 直方体 [x0, x1) × [y0, y1) × [z0, z1) の和を返す。O(1)
  T sum(int x0, int y0, int z0, int x1, int y1, int z1) const {
    assert(0 <= x0 && x0 <= x1 && x1 <= X && 0 <= y0 && y0 <= y1 && y1 <= Y && 0 <= z0 && z0 <= z1 && z1 <= Z);
    return data[id(x1, y1, z1)] - data[id(x0, y1, z1)] - data[id(x1, y0, z1)] - data[id(x1, y1, z0)] + data[id(x0, y0, z1)] +
           data[id(x0, y1, z0)] + data[id(x1, y0, z0)] - data[id(x0, y0, z0)];
  }
};

/// 斜め方向の累積和
template <typename T = long long>
struct DiagonalSum {
  int h = 0, w = 0;
  // dn[r][c] = m[r-1][c-1] + dn[r-1][c-1]（左上方向の累積）、an[r][c] = m[r-1][c] + an[r-1][c+1]（右上方向の累積）
  std::vector<std::vector<T>> dn, an;
  /// 行列 m から作る。O(HW)
  template <typename U>
  explicit DiagonalSum(const std::vector<std::vector<U>>& m)
      : h(static_cast<int>(m.size())), w(m.empty() ? 0 : static_cast<int>(m[0].size())) {
    const std::size_t H = static_cast<std::size_t>(h), W = static_cast<std::size_t>(w);
    dn.assign(H + 1, std::vector<T>(W + 1, T()));
    an.assign(H + 1, std::vector<T>(W + 1, T()));
    for (std::size_t r = 0; r < H; r++) {
      assert(m[r].size() == W);
      for (std::size_t c = 0; c < W; c++) {
        dn[r + 1][c + 1] = dn[r][c] + static_cast<T>(m[r][c]);
        an[r + 1][c] = an[r][c + 1] + static_cast<T>(m[r][c]);
      }
    }
  }
  /// (r, c) から右下へ k 個の和を返す。O(1)
  T down(int r, int c, int k) const {
    assert(k >= 0 && 0 <= r && 0 <= c && r + k <= h && c + k <= w);
    return dn[static_cast<std::size_t>(r + k)][static_cast<std::size_t>(c + k)] - dn[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
  }
  /// (r, c) から左下へ k 個の和を返す。O(1)
  T anti(int r, int c, int k) const {
    assert(k >= 0 && 0 <= r && r + k <= h && c < w && c - k >= -1);
    if (k == 0) return T();
    return an[static_cast<std::size_t>(r + k)][static_cast<std::size_t>(c - k + 1)] - an[static_cast<std::size_t>(r)][static_cast<std::size_t>(c + 1)];
  }
};

/// 円環上の区間和
template <typename T = long long>
struct CircularSum {
  PrefixSum<T> ps;
  /// 列 v から作る。O(n)
  template <typename U>
  explicit CircularSum(const std::vector<U>& v) : ps(v) {}
  /// start から円環で len 個の和を返す（何周してもよい）。O(1)
  T sum(int start, long long len) const {
    const int n = ps.size();
    assert(n > 0 && 0 <= start && start < n && len >= 0);
    T res = ps.sum(0, n) * static_cast<T>(len / n);
    int rest = static_cast<int>(len % n);
    if (start + rest <= n) return res + ps.sum(start, start + rest);
    return res + ps.sum(start, n) + ps.sum(0, start + rest - n);
  }
};

/// 等差数列の区間加算をまとめて反映する
template <typename T = long long>
struct ArithmeticImos {
  std::vector<T> d1, d2;  // 2 階差分
  bool built = false;
  /// 長さ n で作る。O(n)
  explicit ArithmeticImos(int n = 0) : d1(static_cast<std::size_t>(n) + 2, T()), d2(static_cast<std::size_t>(n) + 2, T()) { assert(0 <= n); }
  int size() const { return static_cast<int>(d1.size()) - 2; }
  /// i ∈ [l, r) に a + d(i − l) を加える。O(1)
  void add(int l, int r, T a, T d) {
    assert(!built && 0 <= l && l <= r && r <= size());
    if (l == r) return;
    auto L = static_cast<std::size_t>(l), Rr = static_cast<std::size_t>(r);
    // 値の差分 d1 と、公差の差分 d2
    d1[L] += a;
    d1[Rr] -= a + d * static_cast<T>(r - l - 1);
    d2[L + 1] += d;
    d2[Rr] -= d;
  }
  /// 各位置の値を返す。O(n)
  std::vector<T> build() {
    built = true;
    const std::size_t n = static_cast<std::size_t>(size());
    std::vector<T> res(n);
    T slope = T(), diff = T();
    for (std::size_t i = 0; i < n; i++) {
      slope += d2[i];
      diff += d1[i] + slope;
      res[i] = diff;
    }
    return res;
  }
};

/// 座標圧縮付きの長方形加算
template <typename X = long long, typename T = long long>
struct RectangleAdd {
  struct Rect {
    X x0, y0, x1, y1;
    T w;
  };
  std::vector<Rect> rects;
  /// [x0, x1) × [y0, y1) に w を加える。O(1)
  void add(X x0, X y0, X x1, X y1, T w) {
    assert(!(x1 < x0) && !(y1 < y0));
    rects.push_back({x0, y0, x1, y1, w});
  }
  /// build の結果（圧縮座標 xs・ys と各セルの値 cell）
  struct Result {
    std::vector<X> xs, ys;
    std::vector<std::vector<T>> cell;  // (|xs|-1)×(|ys|-1)
  };
  /// 圧縮して各セルの値を求める。O(q log q + 圧縮後の面積)
  Result build() const {
    Result res;
    for (auto& r : rects) res.xs.push_back(r.x0), res.xs.push_back(r.x1), res.ys.push_back(r.y0), res.ys.push_back(r.y1);
    for (auto* v : {&res.xs, &res.ys}) {
      std::sort(v->begin(), v->end());
      v->erase(std::unique(v->begin(), v->end()), v->end());
    }
    const int nx = static_cast<int>(res.xs.size()), ny = static_cast<int>(res.ys.size());
    Imos2D<T> im(std::max(nx - 1, 0), std::max(ny - 1, 0));
    auto ix = [&](const std::vector<X>& v, X x) { return static_cast<int>(std::lower_bound(v.begin(), v.end(), x) - v.begin()); };
    for (auto& r : rects) im.add(ix(res.xs, r.x0), ix(res.ys, r.y0), ix(res.xs, r.x1), ix(res.ys, r.y1), r.w);
    res.cell = im.build();
    return res;
  }
};

// 型を省略したときの推論：整数の列は 64 bit で集計する（vector<int> → long long）
template <typename U>
PrefixSum(const std::vector<U>&) -> PrefixSum<default_sum_t<U>>;
template <typename U>
PrefixSum2D(const std::vector<std::vector<U>>&) -> PrefixSum2D<default_sum_t<U>>;
template <typename U>
PrefixSum3D(const std::vector<std::vector<std::vector<U>>>&) -> PrefixSum3D<default_sum_t<U>>;
template <typename U>
DiagonalSum(const std::vector<std::vector<U>>&) -> DiagonalSum<default_sum_t<U>>;
template <typename U>
CircularSum(const std::vector<U>&) -> CircularSum<default_sum_t<U>>;

}  // namespace amentorimaru
// END cpp/include/array/prefix_sum.hpp
