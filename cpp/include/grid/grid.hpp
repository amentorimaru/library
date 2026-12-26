#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/grid/grid.hpp

// GRID-01 座標型と方向ベクトル / GRID-02 4・8 近傍列挙 / GRID-03 番兵付きグリッド / GRID-08 グリッド BFS
// GRID-04 回転・反転 / GRID-05 部分盤面の切り出し / GRID-06 平行移動を除く正規化 / GRID-07 連結領域のラベル付け
// GRID-09 二次元座標圧縮 / GRID-10 サイコロの回転
// 座標は (行 r, 列 c)、0 始まり。
//
// - Point{r, c}  +, -, ==, !=, < と p + DIR4[k]。DIR4 は右・下・左・上、DIR8 は右から時計回り
//   方向文字 dir_index('R' / 'D' / 'L' / 'U') は DIR4 の添字
// - in_grid(p, h, w)
// - for_each_neighbor(p, h, w, f, eight = false)  盤内の近傍それぞれで f(Point)。O(1)
//   neighbors(p, h, w, eight) は同じものを vector で返す
// - add_border(g, wall)  外周を wall で埋めた (h+2)×(w+2) の盤面。vector<string> と vector<vector<T>>。O(HW)
// - grid_bfs(g, starts, wall = '#')  vector<string> 上で wall 以外を上下左右に進む最短手数。
//   到達不能は -1。starts が複数なら多始点。grid_bfs(h, w, passable, starts) は passable(Point) で通行判定。O(HW)
// 以下の盤面 g は vector<string> か vector<vector<T>>（各行の長さは等しい）
// - rotate_cw(g) / rotate_ccw(g) は時計回り・反時計回りに 90 度、flip_lr(g) は左右、flip_ud(g) は上下反転、
//   transpose(g) は転置。O(HW)
// - subgrid(g, r0, c0, r1, c1)  [r0, r1) × [c0, c1) を切り出す。O(矩形面積)
// - normalize(points)  最小の行・列が 0 になるよう平行移動して昇順に並べる。O(n log n)
// - label_components(h, w, passable, eight = false)  label[r][c] は成分番号（通れないマスは -1）、count は成分数。
//   番号は行優先で最初に現れる順。O(HW)
// - CompressedPoints cp(points)  rows・cols は各軸の異なる座標の昇順、r[i]・c[i] は points[i] の各軸の順位。O(n log n)
// - Dice d  top, bottom, front（下 = 行が増える側）, back, right, left の 6 面。d.roll(k) で DIR4[k] の方向
//   （0 右, 1 下, 2 左, 3 上）へ 1 マス転がす。d.turn_cw() は上から見て時計回りに回す。O(1)

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <queue>
#include <string>
#include <vector>

