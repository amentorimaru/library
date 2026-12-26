#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/geometry/geometry.hpp

// GEO-01 整数点と実数点 / GEO-02 内積・外積・向き判定 / GEO-03 偏角ソート / GEO-04 回転・射影・反射
// GEO-05 直線と線分の交差判定 / GEO-06 交点と重複区間 / GEO-07 点・直線・線分の距離 / GEO-08 多角形の面積
// GEO-09 点の内外判定 / GEO-10 凸包 / GEO-11 凸多角形内外判定 / GEO-12 回転キャリパーによる直径
// GEO-13 最近点対 / GEO-14 格子点数（Pick の定理）
// 座標型 T は long long（厳密）か double（誤差 geo_eps = 1e-9 で比較）。整数で外積を取るときは座標の 2 乗が
// T に収まること（|座標| <= 1e9 なら long long で可）。直線・線分は 2 点 (a, b) で表す。
//
// - Point2<T> p{x, y}（grid.hpp の Point と区別）  + - と スカラー * /。
//   ==（実数は各座標の差が geo_eps 以内。幾何判定用で推移的ではない）、<（x, y の厳密な辞書順。整列用）。dot(a, b)、cross(a, b)、norm2(a)、abs(a)（double）
// - sgn(x)  -1 / 0 / 1（浮動小数点は geo_eps で 0 判定）
// - orientation(a, b, c)  a→b→c が左折 1、右折 -1、一直線 0
//   ccw(a, b, c)  AOJ 流：左 1、右 -1、c が a の手前 2（ONLINE_BACK）、b の先 -2（ONLINE_FRONT）、線分上 0
// - arg_sort(ps)  atan2 の昇順（(-π, π]、原点は偏角 0 扱い）に並べた添字。同じ偏角は元の順。O(n log n)
//   整数は外積で厳密に、実数は atan2 の値で比べる（誤差で同じ向きとみなす併合はしない）
// - rotate(p, θ)、projection(p, a, b)（直線 ab への垂線の足）、reflection(p, a, b)。double を返す
// - segments_intersect(a, b, c, d, inclusive = true)  線分 ab と cd が交わるか（inclusive = false なら端点や
//   重なりでの接触を除いた真の交差のみ）。lines_parallel(a, b, c, d)
// - line_intersection(a, b, c, d)  直線どうしの交点（平行なら std::nullopt）
//   segment_intersection(a, b, c, d)  {kind, p, q}。kind 0 は空、1 は一点 p、2 は重複線分 [p, q]
// - dist_point_line(p, a, b)、dist_point_segment(p, a, b)、dist_segment_segment(a, b, c, d)。double
// - polygon_area2(poly)  符号付き面積の 2 倍（反時計回りで正）。polygon_area は絶対値 / 2。O(n)
// - point_in_polygon(poly, p)  内部 2、境界 1、外部 0。O(n)
// - convex_hull(ps, keep_collinear = false)  反時計回りの凸包（最も左下から）。厳密な辞書順で整列し、
//   隣り合う点が == で一致すれば 1 点にまとめる。O(n log n)
// - point_in_convex(hull, p)  反時計回り凸多角形（3 頂点以上、一直線でない）で内部 2・境界 1・外部 0。O(log n)、前処理なし。
//   連続する辺が同一直線上にあってもよい（convex_hull(ps, true) の出力、辺の途中の頂点から始まる列も可）
// - convex_diameter(hull)  {距離の 2 乗, i, j}（i, j は hull の添字）。同一直線上の頂点や、全点一直線の列でもよい。O(n)
// - closest_pair(ps)  {距離の 2 乗, i, j}（2 点以上、i != j）。分割統治で O(n log n)。座標が完全に一致する 2 点を
//   見つけた時点で打ち切るので、同一点が多数あっても O(n log n)（実数の近似一致は距離 0 にしない）
// - lattice_points(poly)  整数座標の単純多角形の {内部の格子点数, 境界の格子点数}。O(n log C)
// 型の既定: Point2<T> の T を省略すると long long。Point2 p{50000, 0} は C++17・C++20 とも Point2<long long>、
// Point2 p{0.5, 1} は PointD（std::common_type で決めた共通型に default_sum_t をかける（整数だけなら long long、double を含めば double、float だけなら float、long double を含めば long double））。

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 実数の比較に使う誤差
constexpr double geo_eps = 1e-9;

