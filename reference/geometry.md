# 幾何（`geometry/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## geometry/circle.hpp

CIRCLE-01 円の位置関係 / CIRCLE-02 円と直線・円同士の交点 / CIRCLE-03 接線と共通接線 / CIRCLE-04 外心・内心・垂心

```cpp
#include "geometry/circle.hpp"
```

- **Circle**　`struct Circle`<br>円（中心 c、半径 r）
- `int circle_relation(const Circle& a, const Circle& b)`<br>2 円の位置関係（4 離れる、3 外接、2 交わる、1 内接、0 含む、−1 一致）を返す。O(1)
- `std::vector<PointD> circle_line_intersection(const Circle& c, const PointD& a, const PointD& b)`<br>円と直線 ab の交点（0〜2 個）を返す。O(1)
- `std::optional<std::vector<PointD>> circle_circle_intersection(const Circle& a, const Circle& b)`<br>2 円の交点を返す（同じ円なら nullopt）。O(1)
- `std::vector<PointD> tangent_points(const Circle& c, const PointD& p)`<br>p から引いた接線の接点を返す。O(1)
- `std::optional<std::vector<std::pair<PointD, PointD>>> common_tangents(const Circle& a, const Circle& b)`<br>2 円の共通接線を返す（同じ円なら nullopt）。O(1)
- `PointD circumcenter(const PointD& a, const PointD& b, const PointD& c)`<br>外心を返す。O(1)
- `Circle circumcircle(const PointD& a, const PointD& b, const PointD& c)`<br>外接円を返す。O(1)
- `PointD incenter(const PointD& a, const PointD& b, const PointD& c)`<br>内心を返す。O(1)
- `Circle incircle(const PointD& a, const PointD& b, const PointD& c)`<br>内接円を返す。O(1)
- `PointD orthocenter(const PointD& a, const PointD& b, const PointD& c)`<br>垂心を返す。O(1)
- `Circle min_enclosing_circle(std::vector<PointD> ps)`<br>最小包含円を返す。期待 O(n)
- `double circle_intersection_area(const Circle& a, const Circle& b)`<br>2 円の共通部分の面積を返す。O(1)
- `template <typename T> std::vector<PointD> convex_cut(const std::vector<Point2<T>>& poly, const Point2<T>& a, const Point2<T>& b)`<br>凸多角形を有向直線 a → b で切った左側を返す。O(n)
- `std::vector<PointD> half_plane_intersection(std::vector<PointD> box, const std::vector<std::pair<PointD, PointD>>& hs)`<br>box から半平面（有向直線の左側）を順に切った凸多角形を返す。O(n²)
- `template <typename T> std::vector<Point2<T>> minkowski_sum(std::vector<Point2<T>> P, std::vector<Point2<T>> Q)`<br>凸多角形の Minkowski 和を返す。O(n + m)
- `std::vector<std::array<int, 3>> delaunay(const std::vector<Point2<long long>>& ps)`<br>Delaunay 三角形分割（反時計回りの添字 3 つ組）を返す。O(n log n)
- `std::vector<std::vector<PointD>> voronoi(const std::vector<Point2<long long>>& ps, const PointD& lo, const PointD& hi)`<br>矩形 [lo, hi] で切った各母点の Voronoi 領域を返す。O(n log n + Σ 次数²)
- `template <typename T> Point2<T> to_chebyshev(const Point2<T>& p)`<br>(x + y, x − y) を返す（Manhattan 距離を Chebyshev 距離にする）。O(1)
- **Point3**　`template <typename T = long long> struct Point3`<br>三次元の点・ベクトル
  - `Point3 operator+(const Point3& o) const`<br>和・差・スカラー倍・比較 + − * ==。O(1)
- `template <typename T> T dot3(const Point3<T>& a, const Point3<T>& b)`<br>内積を返す。O(1)
- `template <typename T> Point3<T> cross3(const Point3<T>& a, const Point3<T>& b)`<br>外積を返す。O(1)
- `template <typename T> double norm3(const Point3<T>& a)`<br>長さを返す。O(1)
- `template <typename T> std::vector<std::array<int, 3>> convex_hull3d(const std::vector<Point3<T>>& ps)`<br>三次元凸包の面（外向き反時計回りの添字 3 つ組）を返す。O(n²)

## geometry/geometry.hpp

GEO-01 整数点と実数点 / GEO-02 内積・外積・向き判定 / GEO-03 偏角ソート / GEO-04 回転・射影・反射

```cpp
#include "geometry/geometry.hpp"
```

