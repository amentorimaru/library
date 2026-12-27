// SEG-04〜07 のプリセット（MinSegTree・MaxSegTree・SumSegTree・RangeAdd*・RangeAssign*・RangeAffineSum の add/assign）
// と LazySegTree::max_right / min_left を素朴な配列と照合する
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <numeric>
#include <random>
#include <type_traits>
#include <vector>

#include "../../cpp/include/data_structure/segtree.hpp"

namespace A = amentorimaru;
using ll = long long;
static std::mt19937 mt(2026);
static int rnd(int lo, int hi) { return lo + static_cast<int>(mt() % static_cast<unsigned>(hi - lo + 1)); }
static std::size_t z(int x) { return static_cast<std::size_t>(x); }

int main() {
  // 型の推論と単位元の省略
  {
    A::MinSegTree a(std::vector<int>{3, 1, 2});
    A::MaxSegTree b(5);
    A::SumSegTree c(std::vector<int>{1, 2, 3});
    A::RangeAddSum d(std::vector<int>{1, 2});
    A::RangeAddMin e(std::vector<int>{1, 2});
    A::RangeAssignMax f(std::vector<int>{1, 2});
    static_assert(std::is_same_v<decltype(a), A::MinSegTree<int>> && std::is_same_v<decltype(b), A::MaxSegTree<ll>>);
    static_assert(std::is_same_v<decltype(c), A::SumSegTree<ll>> && std::is_same_v<decltype(d), A::RangeAddSum<ll>>);
    static_assert(std::is_same_v<decltype(e), A::RangeAddMin<ll>> && std::is_same_v<decltype(f), A::RangeAssignMax<int>>);
    assert(a.min(0, 3) == 1 && a.argmin(0, 3) == 1 && a.min(0, 0) == INT_MAX && b.max(0, 5) == LLONG_MIN && b.max(2, 2) == LLONG_MIN);
    assert(c.sum(0, 3) == 6 && d.sum(0, 2) == 3 && e.min(0, 2) == 1 && f.max(0, 2) == 2);
    A::RangeAddMin<ll> old(std::vector<ll>{4, 5}, 1000);  // 従来どおり inf を渡す形
    assert(old.min(0, 0) == 1000 && old.min(0, 2) == 4);
  }
  for (int trial = 0; trial < 300; trial++) {
    const int n = rnd(1, 40);
    std::vector<ll> v(z(n));
    const bool nonneg = trial % 2 == 0;  // 半分は非負の値だけ（和の二分探索を照合する）
    for (auto& x : v) x = nonneg ? rnd(0, 20) : rnd(-20, 20);
    A::MinSegTree<ll> mn(v);
    A::MaxSegTree<ll> mx(v);
    A::SumSegTree<ll> sm(v);
    A::RangeAddSum<ll> as(v);
    A::RangeAddMin<ll> amn(v);
    A::RangeAddMax<ll> amx(v);
    A::RangeAssignMin<ll> smn(v);
    A::RangeAssignMax<ll> smx(v);
    A::RangeAffineSum<ll> af(v);
    std::vector<ll> p = v, q = v, r = v, s = v, t = v;  // p: 一点更新、q: 加算、r: 代入、s: 加算と代入の混在、t: 加算（min/max）
    for (int step = 0; step < 60; step++) {
      int l = rnd(0, n), rr = rnd(0, n);
      if (l > rr) std::swap(l, rr);
      const int i = rnd(0, n - 1);
      const ll x = nonneg ? rnd(0, 10) : rnd(-10, 10);
      switch (rnd(0, 5)) {
        case 0:
          mn.set(i, x), mx.set(i, x), sm.set(i, x), p[z(i)] = x;
          as.set(i, x), q[z(i)] = x, amn.set(i, x), amx.set(i, x), t[z(i)] = x;
          smn.set(i, x), smx.set(i, x), r[z(i)] = x, af.set(i, x), s[z(i)] = x;
          break;
        case 1:
          mn.add(i, x), mx.add(i, x), sm.add(i, x), p[z(i)] += x;
          break;
        case 2:
          as.add(l, rr, x), amn.add(l, rr, x), amx.add(l, rr, x);
          for (int k = l; k < rr; k++) q[z(k)] += x, t[z(k)] += x;
          break;
        case 3:
          smn.assign(l, rr, x), smx.assign(l, rr, x);
          for (int k = l; k < rr; k++) r[z(k)] = x;
          break;
        case 4:
          af.add(l, rr, x);
          for (int k = l; k < rr; k++) s[z(k)] += x;
          break;
        default:
          af.assign(l, rr, x);
          for (int k = l; k < rr; k++) s[z(k)] = x;
      }
      assert(q == t);
      int a = rnd(0, n), b = rnd(0, n);
      if (a > b) std::swap(a, b);
      auto rng_min = [&](const std::vector<ll>& w) { return a == b ? LLONG_MAX : *std::min_element(w.begin() + a, w.begin() + b); };
      auto rng_max = [&](const std::vector<ll>& w) { return a == b ? LLONG_MIN : *std::max_element(w.begin() + a, w.begin() + b); };
      auto rng_sum = [&](const std::vector<ll>& w) { return std::accumulate(w.begin() + a, w.begin() + b, 0LL); };
      assert(mn.min(a, b) == rng_min(p) && mx.max(a, b) == rng_max(p) && sm.sum(a, b) == rng_sum(p));
      assert(as.sum(a, b) == rng_sum(q) && amn.min(a, b) == rng_min(q) && amx.max(a, b) == rng_max(q));
      assert(smn.min(a, b) == rng_min(r) && smx.max(a, b) == rng_max(r) && af.sum(a, b) == rng_sum(s));
      if (a < b) {
        assert(mn.argmin(a, b) == std::min_element(p.begin() + a, p.begin() + b) - p.begin());
        assert(mx.argmax(a, b) == std::max_element(p.begin() + a, p.begin() + b) - p.begin());
      }
      assert(as.get(i) == q[z(i)] && amn.get(i) == q[z(i)] && smx.get(i) == r[z(i)] && af.get(i) == s[z(i)] && sm.get(i) == p[z(i)]);
      // LazySegTree の max_right・min_left：区間和が上限以下の最大の r、最小の l（要素が非負のときだけ条件が単調）
      const ll lim = rnd(-30, 30);
      if (lim >= 0 && std::all_of(q.begin(), q.end(), [](ll u) { return u >= 0; })) {
        int er = a;
        ll acc = 0;
        while (er < n && acc + q[z(er)] <= lim) acc += q[z(er++)];
        assert(as.seg.max_right(a, [&](const A::detail::SumLen<ll>& u) { return u.sum <= lim; }) == er);
        int el = b;
        acc = 0;
        while (el > 0 && acc + q[z(el - 1)] <= lim) acc += q[z(--el)];
        assert(as.seg.min_left(b, [&](const A::detail::SumLen<ll>& u) { return u.sum <= lim; }) == el);
      }
      // 区間加算・最小で「値が lim 以上のまま続く最大の r」
      {
        int er = a;
        while (er < n && t[z(er)] >= lim) er++;
        assert(amn.seg.max_right(a, [&](ll u) { return u >= lim; }) == er);
        int el = b;
        while (el > 0 && t[z(el - 1)] >= lim) el--;
        assert(amn.seg.min_left(b, [&](ll u) { return u >= lim; }) == el);
      }
    }
  }
  // 全部が単位元に等しい場合の argmin・argmax（左端）
  {
    A::MinSegTree<int> a(4);
    A::MaxSegTree<int> b(4);
    assert(a.argmin(1, 4) == 1 && b.argmax(2, 4) == 2);
  }
  std::puts("seg_presets ok");
  return 0;
}