/// 符号 −1 / 0 / 1 を返す（浮動小数点は geo_eps で 0 判定）。O(1)
template <typename T>
int sgn(T x) {
  if constexpr (std::is_floating_point_v<T>) return x < -geo_eps ? -1 : x > geo_eps ? 1 : 0;
  else return x < 0 ? -1 : x > 0 ? 1 : 0;
}

/// 平面の点・ベクトル（整数は厳密、浮動小数点は誤差つき比較）
template <typename T = long long>
struct Point2 {
  T x = T(), y = T();
  /// ベクトルの和・差・スカラー倍 + − * / と複合代入。O(1)
  Point2 operator+(const Point2& o) const { return {x + o.x, y + o.y}; }
  Point2 operator-(const Point2& o) const { return {x - o.x, y - o.y}; }
  Point2 operator-() const { return {-x, -y}; }
  Point2 operator*(T k) const { return {x * k, y * k}; }
  Point2 operator/(T k) const { return {x / k, y / k}; }
  Point2& operator+=(const Point2& o) { return *this = *this + o; }
  Point2& operator-=(const Point2& o) { return *this = *this - o; }
  /// 等しいか（浮動小数点は各座標の差が geo_eps 以内）。O(1)
  bool operator==(const Point2& o) const { return sgn(x - o.x) == 0 && sgn(y - o.y) == 0; }
  bool operator!=(const Point2& o) const { return !(*this == o); }
  // 整列用の厳密な辞書順（誤差を許さない。有限座標なら厳密弱順序）。誤差込みの一致は == か approx_same
  /// (x, y) の厳密な辞書順。O(1)
  bool operator<(const Point2& o) const { return x < o.x || (!(o.x < x) && y < o.y); }
};
// 初期値からの推論（C++17・C++20 共通）。int だけなら long long、double を含めば double。明示した Point2<int> はそのまま。
// 同じ型の 2 引数版は C++20 の集成体推論の候補 Point2(T, T) と同程度に特殊化されているので、こちらが優先される
template <typename U>
Point2(U, U) -> Point2<default_coord_t<U>>;
template <typename U, typename V>
Point2(U, V) -> Point2<default_coord_t<U, V>>;
/// 浮動小数点の点
using PointD = Point2<double>;

/// 内積を返す。O(1)
template <typename T>
T dot(const Point2<T>& a, const Point2<T>& b) {
  return a.x * b.x + a.y * b.y;
}
/// 外積を返す。O(1)
template <typename T>
T cross(const Point2<T>& a, const Point2<T>& b) {
  return a.x * b.y - a.y * b.x;
}
/// 長さの 2 乗を返す。O(1)
template <typename T>
T norm2(const Point2<T>& a) {
  return dot(a, a);
}
/// 長さを返す。O(1)
template <typename T>
double abs(const Point2<T>& a) {
  return std::sqrt(static_cast<double>(norm2(a)));
}
/// PointD に変換する。O(1)
template <typename T>
PointD to_double(const Point2<T>& p) {
  return {static_cast<double>(p.x), static_cast<double>(p.y)};
}

/// a → b → c が左折 1、右折 −1、一直線 0。O(1)
template <typename T>
int orientation(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c) {
  return sgn(cross(b - a, c - a));
}
/// AOJ 流の向き（左 1、右 −1、a の手前 2、b の先 −2、線分上 0）。O(1)
template <typename T>
int ccw(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c) {
  Point2<T> u = b - a, v = c - a;
  int o = sgn(cross(u, v));
  if (o) return o;
  if (sgn(dot(u, v)) < 0) return 2;
  if (sgn(norm2(u) - norm2(v)) < 0) return -2;
  return 0;
}

