#undef NDEBUG
#include <algorithm>
#include <array>
#include <cassert>
#include <map>
#include <random>
#include <set>
#include <tuple>
#include <type_traits>
#include <vector>

#include "../../cpp/include/data_structure/multi.hpp"
#include "../../cpp/include/data_structure/wavelet.hpp"
#include "../../cpp/include/graph/graph.hpp"
#include "../../cpp/include/other/offline.hpp"

namespace A = amentorimaru;
static std::mt19937_64 mt(7);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(long long x) { return static_cast<std::size_t>(x); }

struct Max {
  int operator()(int a, int b) const { return std::max(a, b); }
};
struct Min {
  int operator()(int a, int b) const { return std::min(a, b); }
};
struct Add {
  long long operator()(long long a, long long b) const { return a + b; }
};

static void rect(int h, int w, int& x1, int& y1, int& x2, int& y2) {
  x1 = ri(0, h), x2 = ri(0, h), y1 = ri(0, w), y2 = ri(0, w);
  if (x1 > x2) std::swap(x1, x2);
  if (y1 > y2) std::swap(y1, y2);
}

int main() {
  for (int trial = 0; trial < 40; trial++) {
    const int h = ri(1, 9), w = ri(1, 9);
    std::vector<std::vector<int>> g(z(h), std::vector<int>(z(w), 0));
    for (auto& r : g) for (auto& x : r) x = ri(-50, 50);
    A::Fenwick2D<long long> f(h, w);
    A::SegTree2D<int, Max> st(g, Max{}, -1000000);
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) f.add(i, j, g[z(i)][z(j)]);
    std::vector<std::pair<long long, long long>> cand;
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) if (ri(0, 1)) cand.push_back({i * 1000LL, j * 1000LL});
    A::SparseFenwick2D<long long> sf(cand);
    std::map<std::pair<long long, long long>, long long> sv;
    for (int q = 0; q < 100; q++) {
      int x = ri(0, h - 1), y = ri(0, w - 1), v = ri(-50, 50);
      if (ri(0, 1)) {
        f.add(x, y, v - g[z(x)][z(y)]);
        g[z(x)][z(y)] = v;
        st.set(x, y, v);
      }
      if (!cand.empty()) {
        auto p = cand[z(ri(0, static_cast<int>(cand.size()) - 1))];
        sf.add(p.first, p.second, v);
        sv[p] += v;
      }
      int x1, y1, x2, y2;
      rect(h, w, x1, y1, x2, y2);
      long long s = 0;
      int mx = -1000000;
      for (int i = x1; i < x2; i++) for (int j = y1; j < y2; j++) s += g[z(i)][z(j)], mx = std::max(mx, g[z(i)][z(j)]);
      assert(f.sum(x1, y1, x2, y2) == s);
      assert(st.prod(x1, y1, x2, y2) == mx);
      assert(st.get(x, y) == g[z(x)][z(y)]);
      long long X1 = x1 * 1000LL - ri(0, 999), X2 = x2 * 1000LL - ri(0, 999), Y1 = y1 * 1000LL - ri(0, 999), Y2 = y2 * 1000LL - ri(0, 999);
      long long ss = 0;
      for (auto& [p, val] : sv) if (X1 <= p.first && p.first < X2 && Y1 <= p.second && p.second < Y2) ss += val;
      assert(sf.sum(X1, Y1, X2, Y2) == ss);
    }
    A::SparseTable2D<int, Min> sp(g, Min{});
    for (int q = 0; q < 100; q++) {
      int x1, y1, x2, y2;
      rect(h, w, x1, y1, x2, y2);
      if (x1 == x2 || y1 == y2) continue;
      int mn = 1 << 30;
      for (int i = x1; i < x2; i++) for (int j = y1; j < y2; j++) mn = std::min(mn, g[z(i)][z(j)]);
      assert(sp.prod(x1, y1, x2, y2) == mn);
    }
  }
  for (int trial = 0; trial < 40; trial++) {  // RangeTree / KDTree / rectangle_sum / union_area
    const int n = ri(0, 40);
    std::vector<std::pair<long long, long long>> p(z(n));
    std::vector<std::array<long long, 2>> pa(z(n));
    std::vector<std::tuple<long long, long long, long long>> wp;
    for (int i = 0; i < n; i++) {
      p[z(i)] = {ri(-10, 10), ri(-10, 10)};
      pa[z(i)] = {p[z(i)].first, p[z(i)].second};
      wp.push_back({p[z(i)].first, p[z(i)].second, ri(-5, 5)});
    }
    A::RangeTree<long long> rt(p);
    A::KDTree<long long, 2> kd(pa);
    std::vector<std::array<long long, 4>> rects;
    for (int q = 0; q < 50; q++) {
      long long x1 = ri(-11, 11), x2 = ri(-11, 11), y1 = ri(-11, 11), y2 = ri(-11, 11);
      if (x1 > x2) std::swap(x1, x2);
      if (y1 > y2) std::swap(y1, y2);
      rects.push_back({x1, y1, x2, y2});
      std::vector<int> want;
      for (int i = 0; i < n; i++)
        if (x1 <= p[z(i)].first && p[z(i)].first < x2 && y1 <= p[z(i)].second && p[z(i)].second < y2) want.push_back(i);
      auto got = rt.enumerate(x1, y1, x2, y2);
      std::sort(got.begin(), got.end());
      assert(got == want && rt.count(x1, y1, x2, y2) == static_cast<int>(want.size()));
      std::array<long long, 2> qp{ri(-12, 12), ri(-12, 12)};
      auto [id, d] = kd.nearest(qp);
      if (n == 0) {
        assert(id == -1);
      } else {
        long long best = 1LL << 60;
        for (auto& a : pa) best = std::min(best, (a[0] - qp[0]) * (a[0] - qp[0]) + (a[1] - qp[1]) * (a[1] - qp[1]));
        assert(d == best);
        auto& a = pa[z(id)];
        assert((a[0] - qp[0]) * (a[0] - qp[0]) + (a[1] - qp[1]) * (a[1] - qp[1]) == best);
      }
    }
    auto rs = A::rectangle_sum<long long>(wp, rects);
    for (std::size_t q = 0; q < rects.size(); q++) {
      long long s = 0;
      for (auto& [x, y, ww] : wp)
        if (rects[q][0] <= x && x < rects[q][2] && rects[q][1] <= y && y < rects[q][3]) s += ww;
      assert(rs[q] == s);
    }
    std::vector<std::array<long long, 4>> small(rects.begin(), rects.begin() + ri(0, 10));
    std::set<std::pair<long long, long long>> cells;
    for (auto& r : small)
      for (long long x = r[0]; x < r[2]; x++) for (long long y = r[1]; y < r[3]; y++) cells.insert({x, y});
    assert(A::union_area(small) == static_cast<long long>(cells.size()));
  }
  {  // MULTI-11：キー型はそのまま、重みだけ 64 bit で集計（NEXT.md 第2回 4）
    std::vector<int> keys{1, 2}, weights{2000000000, 2000000000};
    A::WeightedWaveletMatrix wm(keys, weights);
    static_assert(std::is_same_v<decltype(wm), A::WeightedWaveletMatrix<int, long long>>);
    assert(wm.sum(0, 2, 0, 3) == 4000000000LL);
    A::WeightedWaveletMatrix<int, long long> wm2(keys, weights);
    assert(wm2.sum(0, 2, 0, 3) == 4000000000LL && wm2.kth_smallest_sum(0, 2, 2) == 4000000000LL);
    std::vector<double> dw{0.5, 0.25};
    A::WeightedWaveletMatrix wd(keys, dw);
    static_assert(std::is_same_v<decltype(wd), A::WeightedWaveletMatrix<int, double>>);
    assert(wd.sum(0, 2, 0, 3) == 0.75);
    // 同じキーの中では元の位置が前のものから取る（review-round2）
    A::WeightedWaveletMatrix tie(std::vector<int>{1, 1}, std::vector<int>{9, 2});
    assert(tie.kth_smallest_sum(0, 2, 1) == 9 && tie.kth_smallest_sum(1, 2, 1) == 2 && tie.kth_smallest_sum(0, 2, 2) == 11);
    // 負の重み・重複キー・空区間・k 個の重み和を愚直解と比較（int の重みを渡し long long で集計）
    for (int t = 0; t < 200; t++) {
      const int n = ri(0, 30);
      std::vector<int> ks(z(n)), ws(z(n));
      for (auto& x : ks) x = ri(-3, 3);
      for (auto& x : ws) x = ri(0, 1) ? 2000000000 - ri(0, 5) : -2000000000 + ri(0, 5);
      A::WeightedWaveletMatrix w3(ks, ws);
      for (int q = 0; q < 30; q++) {
        int l = ri(0, n), r = ri(0, n), lo = ri(-4, 4), hi = ri(-4, 4);
        if (l > r) std::swap(l, r);
        long long want = 0;
        int cnt = 0;
        for (int i = l; i < r; i++)
          if (lo <= ks[z(i)] && ks[z(i)] < hi) want += ws[z(i)], cnt++;
        assert(w3.sum(l, r, lo, hi) == want && w3.count(l, r, lo, hi) == cnt);
        // キーの昇順、同じキーは元の位置の順（安定整列）に並べた先頭 k 個。k はキーの途中で切ってもよい
        std::vector<std::pair<int, long long>> pr;
        for (int i = l; i < r; i++) pr.push_back({ks[z(i)], ws[z(i)]});
        std::stable_sort(pr.begin(), pr.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
        int k = ri(0, r - l);
        long long ks2 = 0;
        for (int i = 0; i < k; i++) ks2 += pr[z(i)].second;
        assert(w3.kth_smallest_sum(l, r, k) == ks2);
      }
    }
  }
  for (int trial = 0; trial < 60; trial++) {  // MULTI-07..12
    const int n = ri(0, 40);
    std::vector<int> v(z(n));
    std::vector<long long> wt(z(n));
    for (auto& x : v) x = ri(-6, 6);
    for (auto& x : wt) x = ri(-9, 9);
    A::RangeFrequency<int> rf(v);
    A::WaveletMatrix<int> wm(v);
    A::WeightedWaveletMatrix<int, long long> ww(v, wt);
    std::vector<std::pair<int, int>> qs;
    A::BitVector bv(n);
    std::vector<int> bits(z(n));
    for (int i = 0; i < n; i++) if ((bits[z(i)] = ri(0, 1))) bv.set(i);
    bv.build();
    for (int i = 0; i <= n; i++) {
      int c = 0;
      for (int j = 0; j < i; j++) c += bits[z(j)];
      assert(bv.rank1(i) == c && bv.rank0(i) == i - c);
      if (i < n) assert(bv.access(i) == static_cast<bool>(bits[z(i)]));
    }
    for (int k = 0, c1 = 0, c0 = 0; k < n; k++) {
      if (bits[z(k)]) assert(bv.select1(c1++) == k);
      else assert(bv.select0(c0++) == k);
      if (k == n - 1) assert(bv.select1(c1) == -1 && bv.select0(c0) == -1);
    }
    for (int i = 0; i < n; i++) assert(wm.access(i) == v[z(i)]);
    for (int q = 0; q < 60; q++) {
      int l = ri(0, n), r = ri(0, n);
      if (l > r) std::swap(l, r);
      qs.push_back({l, r});
      std::vector<int> s(v.begin() + l, v.begin() + r);
      std::vector<long long> sw;
      std::vector<std::pair<int, long long>> pr;
      for (int i = l; i < r; i++) pr.push_back({v[z(i)], wt[z(i)]});
      std::sort(s.begin(), s.end());
      int x = ri(-7, 7), lo = ri(-7, 7), hi = ri(-7, 7);
      assert(rf.count(l, r, x) == static_cast<int>(std::count(s.begin(), s.end(), x)));
      int cnt = 0;
      long long ws = 0;
      for (auto [val, wv] : pr) if (lo <= val && val < hi) cnt++, ws += wv;
      assert(wm.range_freq(l, r, lo, hi) == cnt);
      assert(ww.count(l, r, lo, hi) == cnt && ww.sum(l, r, lo, hi) == ws);
      if (l < r) {
        int k = ri(0, r - l - 1);
        assert(wm.kth_smallest(l, r, k) == s[z(k)] && wm.kth_largest(l, r, k) == s[s.size() - 1 - z(k)]);
      }
      auto pv = wm.prev_value(l, r, x);
      auto it = std::lower_bound(s.begin(), s.end(), x);
      assert(pv.has_value() == (it != s.begin()));
      if (pv) assert(*pv == *std::prev(it));
      auto nv = wm.next_value(l, r, x);
      assert(nv.has_value() == (it != s.end()));
      if (nv) assert(*nv == *it);
      // 小さい方から k 個の重み和: 同値の中の選び方は段 0 の並び（元の位置順）に従う。値が全て異なる部分だけ比べる代わりに
      // 合計と、値の境界で切れる k だけ確かめる
      std::stable_sort(pr.begin(), pr.end(), [](auto& a, auto& b) { return a.first < b.first; });
      long long pre = 0;
      for (int k = 0; k <= r - l; k++) {
        if (k == 0 || k == r - l || pr[z(k - 1)].first != pr[z(k)].first) assert(ww.kth_smallest_sum(l, r, k) == pre);
        if (k < r - l) pre += pr[z(k)].second;
      }
    }
    auto dc = A::distinct_count(v, qs);
    for (std::size_t q = 0; q < qs.size(); q++) {
      std::set<int> st(v.begin() + qs[q].first, v.begin() + qs[q].second);
      assert(dc[q] == static_cast<int>(st.size()));
    }
  }
  {  // MULTI-12
    A::DynamicWaveletMatrix<5> dw;
    std::vector<unsigned long long> ref;
    for (int q = 0; q < 3000; q++) {
      int op = ri(0, 3);
      unsigned long long x = mt() % 32;
      const int n = static_cast<int>(ref.size());
      if (op <= 1 || n == 0) {
        int i = ri(0, n);
        dw.insert(i, x);
        ref.insert(ref.begin() + i, x);
      } else if (op == 2) {
        int i = ri(0, n - 1);
        dw.erase(i);
        ref.erase(ref.begin() + i);
      } else {
        int i = ri(0, n - 1);
        dw.set(i, x);
        ref[z(i)] = x;
      }
      const int m = static_cast<int>(ref.size());
      assert(dw.size() == m);
      if (m == 0) continue;
      int i = ri(0, m - 1);
      assert(dw.access(i) == ref[z(i)]);
      int l = ri(0, m), r = ri(0, m);
      if (l > r) std::swap(l, r);
      std::vector<unsigned long long> s(ref.begin() + l, ref.begin() + r);
      std::sort(s.begin(), s.end());
      if (l < r) {
        int k = ri(0, r - l - 1);
        assert(dw.kth_smallest(l, r, k) == s[z(k)]);
      }
      unsigned long long lo = mt() % 33, hi = mt() % 33;
      int c = 0;
      for (auto y : s) c += lo <= y && y < hi;
      assert(dw.range_freq(l, r, lo, hi) == c);
      assert(dw.rank(r, x) == static_cast<int>(std::count(ref.begin(), ref.begin() + r, x)));
    }
  }
  for (int trial = 0; trial < 30; trial++) {  // OFF-01..05
    const int n = ri(1, 50);
    std::vector<long long> v(z(n));
    for (auto& x : v) x = ri(0, 5);
    A::SqrtDecomposition<long long, Add> sq(v, Add{}, 0);
    for (int q = 0; q < 100; q++) {
      int i = ri(0, n - 1);
      v[z(i)] = ri(0, 5);
      sq.set(i, v[z(i)]);
      int l = ri(0, n), r = ri(0, n);
      if (l > r) std::swap(l, r);
      long long s = 0;
      for (int k = l; k < r; k++) s += v[z(k)];
      assert(sq.prod(l, r) == s);
    }
    // 区間の異なる値の個数を Mo / Hilbert Mo / rollback Mo で
    std::vector<std::pair<int, int>> qs;
    for (int q = 0; q < 60; q++) {
      int l = ri(0, n), r = ri(0, n);
      if (l > r) std::swap(l, r);
      qs.push_back({l, r});
    }
    auto want = A::distinct_count(v, qs);
    for (int hil = 0; hil < 2; hil++) {
      A::Mo mo(n, hil == 1);
      for (auto [l, r] : qs) mo.add(l, r);
      std::vector<int> cnt(6, 0), ans(qs.size(), -1);
      int kinds = 0;
      auto add = [&](int i) { kinds += cnt[z(v[z(i)])]++ == 0; };
      auto del = [&](int i) { kinds -= --cnt[z(v[z(i)])] == 0; };
      mo.run(add, del, [&](int qi) { ans[z(qi)] = kinds; });
      assert(ans == want);
    }
    {
      A::RollbackMo mo(n);
      for (auto [l, r] : qs) mo.add(l, r);
      std::vector<int> cnt(6, 0), ans(qs.size(), -1), hist, marks;
      int kinds = 0;
      auto add = [&](int i) {
        kinds += cnt[z(v[z(i)])]++ == 0;
        hist.push_back(static_cast<int>(v[z(i)]));
      };
      mo.run(add, add, [&] { marks.push_back(static_cast<int>(hist.size())); },
             [&] {
               while (static_cast<int>(hist.size()) > marks.back()) kinds -= --cnt[z(hist.back())] == 0, hist.pop_back();
               marks.pop_back();
             },
             [&](int qi) { ans[z(qi)] = kinds; });
      assert(ans == want && hist.empty() && marks.empty());
    }
    {  // 更新付き: 区間和
      std::vector<std::pair<int, long long>> ups;  // 位置, 新しい値
      std::vector<long long> cur = v, init = v;
      A::MoWithUpdates mo(n);
      std::vector<long long> wantq;
      for (int q = 0; q < 60; q++) {
        if (ri(0, 1)) {
          int i = ri(0, n - 1);
          long long x = ri(0, 9);
          ups.push_back({i, x});
          cur[z(i)] = x;
        } else {
          int l = ri(0, n), r = ri(0, n);
          if (l > r) std::swap(l, r);
          mo.add_query(l, r, static_cast<int>(ups.size()));
          long long s = 0;
          for (int k = l; k < r; k++) s += cur[z(k)];
          wantq.push_back(s);
        }
      }
      std::vector<long long> a = init, ans(wantq.size(), -1);
      long long sum = 0;
      mo.run([&](int i) { sum += a[z(i)]; }, [&](int i) { sum -= a[z(i)]; },
             [&](int k, int L, int R) {
               auto& [i, x] = ups[z(k)];
               if (L <= i && i < R) sum += x - a[z(i)];
               std::swap(a[z(i)], x);
             },
             [&](int qi) { ans[z(qi)] = sum; });
      assert(ans == wantq);
    }
    {  // 木上の Mo: パス上の異なる値の個数
      A::Graph<int> tr(n);
      std::vector<int> par(z(n), -1);
      for (int i = 1; i < n; i++) par[z(i)] = ri(0, i - 1), tr.add_undirected_edge(i, par[z(i)]);
      A::TreeMo mo(tr, 0);
      std::vector<std::pair<int, int>> pq;
      for (int q = 0; q < 40; q++) pq.push_back({ri(0, n - 1), ri(0, n - 1)}), mo.add(pq.back().first, pq.back().second);
      std::vector<int> cnt(6, 0), ans(pq.size(), -1);
      std::vector<char> on(z(n), 0);
      int kinds = 0;
      mo.run(
          [&](int u) {
            if ((on[z(u)] ^= 1)) kinds += cnt[z(v[z(u)])]++ == 0;
            else kinds -= --cnt[z(v[z(u)])] == 0;
          },
          [&](int qi) { ans[z(qi)] = kinds; });
      for (std::size_t q = 0; q < pq.size(); q++) {
        auto [a, b] = pq[q];
        std::vector<int> da, db;
        for (int x = a; x >= 0; x = par[z(x)]) da.push_back(x);
        for (int x = b; x >= 0; x = par[z(x)]) db.push_back(x);
        std::set<int> sa(da.begin(), da.end());
        int w = -1;
        for (int x : db) if (sa.count(x)) { w = x; break; }
        std::set<long long> kindset;
        for (int x : da) { kindset.insert(v[z(x)]); if (x == w) break; }
        for (int x : db) { if (x == w) break; kindset.insert(v[z(x)]); }
        assert(ans[q] == static_cast<int>(kindset.size()));
      }
    }
  }
  for (int trial = 0; trial < 30; trial++) {  // OFF-06..10
    const int n = ri(1, 12), t = ri(0, 20);
    std::vector<std::pair<int, int>> es;
    for (int i = 0; i < t; i++) es.push_back({ri(0, n - 1), ri(0, n - 1)});
    std::vector<std::pair<int, int>> qs;
    for (int i = 0; i < 15; i++) qs.push_back({ri(0, n - 1), ri(0, n - 1)});
    std::vector<int> par;
    auto find = [&](auto&& self, int x) -> int { return par[z(x)] == x ? x : par[z(x)] = self(self, par[z(x)]); };
    auto res = A::parallel_binary_search(
        static_cast<int>(qs.size()), t, [&] { par.assign(z(n), 0); for (int i = 0; i < n; i++) par[z(i)] = i; },
        [&](int k) { par[z(find(find, es[z(k)].first))] = find(find, es[z(k)].second); },
        [&](int i) { return find(find, qs[z(i)].first) == find(find, qs[z(i)].second); });
    for (std::size_t i = 0; i < qs.size(); i++) {
      par.assign(z(n), 0);
      for (int k = 0; k < n; k++) par[z(k)] = k;
      int want = t + 1;
      for (int k = 0; k <= t; k++) {
        if (k > 0) par[z(find(find, es[z(k - 1)].first))] = find(find, es[z(k - 1)].second);
        if (find(find, qs[i].first) == find(find, qs[i].second)) { want = k; break; }
      }
      assert(res[i] == want);
    }
    std::vector<std::array<int, 3>> pts(z(ri(0, 40)));
    for (auto& p : pts) p = {ri(0, 3), ri(0, 3), ri(0, 3)};
    auto dc = A::dominance_count_3d(pts);
    for (std::size_t i = 0; i < pts.size(); i++) {
      int c = 0;
      for (std::size_t j = 0; j < pts.size(); j++)
        c += j != i && pts[j][0] <= pts[i][0] && pts[j][1] <= pts[i][1] && pts[j][2] <= pts[i][2];
      assert(dc[i] == c);
    }
    int calls = 0;
    A::cdq(ri(0, 20), [&](int l, int m, int r) { assert(l < m && m < r); calls++; });
    // 時間軸 Segment Tree: 各時刻の有効な値の和
    const int T = ri(1, 20);
    A::TimelineSegTree<int> ts(T);
    std::vector<long long> want(z(T), 0);
    std::vector<std::pair<int, int>> ivs;
    for (int k = 0; k < 15; k++) {
      int l = ri(0, T), r = ri(0, T), x = ri(1, 9);
      if (l > r) std::swap(l, r);
      ts.add(l, r, x);
      for (int i = l; i < r; i++) want[z(i)] += x;
      ivs.push_back({l, r});
    }
    std::vector<int> stk;
    long long cur = 0;
    std::vector<long long> got(z(T), -1);
    ts.run([&](int x) { stk.push_back(x), cur += x; }, [&] { cur -= stk.back(), stk.pop_back(); }, [&](int i) { got[z(i)] = cur; });
    assert(got == want && stk.empty());
    // 平面走査
    int best = 0;
    for (int x = 0; x < T; x++) {
      int c = 0;
      for (auto [l, r] : ivs) c += l <= x && x < r;
      best = std::max(best, c);
    }
    auto [mo, at] = A::max_overlap(ivs);
    assert(mo == best);
    if (best > 0) {
      int c = 0;
      for (auto [l, r] : ivs) c += l <= at && at < r;
      assert(c == best);
    }
  }
  {  // Hilbert 順序は全単射で、隣り合う順位はマンハッタン距離 1
    const int b = 4;
    std::vector<std::pair<int, int>> pos(256);
    std::set<std::uint64_t> seen;
    for (int x = 0; x < 16; x++) for (int y = 0; y < 16; y++) {
      auto d = A::hilbert_order(static_cast<std::uint64_t>(x), static_cast<std::uint64_t>(y), b);
      assert(d < 256 && seen.insert(d).second);
      pos[z(static_cast<long long>(d))] = {x, y};
    }
    for (int i = 0; i + 1 < 256; i++) assert(std::abs(pos[z(i)].first - pos[z(i + 1)].first) + std::abs(pos[z(i)].second - pos[z(i + 1)].second) == 1);
  }
  return 0;
}