- 変数　`double geo_eps = 1e-9`<br>実数の比較に使う誤差
- `template <typename T> int sgn(T x)`<br>符号 −1 / 0 / 1 を返す（浮動小数点は geo_eps で 0 判定）。O(1)
- **Point2**　`template <typename T = long long> struct Point2`<br>平面の点・ベクトル（整数は厳密、浮動小数点は誤差つき比較）
  - `Point2 operator+(const Point2& o) const`<br>ベクトルの和・差・スカラー倍 + − * / と複合代入。O(1)
  - `bool operator==(const Point2& o) const`<br>等しいか（浮動小数点は各座標の差が geo_eps 以内）。O(1)
  - `bool operator<(const Point2& o) const`<br>(x, y) の厳密な辞書順。O(1)
- 別名　`using PointD = Point2<double>`<br>浮動小数点の点
- `template <typename T> T dot(const Point2<T>& a, const Point2<T>& b)`<br>内積を返す。O(1)
- `template <typename T> T cross(const Point2<T>& a, const Point2<T>& b)`<br>外積を返す。O(1)
- `template <typename T> T norm2(const Point2<T>& a)`<br>長さの 2 乗を返す。O(1)
- `template <typename T> double abs(const Point2<T>& a)`<br>長さを返す。O(1)
- `template <typename T> PointD to_double(const Point2<T>& p)`<br>PointD に変換する。O(1)
- `template <typename T> int orientation(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c)`<br>a → b → c が左折 1、右折 −1、一直線 0。O(1)
- `template <typename T> int ccw(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c)`<br>AOJ 流の向き（左 1、右 −1、a の手前 2、b の先 −2、線分上 0）。O(1)
- `template <typename T> std::vector<int> arg_sort(const std::vector<Point2<T>>& ps)`<br>偏角の昇順に並べた添字を返す。O(n log n)
- `template <typename T> PointD rotate(const Point2<T>& p, double theta)`<br>原点中心に theta 回転した点を返す。O(1)
- `template <typename T> PointD projection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`<br>直線 ab への垂線の足を返す。O(1)
- `template <typename T> PointD reflection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`<br>直線 ab に関する鏡像を返す。O(1)
- `template <typename T> bool lines_parallel(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`<br>直線 ab と cd が平行か。O(1)
- `template <typename T> bool segments_intersect(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d, bool inclusive = true)`<br>線分 ab と cd が交わるか（inclusive = false で接触を除く）。O(1)
- `template <typename T> std::optional<PointD> line_intersection(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`<br>直線どうしの交点を返す（平行なら nullopt）。O(1)
- **SegmentIntersection**　`struct SegmentIntersection`<br>線分の交差（kind 0 は空、1 は一点 p、2 は重複線分 [p, q]）
- `template <typename T> SegmentIntersection segment_intersection(Point2<T> a, Point2<T> b, Point2<T> c, Point2<T> d)`<br>線分どうしの交点または重なりを返す。O(1)
- `template <typename T> double dist_point_line(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`<br>点と直線の距離を返す。O(1)
- `template <typename T> double dist_point_segment(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`<br>点と線分の距離を返す。O(1)
- `template <typename T> double dist_segment_segment(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`<br>線分どうしの距離を返す。O(1)
- `template <typename T> T polygon_area2(const std::vector<Point2<T>>& poly)`<br>符号付き面積の 2 倍を返す（反時計回りで正）。O(n)
- `template <typename T> double polygon_area(const std::vector<Point2<T>>& poly)`<br>面積を返す。O(n)
- `template <typename T> int point_in_polygon(const std::vector<Point2<T>>& poly, const Point2<T>& p)`<br>多角形に対して内部 2・境界 1・外部 0 を返す。O(n)
- `template <typename T> std::vector<Point2<T>> convex_hull(std::vector<Point2<T>> ps, bool keep_collinear = false)`<br>反時計回りの凸包を返す（keep_collinear で辺上の点を残す）。O(n log n)
- `template <typename T> int point_in_convex(const std::vector<Point2<T>>& h, const Point2<T>& p)`<br>凸多角形に対して内部 2・境界 1・外部 0 を返す。O(log n)
- `template <typename T> std::tuple<T, int, int> convex_diameter(const std::vector<Point2<T>>& h0)`<br>凸多角形の直径 {距離の 2 乗, i, j} を返す。O(n)
- `template <typename T> std::tuple<T, int, int> closest_pair(const std::vector<Point2<T>>& ps)`<br>最近点対 {距離の 2 乗, i, j} を返す。O(n log n)
- `std::pair<long long, long long> lattice_points(const std::vector<Point2<long long>>& poly)`<br>整数座標の多角形の {内部の格子点数, 境界の格子点数} を返す。O(n log C)
