// UF-02・03、SUM-03・06〜09、QUEUE-01〜03、SEG-01〜07・10・14 の愚直比較
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <deque>
#include <tuple>
#include <type_traits>
#include <functional>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "../../cpp/include/array/prefix_sum.hpp"
#include "../../cpp/include/data_structure/fenwick.hpp"
#include "../../cpp/include/data_structure/queue.hpp"
#include "../../cpp/include/data_structure/segtree.hpp"
#include "../../cpp/include/graph/rollback_dsu.hpp"
#include "../../cpp/include/graph/weighted_dsu.hpp"

namespace A = amentorimaru;
using ll = long long;
static std::mt19937 mt(17);
static int rnd(int lo, int hi) { return lo + int(mt() % unsigned(hi - lo + 1)); }
static size_t z(int x) { return static_cast<size_t>(x); }

int main() {
  // UF-02：実際の値 x を隠し持ち、その差だけを与える。わざと矛盾も混ぜる
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 10);
    std::vector<ll> x(z(n));
    for (auto& v : x) v = rnd(-20, 20);
    A::WeightedDSU<ll> d(n);
    std::vector<int> label(z(n));
    for (int i = 0; i < n; i++) label[z(i)] = i;
    for (int k = 0; k < 20; k++) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1);
      bool lie = mt() % 4 == 0;
      ll w = x[z(b)] - x[z(a)] + (lie ? rnd(1, 3) : 0);
      bool same = label[z(a)] == label[z(b)];
      bool ok = d.merge(a, b, w);
      assert(ok == (!same || !lie));
      if (!same && ok) {
        if (lie) {  // 別成分なら嘘でも受理される。その成分の値を合わせ直す
          ll shift = w - (x[z(b)] - x[z(a)]);
          int lb = label[z(b)];
          for (int v = 0; v < n; v++)
            if (label[z(v)] == lb) x[z(v)] += shift;
        }
        int lb = label[z(b)];
        for (auto& l : label)
          if (l == lb) l = label[z(a)];
      }
      for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) {
          auto df = d.diff(u, v);
          assert(bool(df) == (label[z(u)] == label[z(v)]));
          if (df) assert(*df == x[z(v)] - x[z(u)]);
        }
    }
  }
  // UF-03：snapshot から戻すと分割が一致
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 10);
    A::RollbackDSU d(n);
    std::vector<std::pair<int, std::vector<int>>> saved;
    std::vector<int> label(z(n));
    for (int i = 0; i < n; i++) label[z(i)] = i;
    auto check = [&] {
      int comps = 0;
      for (int u = 0; u < n; u++) {
        comps += label[z(u)] == u;
        int sz = 0;
        for (int v = 0; v < n; v++) assert(d.same(u, v) == (label[z(u)] == label[z(v)])), sz += label[z(u)] == label[z(v)];
        assert(d.size(u) == sz);
      }
      assert(d.count() == comps);
    };
    for (int k = 0; k < 30; k++) {
      int op = rnd(0, 3);
      if (op == 0) {
        saved.push_back({d.snapshot(), label});
      } else if (op == 1 && !saved.empty()) {
        d.rollback(saved.back().first), label = saved.back().second, saved.pop_back();
      } else {
        int a = rnd(0, n - 1), b = rnd(0, n - 1);
        bool exp = label[z(a)] != label[z(b)];
        auto before = label;
        assert(d.merge(a, b) == exp);
        int keep = std::min(label[z(a)], label[z(b)]), gone = std::max(label[z(a)], label[z(b)]);
        for (auto& l : label)
          if (l == gone) l = keep;
        if (mt() % 3 == 0) {
          check();
          d.undo();  // 直前の merge を取り消すと併合前に戻る
          label = before;
        }
      }
      check();
    }
  }
  // SUM-03
  for (int it = 0; it < 100; it++) {
    int X = rnd(0, 4), Y = X ? rnd(0, 4) : 0, Z = Y ? rnd(0, 4) : 0;
    std::vector<std::vector<std::vector<int>>> a(z(X), std::vector<std::vector<int>>(z(Y), std::vector<int>(z(Z))));
    for (auto& p : a)
      for (auto& q : p)
        for (auto& v : q) v = rnd(-5, 5);
    A::PrefixSum3D<ll> s(a);
    for (int k = 0; k < 20; k++) {
      int x0 = rnd(0, X), x1 = rnd(x0, X), y0 = rnd(0, Y), y1 = rnd(y0, Y), z0 = rnd(0, Z), z1 = rnd(z0, Z);
      ll e = 0;
      for (int i = x0; i < x1; i++)
        for (int j = y0; j < y1; j++)
          for (int l = z0; l < z1; l++) e += a[z(i)][z(j)][z(l)];
      assert(s.sum(x0, y0, z0, x1, y1, z1) == e);
    }
  }
  // SUM-06
  for (int it = 0; it < 100; it++) {
    int h = rnd(1, 6), w = rnd(1, 6);
    std::vector<std::vector<int>> m(z(h), std::vector<int>(z(w)));
    for (auto& row : m)
      for (auto& v : row) v = rnd(-5, 5);
    A::DiagonalSum<ll> s(m);
    for (int r = 0; r < h; r++)
      for (int c = 0; c < w; c++) {
        ll e = 0;
        for (int k = 0; r + k <= h && c + k <= w; k++) {
          assert(s.down(r, c, k) == e);
          if (r + k < h && c + k < w) e += m[z(r + k)][z(c + k)];
        }
        e = 0;
        for (int k = 0; r + k <= h && c - k >= -1; k++) {
          assert(s.anti(r, c, k) == e);
          if (r + k < h && c - k >= 0) e += m[z(r + k)][z(c - k)];
        }
      }
  }
  // SUM-07 / SUM-08 / SUM-09
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 8);
    std::vector<int> v(z(n));
    for (auto& x : v) x = rnd(-5, 5);
    A::CircularSum<ll> cs(v);
    for (int st = 0; st < n; st++)
      for (int len = 0; len <= 3 * n; len++) {
        ll e = 0;
        for (int k = 0; k < len; k++) e += v[z((st + k) % n)];
        assert(cs.sum(st, len) == e);
      }
    A::ArithmeticImos<ll> im(n);
    std::vector<ll> naive(z(n));
    for (int k = 0; k < 6; k++) {
      int l = rnd(0, n), r = rnd(l, n), a = rnd(-5, 5), d = rnd(-3, 3);
      im.add(l, r, a, d);
      for (int i = l; i < r; i++) naive[z(i)] += a + ll(d) * (i - l);
    }
    assert(im.build() == naive);
    A::RectangleAdd<ll, ll> ra;
    std::vector<std::tuple<ll, ll, ll, ll, ll>> rs;
    for (int k = 0; k < rnd(0, 5); k++) {
      ll x0 = rnd(-1000000, 1000000), x1 = x0 + rnd(0, 1000000), y0 = rnd(-1000000, 1000000), y1 = y0 + rnd(0, 1000000), w = rnd(1, 5);
      ra.add(x0, y0, x1, y1, w), rs.emplace_back(x0, y0, x1, y1, w);
    }
    auto res = ra.build();
    for (size_t i = 0; i + 1 < res.xs.size(); i++)
      for (size_t j = 0; j + 1 < res.ys.size(); j++) {
        ll px = res.xs[i], py = res.ys[j], e = 0;  // セルの左下の点で判定
        for (auto [x0, y0, x1, y1, w] : rs)
          if (x0 <= px && px < x1 && y0 <= py && py < y1) e += w;
        assert(res.cell[i][j] == e);
      }
  }
  // QUEUE-01 / 02 / 03
  {
    auto sm = A::sliding_min(std::vector<int>{4, 2, 5, 1}, 3);
    assert((sm == std::vector<int>{2, 1}));
  }
  for (int it = 0; it < 500; it++) {
    int n = rnd(0, 10);
    std::vector<int> a(z(n));
    for (auto& x : a) x = rnd(0, 4);
    auto ng = A::next_greater(a), ns = A::next_smaller(a), pg = A::prev_greater(a), ps = A::prev_smaller(a);
    for (int i = 0; i < n; i++) {
      int e1 = n, e2 = n, e3 = -1, e4 = -1;
      for (int j = n - 1; j > i; j--) {
        if (a[z(j)] > a[z(i)]) e1 = j;
        if (a[z(j)] < a[z(i)]) e2 = j;
      }
      for (int j = 0; j < i; j++) {
        if (a[z(j)] > a[z(i)]) e3 = j;
        if (a[z(j)] < a[z(i)]) e4 = j;
      }
      assert(ng[z(i)] == e1 && ns[z(i)] == e2 && pg[z(i)] == e3 && ps[z(i)] == e4);
    }
    if (n) {
      int k = rnd(1, n);
      auto mn = A::sliding_min(a, k), mx = A::sliding_max(a, k);
      for (int i = 0; i + k <= n; i++) {
        assert(mn[z(i)] == *std::min_element(a.begin() + i, a.begin() + i + k));
        assert(mx[z(i)] == *std::max_element(a.begin() + i, a.begin() + i + k));
      }
    }
    A::SWAG<std::string, std::plus<std::string>> q(std::plus<std::string>(), "");
    std::deque<std::string> dq;
    for (int k = 0; k < 30; k++) {
      if (dq.empty() || mt() % 3) {
        std::string s(1, char('a' + rnd(0, 25)));
        q.push(s), dq.push_back(s);
      } else {
        q.pop(), dq.pop_front();
      }
      std::string e;
      for (auto& s : dq) e += s;
      assert(q.fold() == e && q.size() == dq.size());
    }
  }
  // SEG-01〜07・10・14
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 20);
    std::vector<ll> a(z(n));
    for (auto& x : a) x = rnd(0, 9);
    A::Fenwick<ll> fw(a);
    A::RangeAddFenwick<ll> rf(n);
    for (int i = 0; i < n; i++) rf.add(i, i + 1, a[z(i)]);
    A::SegTree seg(a, [](ll x, ll y) { return std::min(x, y); }, LLONG_MAX);
    A::SegTree comp(std::vector<std::pair<ll, ll>>(z(n), {1, 0}),
                    [](std::pair<ll, ll> f, std::pair<ll, ll> g) { return std::make_pair(f.first * g.first % 998244353, (f.second * g.first + g.second) % 998244353); },
                    std::pair<ll, ll>{1, 0});
    std::vector<std::pair<ll, ll>> cv(z(n), {1, 0});
    A::RangeAddMin<ll> ram(a, LLONG_MAX);
    A::RangeAssignSum<ll> ras(a);
    A::DualSegTree dual(n, [](const std::string& f, const std::string& g) { return g + f; }, std::string());  // 作用は文字の追記
    std::vector<std::string> dv(z(n));
    std::vector<ll> b = a, c = a, d = a, e = a;  // rf, seg, ram, ras 用の愚直配列（a は fw 用）
    for (int k = 0; k < 40; k++) {
      int l = rnd(0, n), r = rnd(l, n), i = rnd(0, n - 1);
      ll x = rnd(-5, 9);
      switch (rnd(0, 9)) {
        case 0: fw.add(i, x), a[z(i)] += x; break;
        case 1: rf.add(l, r, x); for (int j = l; j < r; j++) b[z(j)] += x; break;
        case 2: seg.set(i, x), c[z(i)] = x; break;
        case 3: { ll p = rnd(0, 5), q = rnd(0, 5); comp.set(i, {p, q}), cv[z(i)] = {p, q}; break; }
        case 4: ram.add(l, r, x); for (int j = l; j < r; j++) d[z(j)] += x; break;
        case 5: ras.assign(l, r, x); for (int j = l; j < r; j++) e[z(j)] = x; break;
        case 7: { std::string s(1, char('a' + rnd(0, 3))); dual.apply(l, r, s); for (int j = l; j < r; j++) dv[z(j)] += s; break; }
        default: ram.set(i, x), d[z(i)] = x;
      }
      ll sa = 0, sb = 0, se = 0;
      for (int j = l; j < r; j++) sa += a[z(j)], sb += b[z(j)], se += e[z(j)];
      assert(fw.sum(l, r) == sa && rf.sum(l, r) == sb && ras.sum(l, r) == se);
      ll mn = LLONG_MAX, md = LLONG_MAX;
      for (int j = l; j < r; j++) mn = std::min(mn, c[z(j)]), md = std::min(md, d[z(j)]);
      assert(seg.prod(l, r) == mn && ram.min(l, r) == md);
      std::pair<ll, ll> f{1, 0};
      for (int j = l; j < r; j++) f = {f.first * cv[z(j)].first % 998244353, (f.second * cv[z(j)].first + cv[z(j)].second) % 998244353};
      assert(comp.prod(l, r) == f);
      assert(dual.get(i) == dv[z(i)] && rf.get(i) == b[z(i)] && ram.get(i) == d[z(i)] && ras.get(i) == e[z(i)]);
    }
    // affine は別に愚直と比較
    {
      std::vector<ll> f(z(n));
      for (auto& x : f) x = rnd(-5, 5);
      A::RangeAffineSum<ll> af(f);
      for (int k = 0; k < 30; k++) {
        int l = rnd(0, n), r = rnd(l, n);
        if (mt() % 2) {
          ll p = rnd(-2, 2), q = rnd(-3, 3);
          af.affine(l, r, p, q);
          for (int j = l; j < r; j++) f[z(j)] = p * f[z(j)] + q;
        } else {
          ll s = 0;
          for (int j = l; j < r; j++) s += f[z(j)];
          assert(af.sum(l, r) == s);
        }
        int i = rnd(0, n - 1);
        assert(af.get(i) == f[z(i)]);
        // 値が大きくなりすぎないよう時々リセット
        if (k % 10 == 9)
          for (int j = 0; j < n; j++) af.affine(j, j + 1, 0, f[z(j)] = rnd(-5, 5));
      }
    }
    // Fenwick の lower_bound、SegTree の max_right / min_left
    {
      std::vector<ll> f(z(n));
      for (auto& x : f) x = rnd(0, 3);
      A::Fenwick<ll> fwb(f);
      A::SegTree sum(f, std::plus<ll>(), 0LL);
      for (ll k = -1; k <= 3 * n + 2; k++) {
        int ex = n;
        ll s = 0;
        for (int j = 0; j < n; j++) {
          s += f[z(j)];
          if (s >= k) { ex = j; break; }
        }
        if (k <= 0) ex = 0;
        assert(fwb.lower_bound(k) == ex);
      }
      for (int l = 0; l <= n; l++)
        for (ll lim = 0; lim <= 10; lim++) {
          int r = l;
          ll s = 0;
          while (r < n && s + f[z(r)] <= lim) s += f[z(r++)];
          assert(sum.max_right(l, [&](ll v) { return v <= lim; }) == r);
          int l2 = l;
          s = 0;
          while (l2 > 0 && s + f[z(l2 - 1)] <= lim) s += f[z(--l2)];
          assert(sum.min_left(l, [&](ll v) { return v <= lim; }) == l2);
        }
    }
    // Sparse Table
    {
      std::vector<int> f(z(n));
      for (auto& x : f) x = rnd(-9, 9);
      A::SparseTable st(f, [](int x, int y) { return std::max(x, y); });
      for (int l = 0; l < n; l++)
        for (int r = l + 1; r <= n; r++) assert(st.prod(l, r) == *std::max_element(f.begin() + l, f.begin() + r));
    }
  }
  // SEG-06・07：入力型と集計型を分ける（NEXT.md 第2回 1）。vector<int> からでも 64 bit で集計する
  {
    std::vector<int> big{2000000000, 2000000000};
    A::RangeAssignSum ras(big);
    A::RangeAffineSum raf(big);
    static_assert(std::is_same_v<decltype(ras), A::RangeAssignSum<ll>>);
    static_assert(std::is_same_v<decltype(raf), A::RangeAffineSum<ll>>);
    assert(ras.sum(0, 2) == 4000000000LL && raf.sum(0, 2) == 4000000000LL);
    ras.assign(0, 2, 2000000000);
    raf.affine(0, 2, 0, 2000000000);
    assert(ras.sum(0, 2) == 4000000000LL && raf.sum(0, 2) == 4000000000LL);
    A::RangeAssignSum<ll> ras2(big);
    A::RangeAffineSum<ll> raf2(big);
    assert(ras2.sum(0, 2) == 4000000000LL && raf2.sum(0, 2) == 4000000000LL);
    ras2.assign(0, 2, 2000000000);
    raf2.affine(0, 2, 1, 0);
    assert(ras2.sum(0, 2) == 4000000000LL && raf2.sum(0, 2) == 4000000000LL);
    // サイズだけ、明示した int（収まる範囲）、double
    A::RangeAssignSum rn(3);
    static_assert(std::is_same_v<decltype(rn), A::RangeAssignSum<ll>>);
    A::RangeAffineSum<int> ri(std::vector<int>{1, 2, 3});
    ri.affine(0, 3, 2, 1);
    assert(ri.sum(0, 3) == 15);
    std::vector<double> dv{0.5, 0.25};
    A::RangeAssignSum rd(dv);
    static_assert(std::is_same_v<decltype(rd), A::RangeAssignSum<double>>);
    assert(rd.sum(0, 2) == 0.75);
  }
  std::puts("range: ok");
}