/// 偏角の昇順に並べた添字を返す。O(n log n)
template <typename T>
std::vector<int> arg_sort(const std::vector<Point2<T>>& ps) {
  std::vector<int> idx(ps.size());
  std::iota(idx.begin(), idx.end(), 0);
  if constexpr (std::is_floating_point_v<T>) {
    // 実数は偏角そのものを鍵にする（誤差付きの外積比較は推移的でないため使わない）。-0.0 は +0 と同じ扱い
    std::vector<double> key(ps.size());
    for (std::size_t i = 0; i < ps.size(); i++) {
      const double x = static_cast<double>(ps[i].x) + 0.0, y = static_cast<double>(ps[i].y) + 0.0;
      key[i] = (x == 0 && y == 0) ? 0.0 : std::atan2(y, x);
    }
    std::stable_sort(idx.begin(), idx.end(), [&](int i, int j) { return key[static_cast<std::size_t>(i)] < key[static_cast<std::size_t>(j)]; });
    return idx;
  }
  // 整数は厳密な符号で半平面に分けて外積で比べる
  auto group = [](const Point2<T>& p) {
    if (p.y < 0) return 0;
    if (p.y == 0 && p.x >= 0) return 1;
    if (p.y > 0) return 2;
    return 3;
  };
  std::stable_sort(idx.begin(), idx.end(), [&](int i, int j) {
    const auto& a = ps[static_cast<std::size_t>(i)];
    const auto& b = ps[static_cast<std::size_t>(j)];
    int ga = group(a), gb = group(b);
    if (ga != gb) return ga < gb;
    if (ga == 1 || ga == 3) return false;
    return sgn(cross(a, b)) > 0;
  });
  return idx;
}

/// 原点中心に theta 回転した点を返す。O(1)
template <typename T>
PointD rotate(const Point2<T>& p, double theta) {
  double c = std::cos(theta), s = std::sin(theta);
  double x = static_cast<double>(p.x), y = static_cast<double>(p.y);
  return {x * c - y * s, x * s + y * c};
}
/// 直線 ab への垂線の足を返す。O(1)
template <typename T>
PointD projection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b) {
  PointD A = to_double(a), d = to_double(b) - A, q = to_double(p) - A;
  double t = dot(q, d) / norm2(d);
  return A + d * t;
}
/// 直線 ab に関する鏡像を返す。O(1)
template <typename T>
PointD reflection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b) {
  PointD h = projection(p, a, b);
  return h * 2.0 - to_double(p);
}

/// 直線 ab と cd が平行か。O(1)
template <typename T>
bool lines_parallel(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d) {
  return sgn(cross(b - a, d - c)) == 0;
}

/// 線分 ab と cd が交わるか（inclusive = false で接触を除く）。O(1)
template <typename T>
bool segments_intersect(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d, bool inclusive = true) {
  if (inclusive) return ccw(a, b, c) * ccw(a, b, d) <= 0 && ccw(c, d, a) * ccw(c, d, b) <= 0;
  return orientation(a, b, c) * orientation(a, b, d) < 0 && orientation(c, d, a) * orientation(c, d, b) < 0;
}

/// 直線どうしの交点を返す（平行なら nullopt）。O(1)
template <typename T>
std::optional<PointD> line_intersection(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d) {
  PointD A = to_double(a), B = to_double(b), C = to_double(c), D = to_double(d);
  double den = cross(B - A, D - C);
  if (sgn(den) == 0) return std::nullopt;
  double t = cross(C - A, D - C) / den;
  return A + (B - A) * t;
}

/// 線分の交差（kind 0 は空、1 は一点 p、2 は重複線分 [p, q]）
struct SegmentIntersection {
  int kind = 0;  // 0 空、1 一点、2 重複線分
  PointD p, q;
};
/// 線分どうしの交点または重なりを返す。O(1)
template <typename T>
SegmentIntersection segment_intersection(Point2<T> a, Point2<T> b, Point2<T> c, Point2<T> d) {
  SegmentIntersection res;
  if (!segments_intersect(a, b, c, d, true)) return res;
  if (!lines_parallel(a, b, c, d)) {
    res.kind = 1;
    res.p = res.q = *line_intersection(a, b, c, d);
    return res;
  }
  // 同一直線上：区間の共通部分
  if (b < a) std::swap(a, b);
  if (d < c) std::swap(c, d);
  Point2<T> lo = a < c ? c : a, hi = b < d ? b : d;
  res.p = to_double(lo), res.q = to_double(hi);
  res.kind = lo == hi ? 1 : 2;
  return res;
}

