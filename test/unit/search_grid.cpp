#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdio>
#include <functional>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/include/grid/grid.hpp"
#include "../../cpp/include/search/binary_search.hpp"
#include "../../cpp/include/search/search.hpp"

namespace A = amentorimaru;
using A::Point;
using ll = long long;
static size_t z(int x) { return static_cast<size_t>(x); }

int main() {
  std::mt19937 mt(9);
  auto rnd = [&](int lo, int hi) { return lo + int(mt() % unsigned(hi - lo + 1)); };
  // SEARCH-03
  for (int it = 0; it < 1000; it++) {
    ll lo = rnd(-100, 100), t = lo + rnd(0, 5000);
    auto pred = [&](ll x) { return x >= t; };
    auto [ng, ok] = A::exponential_search(lo, pred);
    assert(pred(ok) && (ng == lo - 1 || !pred(ng)) && ng < ok);
    assert(A::bin_search(ok, ng, pred) == t || (ok == t));
  }
  {
    auto [ng, ok] = A::exponential_search(0LL, [](ll x) { return x >= LLONG_MAX - 3; });
    assert(ok >= LLONG_MAX - 3 && ng < LLONG_MAX - 3);
    auto [ng2, ok2] = A::exponential_search(0, [](int) { return false; });  // 真にならなければ最大値で止まる
    assert(ok2 == INT_MAX && ng2 < ok2);
  }
  // SEARCH-04
  for (int it = 0; it < 1000; it++) {
    ll c = rnd(-50, 50), l = rnd(-60, 60), r = l + rnd(0, 80);
    int flat = rnd(0, 3);
    auto f = [&](ll x) { return std::max(std::abs(x - c) - flat, 0LL) * 3 + 7; };
    auto [x, fx] = A::convex_min(l, r, f);
    ll bx = l;
    for (ll y = l; y <= r; y++)
      if (f(y) < f(bx)) bx = y;
    assert(x == bx && fx == f(bx));
  }
  // SEARCH-05
  {
    double x = A::golden_section_min(-10.0, 10.0, [](double t) { return (t - 1.25) * (t - 1.25) + 3; });
    assert(std::abs(x - 1.25) < 1e-7);  // 関数値の比較では √(機械精度) 程度まで
  }
  // SEARCH-06
  {
    std::vector<int> v = {1, 3, 3, 5};
    assert(A::lower_index(v, 3) == 1 && A::upper_index(v, 3) == 3 && A::lower_index(v, 0) == 0 && A::upper_index(v, 9) == 4);
  }
  // SEARCH-07：和が S 以下の区間
  for (int it = 0; it < 500; it++) {
    int n = rnd(0, 12), S = rnd(0, 15);
    std::vector<int> a(z(n));
    for (auto& x : a) x = rnd(0, 6);
    int sum = 0;
    auto res = A::two_pointers(
        n, [&](int r) { return sum + a[z(r)] <= S; }, [&](int r) { sum += a[z(r)]; }, [&](int l) { sum -= a[z(l)]; });
    for (int l = 0; l < n; l++) {
      int r = l, s = 0;
      while (r < n && s + a[z(r)] <= S) s += a[z(r++)];
      assert(res[z(l)] == r);
    }
  }
  // SEARCH-08
  for (int it = 0; it < 300; it++) {
    int n = rnd(0, 14);
    std::vector<ll> a(z(n));
    for (auto& x : a) x = rnd(-20, 20);
    ll target = rnd(-40, 40);
    bool brute = false;
    for (int m = 0; m < (1 << n); m++) {
      ll s = 0;
      for (int i = 0; i < n; i++)
        if (m >> i & 1) s += a[z(i)];
      brute |= s == target;
    }
    auto r = A::subset_sum(a, target);
    assert(bool(r) == brute);
    if (r) {
      ll s = 0;
      for (int i = 0; i < n; i++)
        if (*r >> i & 1) s += a[z(i)];
      assert(s == target);
    }
  }
  // SEARCH-09
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 30);
    std::vector<int> nx(z(n));
    for (auto& x : nx) x = rnd(0, n - 1);
    int x0 = rnd(0, n - 1);
    auto [mu, lam] = A::floyd_cycle(x0, [&](int x) { return nx[z(x)]; });
    std::map<int, int> first;
    int x = x0;
    for (int i = 0;; i++) {
      if (first.count(x)) {
        assert(mu == first[x] && lam == i - first[x]);
        break;
      }
      first[x] = i;
      x = nx[z(x)];
    }
  }
  // SEARCH-10
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 8);
    std::vector<int> nx(z(n));
    std::vector<std::string> w(z(n));
    for (int i = 0; i < n; i++) nx[z(i)] = rnd(0, n - 1), w[z(i)] = std::string(1, char('a' + i));
    A::Doubling<std::string, std::plus<std::string>> d(nx, w, std::plus<std::string>(), "", 40);
    for (int v = 0; v < n; v++)
      for (int k = 0; k <= 40; k++) {
        int x = v;
        std::string s;
        for (int j = 0; j < k; j++) s += w[z(x)], x = nx[z(x)];
        auto [e, agg] = d.query(v, k);
        assert(e == x && agg == s);
      }
  }
  // GRID-04 / 05
  {
    std::vector<std::string> g = {"ab", "cd", "ef"};
    assert((A::rotate_cw(g) == std::vector<std::string>{"eca", "fdb"}));
    assert((A::rotate_ccw(g) == std::vector<std::string>{"bdf", "ace"}));
    assert((A::transpose(g) == std::vector<std::string>{"ace", "bdf"}));
    assert((A::flip_lr(g) == std::vector<std::string>{"ba", "dc", "fe"}));
    assert((A::flip_ud(g) == std::vector<std::string>{"ef", "cd", "ab"}));
    assert(A::rotate_cw(A::rotate_cw(A::rotate_cw(A::rotate_cw(g)))) == g);
    assert(A::rotate_ccw(A::rotate_cw(g)) == g);
    assert((A::subgrid(g, 1, 1, 3, 2) == std::vector<std::string>{"d", "f"}));
    std::vector<std::vector<int>> m = {{1, 2, 3}};
    assert((A::rotate_cw(m) == std::vector<std::vector<int>>{{1}, {2}, {3}}));
    assert(A::subgrid(m, 0, 1, 0, 1).empty());
  }
  // GRID-06
  {
    auto a = A::normalize({{5, 7}, {4, 9}, {5, 8}});
    assert((a == std::vector<Point>{{0, 2}, {1, 0}, {1, 1}}));
  }
  // GRID-07
  for (int it = 0; it < 300; it++) {
    int h = rnd(1, 6), w = rnd(1, 6);
    bool eight = mt() % 2;
    std::vector<std::string> g(z(h), std::string(z(w), '.'));
    for (auto& row : g)
      for (auto& ch : row)
        if (mt() % 2) ch = '#';
    auto pass = [&](Point p) { return g[z(p.r)][z(p.c)] == '.'; };
    auto lb = A::label_components(h, w, pass, eight);
    // DSU なしの愚直：同じラベル ⇔ 近傍で推移的につながる
    std::vector<std::vector<int>> reach(z(h * w), std::vector<int>(z(h * w), 0));
    for (int r = 0; r < h; r++)
      for (int c = 0; c < w; c++) {
        if (!pass({r, c})) continue;
        reach[z(r * w + c)][z(r * w + c)] = 1;
        for (auto q : A::neighbors({r, c}, h, w, eight))
          if (pass(q)) reach[z(r * w + c)][z(q.r * w + q.c)] = 1;
      }
    int N = h * w;
    for (int k = 0; k < N; k++)
      for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
          if (reach[z(i)][z(k)] && reach[z(k)][z(j)]) reach[z(i)][z(j)] = 1;
    std::set<int> ids;
    for (int i = 0; i < N; i++) {
      int li = lb.label[z(i / w)][z(i % w)];
      assert((li < 0) == !pass({i / w, i % w}));
      if (li >= 0) ids.insert(li);
      for (int j = 0; j < N; j++) {
        int lj = lb.label[z(j / w)][z(j % w)];
        if (li >= 0 && lj >= 0) assert((li == lj) == bool(reach[z(i)][z(j)]));
      }
    }
    assert(int(ids.size()) == lb.count);
  }
  // GRID-09
  {
    A::CompressedPoints cp({{100, -5}, {3, -5}, {100, 7}});
    assert((cp.rows == std::vector<int>{3, 100}) && (cp.cols == std::vector<int>{-5, 7}));
    assert((cp.r == std::vector<int>{1, 0, 1}) && (cp.c == std::vector<int>{0, 0, 1}));
  }
  // GRID-10
  {
    A::Dice<int> d{1, 6, 2, 5, 3, 4};  // 上 1、下 6、手前 2、奥 5、右 3、左 4
    auto e = d;
    e.roll(0);  // 右へ転がすと左の面が上に来る
    assert(e.top == 4 && e.right == 1 && e.bottom == 3 && e.left == 6 && e.front == 2);
    e = d;
    e.roll(1);  // 手前へ転がすと奥の面が上に来る
    assert(e.top == 5 && e.front == 1 && e.bottom == 2 && e.back == 6);
    for (int k = 0; k < 4; k++) {
      auto f = d;
      f.roll(k), f.roll((k + 2) % 4);
      assert(f == d);
      auto g = d;
      for (int j = 0; j < 4; j++) g.roll(k);
      assert(g == d);
    }
    auto t = d;
    t.turn_cw();
    assert(t.top == 1 && t.front == 3 && t.left == 2);
    // 24 通りの向きが全部現れる
    std::set<std::vector<int>> seen;
    std::vector<A::Dice<int>> st = {d};
    while (!st.empty()) {
      auto x = st.back();
      st.pop_back();
      std::vector<int> key = {x.top, x.bottom, x.front, x.back, x.right, x.left};
      if (!seen.insert(key).second) continue;
      for (int k = 0; k < 4; k++) {
        auto y = x;
        y.roll(k);
        st.push_back(y);
      }
    }
    assert(seen.size() == 24);
  }
  std::puts("search_grid: ok");
}
