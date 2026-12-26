#undef NDEBUG
#include "../../cpp/include/grid/grid.hpp"

#include <cassert>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

namespace A = amentorimaru;
using A::Point;

int main() {
  {  // guide の例：S.# / ..G は 3 手
    std::vector<std::string> g = {"S.#", "..G"};
    auto d = A::grid_bfs(g, {Point{0, 0}});
    assert(d[1][2] == 3 && d[0][2] == -1 && d[0][0] == 0);
    auto b = A::add_border(g, '#');
    assert((b == std::vector<std::string>{"#####", "#S.##", "#..G#", "#####"}));
  }
  {
    assert((Point{1, 2} + A::DIR4[A::dir_index('U')] == Point{0, 2}));
    assert((Point{1, 2} + A::DIR4[A::dir_index('R')] == Point{1, 3}));
    assert(A::neighbors({0, 0}, 3, 3).size() == 2 && A::neighbors({1, 1}, 3, 3).size() == 4);
    assert(A::neighbors({0, 0}, 3, 3, true).size() == 3 && A::neighbors({1, 1}, 3, 3, true).size() == 8);
    assert(A::neighbors({0, 0}, 1, 1, true).empty());
    std::vector<std::vector<int>> m = {{1, 2}};
    auto b = A::add_border(m, 0);
    assert((b == std::vector<std::vector<int>>{{0, 0, 0, 0}, {0, 1, 2, 0}, {0, 0, 0, 0}}));
    assert(A::add_border(std::vector<std::string>{}, '#').size() == 2);
  }
  // 乱択：多始点 BFS を Bellman-Ford 風の緩和と比較
  std::mt19937 mt(3);
  for (int it = 0; it < 500; it++) {
    int h = 1 + int(mt() % 7), w = 1 + int(mt() % 7);
    std::vector<std::string> g(size_t(h), std::string(size_t(w), '.'));
    for (auto& row : g)
      for (auto& ch : row)
        if (mt() % 3 == 0) ch = '#';
    std::vector<Point> st;
    for (int k = 0; k < 1 + int(mt() % 3); k++) st.push_back({int(mt() % unsigned(h)), int(mt() % unsigned(w))});
    auto d = A::grid_bfs(g, st);
    const int INF = 1 << 29;
    std::vector<std::vector<int>> e(size_t(h), std::vector<int>(size_t(w), INF));
    for (auto s : st)
      if (g[size_t(s.r)][size_t(s.c)] != '#') e[size_t(s.r)][size_t(s.c)] = 0;
    for (int rep = 0; rep < h * w; rep++)
      for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++) {
          if (g[size_t(r)][size_t(c)] == '#') continue;
          for (auto q : A::neighbors({r, c}, h, w))
            if (g[size_t(q.r)][size_t(q.c)] != '#' && e[size_t(q.r)][size_t(q.c)] + 1 < e[size_t(r)][size_t(c)])
              e[size_t(r)][size_t(c)] = e[size_t(q.r)][size_t(q.c)] + 1;
        }
    for (int r = 0; r < h; r++)
      for (int c = 0; c < w; c++) assert(d[size_t(r)][size_t(c)] == (e[size_t(r)][size_t(c)] == INF ? -1 : e[size_t(r)][size_t(c)]));
  }
  std::puts("grid: ok");
}