/// 点と直線の距離を返す。O(1)
template <typename T>
double dist_point_line(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b) {
  return std::abs(static_cast<double>(cross(b - a, p - a))) / abs(b - a);
}
/// 点と線分の距離を返す。O(1)
template <typename T>
double dist_point_segment(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b) {
  if (a == b) return abs(p - a);
  if (sgn(dot(b - a, p - a)) < 0) return abs(p - a);
  if (sgn(dot(a - b, p - b)) < 0) return abs(p - b);
  return dist_point_line(p, a, b);
}
/// 線分どうしの距離を返す。O(1)
template <typename T>
double dist_segment_segment(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d) {
  if (segments_intersect(a, b, c, d, true)) return 0.0;
  return std::min({dist_point_segment(a, c, d), dist_point_segment(b, c, d), dist_point_segment(c, a, b), dist_point_segment(d, a, b)});
}

/// 符号付き面積の 2 倍を返す（反時計回りで正）。O(n)
template <typename T>
T polygon_area2(const std::vector<Point2<T>>& poly) {
  T s = T();
  const std::size_t n = poly.size();
  for (std::size_t i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
  return s;
}
/// 面積を返す。O(n)
template <typename T>
double polygon_area(const std::vector<Point2<T>>& poly) {
  return std::abs(static_cast<double>(polygon_area2(poly))) / 2;
}

/// 多角形に対して内部 2・境界 1・外部 0 を返す。O(n)
template <typename T>
int point_in_polygon(const std::vector<Point2<T>>& poly, const Point2<T>& p) {
  const std::size_t n = poly.size();
  bool in = false;
  for (std::size_t i = 0; i < n; i++) {
    Point2<T> a = poly[i] - p, b = poly[(i + 1) % n] - p;
    if (sgn(cross(a, b)) == 0 && sgn(dot(a, b)) <= 0) return 1;
    if (a.y > b.y) std::swap(a, b);
    if (sgn(a.y) <= 0 && sgn(b.y) > 0 && sgn(cross(a, b)) > 0) in = !in;
  }
  return in ? 2 : 0;
}

/// 反時計回りの凸包を返す（keep_collinear で辺上の点を残す）。O(n log n)
template <typename T>
std::vector<Point2<T>> convex_hull(std::vector<Point2<T>> ps, bool keep_collinear = false) {
  std::sort(ps.begin(), ps.end());  // 厳密な辞書順
  {
    // 重複除去：隣り合う点が誤差込みで一致すれば先の点を残す（同値関係を仮定しない手書きの走査）
    std::size_t w = 0;
    for (std::size_t i = 0; i < ps.size(); i++)
      if (w == 0 || !(ps[i] == ps[w - 1])) ps[w++] = ps[i];
    ps.resize(w);
  }
  const std::size_t n = ps.size();
  if (n <= 2) return ps;
  std::vector<Point2<T>> h(2 * n);
  std::size_t k = 0;
  auto bad = [&](const Point2<T>& a, const Point2<T>& b, const Point2<T>& c) {
    int o = orientation(a, b, c);
    return keep_collinear ? o < 0 : o <= 0;
  };
  for (std::size_t i = 0; i < n; i++) {
    while (k >= 2 && bad(h[k - 2], h[k - 1], ps[i])) k--;
    h[k++] = ps[i];
  }
  for (std::size_t i = n - 1, t = k + 1; i-- > 0;) {
    while (k >= t && bad(h[k - 2], h[k - 1], ps[i])) k--;
    h[k++] = ps[i];
  }
  h.resize(k - 1);
  if (keep_collinear && h.size() == 2 * n - 2) {
    // 全点が一直線上：往復の重複を除く
    std::vector<Point2<T>> line(ps.begin(), ps.end());
    return line;
  }
  return h;
}

/// 凸多角形に対して内部 2・境界 1・外部 0 を返す。O(log n)
template <typename T>
int point_in_convex(const std::vector<Point2<T>>& h, const Point2<T>& p) {
  const std::size_t n = h.size();
  assert(n >= 3);
  // 連続する辺が同一直線上にあってもよい（convex_hull(ps, true) の出力や、辺の途中から始まる列）。
  // p が線分 ab 上か（a, b, p は一直線上と分かっているとき）
  auto on_seg = [&](const Point2<T>& a, const Point2<T>& b) { return sgn(dot(a - p, b - p)) <= 0; };
  const int o1 = orientation(h[0], h[1], p), o2 = orientation(h[0], h[n - 1], p);
  if (o1 < 0 || o2 > 0) return 0;
  if (o1 == 0 || o2 == 0) {
    // h[0] から h[1] 方向の頂点列（h[1..f] は h[0], h[1] と一直線上）と、h[n-1] 方向の列（h[g..n-1]）を二分探索で求め、
    // p がそのどちらかの線分 h[0]h[f]、h[0]h[g] 上なら境界、そうでなければ外部
    // h[0] が辺の途中にあると両側の列が同じ直線に乗るので、向き（内積の符号）も見て単調な条件にする
    auto fwd = [&](std::size_t i) { return orientation(h[0], h[1], h[i]) == 0 && sgn(dot(h[1] - h[0], h[i] - h[0])) > 0; };
    auto bwd = [&](std::size_t i) { return orientation(h[0], h[n - 1], h[i]) == 0 && sgn(dot(h[n - 1] - h[0], h[i] - h[0])) > 0; };
    std::size_t lo = 1, hi = n;  // fwd(i) となる最大の i（fwd は i = 1..f で真、その後は偽）
    while (hi - lo > 1) {
      std::size_t m = (lo + hi) / 2;
      if (fwd(m)) lo = m;
      else hi = m;
    }
    const std::size_t f = lo;
    lo = 0, hi = n - 1;  // bwd(i) となる最小の i（bwd は i = g..n-1 で真、それより前は偽）
    while (hi - lo > 1) {
      std::size_t m = (lo + hi) / 2;
      if (bwd(m)) hi = m;
      else lo = m;
    }
    const std::size_t g = hi;
    if (o1 == 0 && on_seg(h[0], h[f])) return 1;
    if (o2 == 0 && on_seg(h[0], h[g])) return 1;
    return 0;
  }
  // h[0] から見て p が入る扇形 [h[i], h[i+1]] を二分探索（p は h[0] を通る 2 本の境界線上にない）
  std::size_t lo = 1, hi = n - 1;
  while (hi - lo > 1) {
    std::size_t m = (lo + hi) / 2;
    if (orientation(h[0], h[m], p) >= 0) lo = m;
    else hi = m;
  }
  const int o = orientation(h[lo], h[lo + 1], p);
  if (o < 0) return 0;
  if (o == 0) return 1;
  return 2;
}

/// 凸多角形の直径 {距離の 2 乗, i, j} を返す。O(n)
template <typename T>
std::tuple<T, int, int> convex_diameter(const std::vector<Point2<T>>& h0) {
  const std::size_t n0 = h0.size();
  if (n0 == 1) return {T(), 0, 0};
  if (n0 == 2) return {norm2(h0[1] - h0[0]), 0, 1};
  // 同一直線上で前後の頂点の間にある頂点を除いた多角形で回転キャリパーを行い、添字は元の列に戻す。
  // 一直線上の点列（convex_hull(ps, true) が全点一直線のときに返す整列済みの列）も両端の 2 点になる
  std::vector<int> id;
  for (std::size_t i = 0; i < n0; i++) {
    const auto& a = h0[(i + n0 - 1) % n0];
    const auto& b = h0[i];
    const auto& c = h0[(i + 1) % n0];
    if (orientation(a, b, c) == 0 && sgn(dot(a - b, c - b)) < 0) continue;
    id.push_back(static_cast<int>(i));
  }
  if (id.size() <= 2) {
    // 全点が一直線上：両端は除かれずに残る（残りが 1 点以下になるのは重複のある入力だけなので全探索に任せる）
    if (id.size() == 2) return {norm2(h0[static_cast<std::size_t>(id[1])] - h0[static_cast<std::size_t>(id[0])]), id[0], id[1]};
    T best = T();
    int bi = 0, bj = 0;
    for (std::size_t i = 0; i < n0; i++)
      for (std::size_t j = i + 1; j < n0; j++)
        if (best < norm2(h0[i] - h0[j])) best = norm2(h0[i] - h0[j]), bi = static_cast<int>(i), bj = static_cast<int>(j);
    return {best, bi, bj};
  }
  std::vector<Point2<T>> h;
  for (int i : id) h.push_back(h0[static_cast<std::size_t>(i)]);
  const std::size_t n = h.size();
  T best = T();
  int bi = 0, bj = 0;
  std::size_t j = 1;
  for (std::size_t i = 0; i < n; i++) {
    const Point2<T> e = h[(i + 1) % n] - h[i];
    while (sgn(cross(e, h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
    for (std::size_t k : {i, (i + 1) % n}) {
      T d = norm2(h[j] - h[k]);
      if (best < d) best = d, bi = id[k], bj = id[j];
    }
  }
  return {best, bi, bj};
}

/// 最近点対 {距離の 2 乗, i, j} を返す。O(n log n)
template <typename T>
std::tuple<T, int, int> closest_pair(const std::vector<Point2<T>>& ps) {
  const std::size_t n = ps.size();
  assert(n >= 2);
  std::vector<int> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  std::sort(idx.begin(), idx.end(), [&](int a, int b) { return ps[static_cast<std::size_t>(a)] < ps[static_cast<std::size_t>(b)]; });
  T best = norm2(ps[static_cast<std::size_t>(idx[0])] - ps[static_cast<std::size_t>(idx[1])]);
  int bi = idx[0], bj = idx[1];
  // 距離 0（座標が完全に一致する 2 点）が見つかればそれ以上は縮まないので打ち切る。
  // 同一点が多数あっても O(n log n)。実数でも誤差込みの一致ではなく厳密に 0 のときだけ
  if (best == T()) return {best, bi, bj};
  bool found_zero = false;
  std::vector<int> tmp(n);
  auto P = [&](int i) -> const Point2<T>& { return ps[static_cast<std::size_t>(i)]; };
  auto sq = [](T v) { return v * v; };
  auto rec = [&](auto&& self, std::size_t l, std::size_t r) -> void {
    if (r - l <= 1 || found_zero) return;
    std::size_t m = (l + r) / 2;
    T mx = P(idx[m]).x;
    self(self, l, m);
    self(self, m, r);
    if (found_zero) return;
    std::merge(idx.begin() + static_cast<long>(l), idx.begin() + static_cast<long>(m), idx.begin() + static_cast<long>(m), idx.begin() + static_cast<long>(r),
               tmp.begin() + static_cast<long>(l), [&](int a, int b) { return P(a).y < P(b).y; });
    std::copy(tmp.begin() + static_cast<long>(l), tmp.begin() + static_cast<long>(r), idx.begin() + static_cast<long>(l));
    std::vector<int> strip;
    for (std::size_t i = l; i < r; i++) {
      const auto& p = P(idx[i]);
      if (!(best < sq(p.x - mx))) {
        for (std::size_t k = strip.size(); k-- > 0;) {
          const auto& q = P(strip[k]);
          if (best < sq(p.y - q.y)) break;
          T d = norm2(p - q);
          if (d < best) best = d, bi = strip[k], bj = idx[i];
          if (best == T()) {
            found_zero = true;
            return;
          }
        }
        strip.push_back(idx[i]);
      }
    }
  };
  rec(rec, 0, n);
  return {best, bi, bj};
}

/// 整数座標の多角形の {内部の格子点数, 境界の格子点数} を返す。O(n log C)
inline std::pair<long long, long long> lattice_points(const std::vector<Point2<long long>>& poly) {
  const std::size_t n = poly.size();
  long long b = 0;
  for (std::size_t i = 0; i < n; i++) {
    Point2<long long> d = poly[(i + 1) % n] - poly[i];
    b += std::gcd(d.x < 0 ? -d.x : d.x, d.y < 0 ? -d.y : d.y);
  }
  long long a2 = polygon_area2(poly);
  if (a2 < 0) a2 = -a2;
  return {(a2 - b + 2) / 2, b};
}

}  // namespace amentorimaru

// END cpp/include/geometry/geometry.hpp