namespace amentorimaru {

/// マスの座標（行 r, 列 c）。方向は DIR4（右・下・左・上）と DIR8（右から時計回り）
struct Point {
  int r = 0, c = 0;
  /// 座標の和・差・比較 + − += == != <。O(1)
  friend Point operator+(Point a, Point b) { return {a.r + b.r, a.c + b.c}; }
  friend Point operator-(Point a, Point b) { return {a.r - b.r, a.c - b.c}; }
  Point& operator+=(Point b) { return *this = *this + b; }
  friend bool operator==(Point a, Point b) { return a.r == b.r && a.c == b.c; }
  friend bool operator!=(Point a, Point b) { return !(a == b); }
  friend bool operator<(Point a, Point b) { return a.r != b.r ? a.r < b.r : a.c < b.c; }
};

inline constexpr std::array<Point, 4> DIR4 = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
inline constexpr std::array<Point, 8> DIR8 = {{{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}}};

/// 方向文字 'R' / 'D' / 'L' / 'U' の DIR4 の添字を返す。O(1)
inline int dir_index(char ch) {
  switch (ch) {
    case 'R': return 0;
    case 'D': return 1;
    case 'L': return 2;
    case 'U': return 3;
  }
  assert(false);
  return -1;
}

/// p が h × w の盤内か。O(1)
inline bool in_grid(Point p, int h, int w) { return 0 <= p.r && p.r < h && 0 <= p.c && p.c < w; }

/// 盤内の近傍（4 か 8）ごとに f(Point) を呼ぶ。O(1)
template <typename F>
void for_each_neighbor(Point p, int h, int w, F f, bool eight = false) {
  if (eight) {
    for (Point d : DIR8)
      if (in_grid(p + d, h, w)) f(p + d);
  } else {
    for (Point d : DIR4)
      if (in_grid(p + d, h, w)) f(p + d);
  }
}

/// 盤内の近傍を返す。O(1)
inline std::vector<Point> neighbors(Point p, int h, int w, bool eight = false) {
  std::vector<Point> res;
  for_each_neighbor(p, h, w, [&](Point q) { res.push_back(q); }, eight);
  return res;
}

/// 外周を wall で埋めた (h+2) × (w+2) の盤面を返す。O(HW)
inline std::vector<std::string> add_border(const std::vector<std::string>& g, char wall) {
  const std::size_t w = g.empty() ? 0 : g[0].size();
  std::vector<std::string> res(g.size() + 2, std::string(w + 2, wall));
  for (std::size_t i = 0; i < g.size(); i++) {
    assert(g[i].size() == w);
    res[i + 1].replace(1, w, g[i]);
  }
  return res;
}

/// 外周を wall で埋めた (h+2) × (w+2) の盤面を返す。O(HW)
template <typename T>
std::vector<std::vector<T>> add_border(const std::vector<std::vector<T>>& g, const T& wall) {
  const std::size_t w = g.empty() ? 0 : g[0].size();
  std::vector<std::vector<T>> res(g.size() + 2, std::vector<T>(w + 2, wall));
  for (std::size_t i = 0; i < g.size(); i++) {
    assert(g[i].size() == w);
    for (std::size_t j = 0; j < w; j++) res[i + 1][j + 1] = g[i][j];
  }
  return res;
}

/// passable なマスを上下左右に進む多始点最短手数を返す（到達不能は −1）。O(HW)
template <typename F>
std::vector<std::vector<int>> grid_bfs(int h, int w, F passable, const std::vector<Point>& starts) {
  std::vector<std::vector<int>> dist(static_cast<std::size_t>(h), std::vector<int>(static_cast<std::size_t>(w), -1));
  auto at = [&](Point p) -> int& { return dist[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)]; };
  std::queue<Point> que;
  for (Point s : starts) {
    assert(in_grid(s, h, w));
    if (passable(s) && at(s) < 0) {
      at(s) = 0;
      que.push(s);
    }
  }
  while (!que.empty()) {
    Point p = que.front();
    que.pop();
    for (Point d : DIR4) {
      Point q = p + d;
      if (in_grid(q, h, w) && at(q) < 0 && passable(q)) {
        at(q) = at(p) + 1;
        que.push(q);
      }
    }
  }
  return dist;
}

/// wall 以外のマスを上下左右に進む多始点最短手数を返す（到達不能は −1）。O(HW)
inline std::vector<std::vector<int>> grid_bfs(const std::vector<std::string>& g, const std::vector<Point>& starts,
                                              char wall = '#') {
  const int h = static_cast<int>(g.size()), w = g.empty() ? 0 : static_cast<int>(g[0].size());
  return grid_bfs(
      h, w, [&](Point p) { return g[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)] != wall; }, starts);
}

/// 転置を返す。O(HW)
template <typename Row>
std::vector<Row> transpose(const std::vector<Row>& g) {
  const std::size_t h = g.size(), w = g.empty() ? 0 : g[0].size();
  std::vector<Row> res(w, Row(h, typename Row::value_type()));
  for (std::size_t i = 0; i < h; i++)
    for (std::size_t j = 0; j < w; j++) res[j][i] = g[i][j];
  return res;
}

/// 左右反転を返す。O(HW)
template <typename Row>
std::vector<Row> flip_lr(std::vector<Row> g) {
  for (auto& row : g) std::reverse(row.begin(), row.end());
  return g;
}

/// 上下反転を返す。O(HW)
template <typename Row>
std::vector<Row> flip_ud(std::vector<Row> g) {
  std::reverse(g.begin(), g.end());
  return g;
}

/// 時計回りに 90° 回転した盤面を返す。O(HW)
template <typename Row>
std::vector<Row> rotate_cw(const std::vector<Row>& g) {
  return flip_lr(transpose(g));
}

/// 反時計回りに 90° 回転した盤面を返す。O(HW)
template <typename Row>
std::vector<Row> rotate_ccw(const std::vector<Row>& g) {
  return flip_ud(transpose(g));
}

/// [r0, r1) × [c0, c1) を切り出す。O(面積)
template <typename Row>
std::vector<Row> subgrid(const std::vector<Row>& g, int r0, int c0, int r1, int c1) {
  const int h = static_cast<int>(g.size()), w = g.empty() ? 0 : static_cast<int>(g[0].size());
  assert(0 <= r0 && r0 <= r1 && r1 <= h && 0 <= c0 && c0 <= c1 && c1 <= w);
  std::vector<Row> res;
  for (int i = r0; i < r1; i++) {
    const Row& row = g[static_cast<std::size_t>(i)];
    res.emplace_back(row.begin() + c0, row.begin() + c1);
  }
  return res;
}

/// 最小の行・列が 0 になるよう平行移動して昇順に並べる。O(n log n)
inline std::vector<Point> normalize(std::vector<Point> pts) {
  if (pts.empty()) return pts;
  int mr = pts[0].r, mc = pts[0].c;
  for (auto& p : pts) mr = std::min(mr, p.r), mc = std::min(mc, p.c);
  for (auto& p : pts) p.r -= mr, p.c -= mc;
  std::sort(pts.begin(), pts.end());
  return pts;
}

/// 連結領域のラベル（成分数 count、各マスの成分番号 label、通れないマスは −1）
struct Labels {
  int count = 0;
  std::vector<std::vector<int>> label;
};

/// passable なマスの連結成分にラベルを付ける。O(HW)
template <typename F>
Labels label_components(int h, int w, F passable, bool eight = false) {
  Labels res;
  res.label.assign(static_cast<std::size_t>(h), std::vector<int>(static_cast<std::size_t>(w), -1));
  auto at = [&](Point p) -> int& { return res.label[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)]; };
  std::vector<Point> st;
  for (int r = 0; r < h; r++)
    for (int c = 0; c < w; c++) {
      Point s{r, c};
      if (at(s) >= 0 || !passable(s)) continue;
      at(s) = res.count;
      st.push_back(s);
      while (!st.empty()) {
        Point p = st.back();
        st.pop_back();
        for_each_neighbor(
            p, h, w,
            [&](Point q) {
              if (at(q) < 0 && passable(q)) at(q) = res.count, st.push_back(q);
            },
            eight);
      }
      res.count++;
    }
  return res;
}

/// 二次元座標圧縮（各軸の座標 rows・cols と各点の順位 r・c）
struct CompressedPoints {
  std::vector<int> rows, cols, r, c;
  /// 点の列から作る。O(n log n)
  explicit CompressedPoints(const std::vector<Point>& pts) {
    for (auto& p : pts) rows.push_back(p.r), cols.push_back(p.c);
    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
    std::sort(cols.begin(), cols.end());
    cols.erase(std::unique(cols.begin(), cols.end()), cols.end());
    for (auto& p : pts) {
      r.push_back(static_cast<int>(std::lower_bound(rows.begin(), rows.end(), p.r) - rows.begin()));
      c.push_back(static_cast<int>(std::lower_bound(cols.begin(), cols.end(), p.c) - cols.begin()));
    }
  }
};

/// サイコロ（top・bottom・front・back・right・left の 6 面）
template <typename T = int>
struct Dice {
  T top, bottom, front, back, right, left;
  /// DIR4[k] の方向へ 1 マス転がす。O(1)
  void roll(int k) {
    T t = top;
    switch (k) {
      case 0: top = left, left = bottom, bottom = right, right = t; break;   // 右へ
      case 1: top = back, back = bottom, bottom = front, front = t; break;   // 下（手前）へ
      case 2: top = right, right = bottom, bottom = left, left = t; break;   // 左へ
      case 3: top = front, front = bottom, bottom = back, back = t; break;   // 上（奥）へ
      default: assert(false);
    }
  }
  /// 上から見て時計回りに回す。O(1)
  void turn_cw() {
    T f = front;
    front = right, right = back, back = left, left = f;
  }
  /// 6 面が等しいか。O(1)
  friend bool operator==(const Dice& a, const Dice& b) {
    return a.top == b.top && a.bottom == b.bottom && a.front == b.front && a.back == b.back && a.right == b.right &&
           a.left == b.left;
  }
};

}  // namespace amentorimaru
// END cpp/include/grid/grid.hpp
