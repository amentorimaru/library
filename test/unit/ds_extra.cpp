#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <deque>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../cpp/include/data_structure/collections.hpp"
#include "../../cpp/include/data_structure/segtree_extra.hpp"
#include "../../cpp/include/data_structure/sequence.hpp"
#include "../../cpp/include/graph/dsu_extra.hpp"

namespace A = amentorimaru;

static std::mt19937_64 mt(23);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(long long x) { return static_cast<std::size_t>(x); }

// 素朴な連結判定
struct Naive {
  std::vector<int> c;
  explicit Naive(int n) : c(z(n)) { std::iota(c.begin(), c.end(), 0); }
  void merge(int a, int b) {
    int x = c[z(a)], y = c[z(b)];
    for (auto& v : c) if (v == y) v = x;
  }
  bool same(int a, int b) const { return c[z(a)] == c[z(b)]; }
  int size(int a) const { return static_cast<int>(std::count(c.begin(), c.end(), c[z(a)])); }
};

struct Add {
  long long operator()(long long a, long long b) const { return a + b; }
};
struct Mat {
  long long a, b;  // x ↦ a x + b（非可換）
};
static const long long P = 998244353;
struct Comp {
  Mat operator()(const Mat& f, const Mat& g) const { return {f.a * g.a % P, (g.a * f.b + g.b) % P}; }  // f の後に g
};

int main() {
  for (int trial = 0; trial < 100; trial++) {
    const int n = ri(1, 9);
    {  // UF-04 / UF-05
      A::PartiallyPersistentDSU pd(n);
      A::PersistentDSU per(n);
      std::vector<Naive> hist{Naive(n)};
      std::vector<Naive> vers{Naive(n)};
      for (int q = 0; q < 20; q++) {
        int a = ri(0, n - 1), b = ri(0, n - 1);
        pd.merge(a, b);
        Naive x = hist.back();
        x.merge(a, b);
        hist.push_back(x);
        int ver = ri(0, per.versions() - 1);
        int nv = per.merge(ver, a, b);
        Naive y = vers[z(ver)];
        y.merge(a, b);
        vers.push_back(y);
        assert(nv == static_cast<int>(vers.size()) - 1);
      }
      for (int t = 0; t <= pd.now(); t++)
        for (int a = 0; a < n; a++) {
          assert(pd.size(a, t) == hist[z(t)].size(a));
          for (int b = 0; b < n; b++) assert(pd.same(a, b, t) == hist[z(t)].same(a, b));
        }
      for (int v = 0; v < per.versions(); v++)
        for (int a = 0; a < n; a++) {
          assert(per.size(v, a) == vers[z(v)].size(a));
          for (int b = 0; b < n; b++) assert(per.same(v, a, b) == vers[z(v)].same(a, b));
        }
    }
    {  // UF-06
      A::RangeParallelDSU rp(n);
      Naive nv(n);
      int calls = 0;
      for (int q = 0; q < 10; q++) {
        int len = ri(0, n), a = ri(0, n - len), b = ri(0, n - len);
        int before = 0;
        for (int i = 0; i < len; i++) if (!nv.same(a + i, b + i)) before++;
        for (int i = 0; i < len; i++) nv.merge(a + i, b + i);
        rp.merge(a, b, len, [&](int x, int y) {
          (void)x, (void)y;
          calls++;
        });
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) assert(rp.same(u, v) == nv.same(u, v));
        (void)before;
      }
      std::set<int> comps;
      for (int u = 0; u < n; u++) comps.insert(nv.c[z(u)]);
      assert(rp.count() == static_cast<int>(comps.size()) && calls == n - rp.count());
    }
    {  // UF-07
      std::vector<std::pair<int, int>> es;
      for (int i = 0; i < 12; i++) es.push_back({ri(0, n - 1), ri(0, n - 1)});
      A::UnionFindTree uft(n, es);
      for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
        int want = u == v ? -1 : -2;
        if (u != v) {
          Naive x(n);
          for (std::size_t i = 0; i < es.size(); i++) {
            x.merge(es[i].first, es[i].second);
            if (x.same(u, v)) { want = static_cast<int>(i); break; }
          }
        }
        assert(uft.first_time(u, v) == want);
      }
    }
    {  // UF-08
      std::vector<std::tuple<int, int, int>> ops;
      std::multiset<std::pair<int, int>> cur;
      std::vector<std::vector<std::pair<int, int>>> snapshots;
      for (int q = 0; q < 30; q++) {
        int t = ri(0, 2);
        if (t == 1 && cur.empty()) t = 0;
        if (t == 0) {
          int a = ri(0, n - 1), b = ri(0, n - 1);
          ops.push_back({0, a, b});
          cur.insert({std::min(a, b), std::max(a, b)});
        } else if (t == 1) {
          auto it = cur.begin();
          std::advance(it, ri(0, static_cast<int>(cur.size()) - 1));
          ops.push_back({1, it->second, it->first});
          cur.erase(it);
        } else {
          ops.push_back({2, ri(0, n - 1), ri(0, n - 1)});
        }
        snapshots.push_back({cur.begin(), cur.end()});
      }
      int answered = 0;
      A::offline_dynamic_connectivity(n, ops, [&](int i, A::RollbackDSU& d) {
        Naive x(n);
        for (auto [a, b] : snapshots[z(i)]) x.merge(a, b);
        auto [t, u, v] = ops[z(i)];
        assert(t == 2 && d.same(u, v) == x.same(u, v));
        answered++;
      });
      int want = 0;
      for (auto& o : ops) want += std::get<0>(o) == 2;
      assert(answered == want);
    }
  }
  {  // QUEUE-04
    A::SWAGDeque<Mat, Comp> d(Comp{}, Mat{1, 0});
    std::deque<Mat> ref;
    for (int q = 0; q < 3000; q++) {
      int op = ri(0, 3);
      Mat m{ri(1, 9), ri(0, 9)};
      if (op == 0) d.push_front(m), ref.push_front(m);
      else if (op == 1) d.push_back(m), ref.push_back(m);
      else if (!ref.empty()) {
        if (op == 2) assert(d.front().a == ref.front().a), d.pop_front(), ref.pop_front();
        else assert(d.back().b == ref.back().b), d.pop_back(), ref.pop_back();
      }
      Mat f{1, 0};
      for (auto& x : ref) f = Comp{}(f, x);
      Mat g = d.fold();
      assert(g.a == f.a && g.b == f.b && d.size() == ref.size());
    }
  }
  {  // QUEUE-05 / 07 / 08 / 09 / 13
    A::ErasableHeap<int> eh;
    A::DoubleEndedPQ<int> dq;
    A::MedianKeeper<long long> mk;
    A::TopKSum<long long> tk(3);
    A::OrderedMultiset<int> om;
    std::multiset<int> ref;
    for (int q = 0; q < 5000; q++) {
      int x = ri(-20, 20);
      if (ref.empty() || ri(0, 2)) {
        eh.push(x), dq.push(x), mk.insert(x), tk.insert(x), om.insert(x), ref.insert(x);
      } else {
        auto it = ref.begin();
        std::advance(it, ri(0, static_cast<int>(ref.size()) - 1));
        int y = *it;
        ref.erase(it);
        eh.erase(y), mk.erase(y), tk.erase(y);
        assert(om.erase(y));
        // dq は端の削除のみ
        if (ri(0, 1)) {
          // 両端の一方を取り除いて ref と同期（y を戻す）
        }
        ref.insert(y);
        eh.push(y), mk.insert(y), tk.insert(y), om.insert(y);
        if (ri(0, 1)) {
          int mn = *ref.begin();
          assert(dq.min() == mn);
          dq.pop_min();
          ref.erase(ref.begin());
          eh.erase(mn), mk.erase(mn), tk.erase(mn), om.erase(mn);
        } else {
          int mx = *ref.rbegin();
          assert(dq.max() == mx);
          dq.pop_max();
          ref.erase(std::prev(ref.end()));
          eh.erase(mx), mk.erase(mx), tk.erase(mx), om.erase(mx);
        }
      }
      assert(eh.size() == ref.size() && om.size() == static_cast<int>(ref.size()) && dq.size() == ref.size());
      if (ref.empty()) continue;
      assert(eh.top() == *ref.rbegin() && dq.min() == *ref.begin() && dq.max() == *ref.rbegin());
      std::vector<int> v(ref.begin(), ref.end());
      long long med = v[(v.size() - 1) / 2], s = 0;
      for (int a : v) s += std::abs(a - med);
      assert(mk.median() == med && mk.abs_sum() == s);
      long long top = 0;
      for (std::size_t i = 0; i < std::min<std::size_t>(3, v.size()); i++) top += v[v.size() - 1 - i];
      assert(tk.sum() == top);
      int k = ri(0, static_cast<int>(v.size()) - 1);
      assert(om.kth(k) == v[z(k)]);
      int y = ri(-21, 21);
      assert(om.count_less(y) == static_cast<int>(std::lower_bound(v.begin(), v.end(), y) - v.begin()));
      assert(om.count(y) == static_cast<int>(ref.count(y)));
    }
  }
  {  // QUEUE-06
    A::LeftistHeap<int> lh;
    std::vector<int> roots;
    std::vector<std::multiset<int>> ref;
    for (int q = 0; q < 3000; q++) {
      int op = ri(0, 3);
      if (op == 0 || roots.empty()) {
        int x = ri(0, 100);
        roots.push_back(lh.make(x));
        ref.push_back({x});
      } else if (op == 1 && roots.size() >= 2) {
        std::size_t i = z(ri(0, static_cast<int>(roots.size()) - 1)), j = z(ri(0, static_cast<int>(roots.size()) - 1));
        if (i == j) continue;
        roots[i] = lh.meld(roots[i], roots[j]);
        ref[i].insert(ref[j].begin(), ref[j].end());
        roots.erase(roots.begin() + static_cast<long>(j));
        ref.erase(ref.begin() + static_cast<long>(j));
      } else if (op == 2) {
        std::size_t i = z(ri(0, static_cast<int>(roots.size()) - 1));
        int x = ri(0, 100);
        roots[i] = lh.push(roots[i], x);
        ref[i].insert(x);
      } else {
        std::size_t i = z(ri(0, static_cast<int>(roots.size()) - 1));
        assert(lh.top(roots[i]) == *ref[i].begin());
        roots[i] = lh.pop(roots[i]);
        ref[i].erase(ref[i].begin());
        if (ref[i].empty()) {
          assert(roots[i] == -1);
          roots.erase(roots.begin() + static_cast<long>(i));
          ref.erase(ref.begin() + static_cast<long>(i));
        }
      }
      for (std::size_t i = 0; i < roots.size(); i++) assert(lh.top(roots[i]) == *ref[i].begin());
    }
  }
  {  // QUEUE-10 / 11 / 12 / 14
    A::IntervalSet<int> is;
    A::IntervalMap<int, int> im(0, 30, 0);
    A::DynamicMex dm(10);
    A::IntegerSet iset(200);
    std::vector<char> cov(30, 0);
    std::vector<int> col(30, 0), cnt(25, 0);
    std::set<int> iref;
    for (int q = 0; q < 3000; q++) {
      int l = ri(0, 30), r = ri(0, 30);
      if (l > r) std::swap(l, r);
      if (ri(0, 1)) {
        is.insert(l, r);
        for (int i = l; i < r; i++) cov[z(i)] = 1;
      } else {
        is.erase(l, r);
        for (int i = l; i < r; i++) cov[z(i)] = 0;
      }
      int total = 0;
      for (int i = 0; i < 30; i++) total += cov[z(i)];
      assert(is.covered() == total);
      for (int i = 0; i < 30; i++) assert(is.contains(i) == static_cast<bool>(cov[z(i)]));
      auto iv = is.intervals();
      for (std::size_t i = 0; i + 1 < iv.size(); i++) assert(iv[i].second < iv[i + 1].first);
      int x = ri(0, 29), nf = x;
      while (nf < 30 && cov[z(nf)]) nf++;
      if (nf < 30) assert(is.next_free(x) == nf);
      // IntervalMap
      int c = ri(0, 3);
      std::vector<int> over(30, -1);
      im.assign(l, r, c, [&](int a, int b, int old) {
        for (int i = a; i < b; i++) assert(col[z(i)] == old), over[z(i)] = old;
      });
      for (int i = l; i < r; i++) assert(over[z(i)] == col[z(i)]), col[z(i)] = c;
      for (int i = 0; i < 30; i++) assert(im.get(i) == col[z(i)]);
      auto segs = im.segments(0, 30);
      int pos = 0;
      for (std::size_t i = 0; i < segs.size(); i++) {
        auto [a, b, v] = segs[i];
        assert(a == pos && a < b);
        for (int k = a; k < b; k++) assert(col[z(k)] == v);
        if (i > 0) assert(std::get<2>(segs[i - 1]) != v);  // 隣接同色は併合済み
        pos = b;
      }
      assert(pos == 30);
      // DynamicMex
      int y = ri(-2, 12);
      if (ri(0, 1)) dm.insert(y), cnt[z(y + 5)]++;
      else if (cnt[z(y + 5)] > 0) dm.erase(y), cnt[z(y + 5)]--;
      int mex = 0;
      while (mex < 10 && cnt[z(mex + 5)] > 0) mex++;
      assert(dm.mex() == mex);
      // IntegerSet
      int w = ri(0, 199);
      if (ri(0, 1)) assert(iset.insert(w) == iref.insert(w).second);
      else assert(iset.erase(w) == (iref.erase(w) == 1));
      int qx = ri(-5, 205);
      auto it = iref.lower_bound(qx);
      assert(iset.next(qx) == (it == iref.end() ? -1 : *it));
      auto jt = iref.upper_bound(qx);
      assert(iset.prev(qx) == (jt == iref.begin() ? -1 : *std::prev(jt)));
      assert(iset.size() == static_cast<int>(iref.size()));
    }
  }
  for (int trial = 0; trial < 50; trial++) {
    const int n = ri(1, 40);
    {  // SEG-08 / 09 / 13 / 15 / 16
      std::vector<int> bits(z(n));
      for (auto& b : bits) b = ri(0, 1);
      A::FlipInversion fi(bits);
      std::vector<long long> v(z(n)), g(z(n));
      for (auto& x : v) x = ri(-20, 20);
      for (auto& x : g) x = ri(0, 12);
      A::RangeGcd<long long> rg(g);
      A::SegTreeBeats bt(v);
      for (int q = 0; q < 200; q++) {
        int l = ri(0, n), r = ri(0, n);
        if (l > r) std::swap(l, r);
        int op = ri(0, 4);
        long long x = ri(-20, 20);
        if (op == 0) {
          fi.flip(l, r);
          for (int i = l; i < r; i++) bits[z(i)] ^= 1;
          bt.chmin(l, r, x);
          for (int i = l; i < r; i++) v[z(i)] = std::min(v[z(i)], x);
        } else if (op == 1) {
          bt.chmax(l, r, x);
          for (int i = l; i < r; i++) v[z(i)] = std::max(v[z(i)], x);
        } else if (op == 2) {
          bt.add(l, r, x);
          for (int i = l; i < r; i++) v[z(i)] += x;
        } else if (op == 3 && n > 0) {
          int i = ri(0, n - 1);
          g[z(i)] = ri(0, 12);
          rg.set(i, g[z(i)]);
        }
        long long inv = 0, ones = 0, s = 0, mx = -(1LL << 60), mn = 1LL << 60, gg = 0;
        for (int i = l; i < r; i++) {
          ones += bits[z(i)];
          for (int j = i + 1; j < r; j++) inv += bits[z(i)] && !bits[z(j)];
          s += v[z(i)], mx = std::max(mx, v[z(i)]), mn = std::min(mn, v[z(i)]);
          gg = std::gcd(gg, g[z(i)]);
        }
        assert(fi.inversions(l, r) == inv && fi.ones(l, r) == ones);
        assert(rg.gcd(l, r) == gg);
        assert(bt.sum(l, r) == s);
        if (l < r) assert(bt.max(l, r) == mx && bt.min(l, r) == mn);
      }
      std::vector<Mat> ms(z(n));
      for (auto& m : ms) m = Mat{ri(1, 9), ri(0, 9)};
      A::DisjointSparseTable<Mat, Comp> ds(ms, Comp{});
      std::vector<int> a(z(n));
      for (auto& x : a) x = ri(0, 5);
      A::LinearRmq<int> lr(a);
      for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) {
        Mat f = ms[z(l)];
        for (int i = l + 1; i < r; i++) f = Comp{}(f, ms[z(i)]);
        Mat h = ds.prod(l, r);
        assert(h.a == f.a && h.b == f.b);
        int arg = l;
        for (int i = l; i < r; i++) if (a[z(i)] < a[z(arg)]) arg = i;
        assert(lr.argmin(l, r) == arg);
      }
    }
    {  // SEG-11 / 12
      A::DynamicSegTree<long long, Add> dt(-1000000000000LL, 1000000000000LL, Add{}, 0);
      std::map<long long, long long> ref;
      std::vector<long long> init(z(n));
      for (auto& x : init) x = ri(0, 9);
      A::PersistentSegTree<long long, Add> ps(init, Add{}, 0);
      std::vector<std::vector<long long>> vers{init};
      for (int q = 0; q < 100; q++) {
        long long i = static_cast<long long>(mt() % 2000000000000ULL) - 1000000000000LL;
        if (ri(0, 1) && !ref.empty()) i = std::next(ref.begin(), ri(0, static_cast<int>(ref.size()) - 1))->first;
        long long x = ri(-9, 9);
        dt.set(i, x), ref[i] = x;
        long long l = static_cast<long long>(mt() % 2000000000000ULL) - 1000000000000LL, r = static_cast<long long>(mt() % 2000000000000ULL) - 1000000000000LL;
        if (l > r) std::swap(l, r);
        long long s = 0;
        for (auto& [k, val] : ref) if (l <= k && k < r) s += val;
        assert(dt.prod(l, r) == s && dt.get(i) == x);
        int ver = ri(0, ps.versions() - 1), p = ri(0, n - 1);
        int nv = ps.set(ver, p, x);
        auto cur = vers[z(ver)];
        cur[z(p)] = x;
        vers.push_back(cur);
        assert(nv == static_cast<int>(vers.size()) - 1);
        int qv = ri(0, ps.versions() - 1), ql = ri(0, n), qr = ri(0, n);
        if (ql > qr) std::swap(ql, qr);
        long long want = 0;
        for (int k = ql; k < qr; k++) want += vers[z(qv)][z(k)];
        assert(ps.prod(qv, ql, qr) == want);
      }
    }
  }
  {  // SEQ-01 / 02: 区間 affine・反転・非可換な積（関数合成）
    struct S {
      Mat f;
      int len;
    };
    auto op = [](const S& a, const S& b) { return S{Comp{}(a.f, b.f), a.len + b.len}; };
    // 作用: 各要素の関数の b に c を足す（a は不変）… 合成の b 部分は Σ 依存なので、ここでは「全関数を恒等へ置換」を作用にする
    auto mapping = [](int f, const S& x) { return f ? S{Mat{1, 0}, x.len} : x; };
    auto composition = [](int f, int g) { return f | g; };
    for (int trial = 0; trial < 30; trial++) {
      std::vector<S> init;
      std::vector<Mat> ref;
      for (int i = ri(0, 10); i-- > 0;) {
        Mat m{ri(1, 9), ri(0, 9)};
        init.push_back({m, 1});
        ref.push_back(m);
      }
      auto t = A::make_treap(init, op, S{Mat{1, 0}, 0}, mapping, composition, 0);
      for (int q = 0; q < 300; q++) {
        const int n = static_cast<int>(ref.size());
        int kind = ri(0, 4);
        if (kind == 0) {
          int i = ri(0, n);
          Mat m{ri(1, 9), ri(0, 9)};
          t.insert(i, {m, 1});
          ref.insert(ref.begin() + i, m);
        } else if (kind == 1 && n > 0) {
          int i = ri(0, n - 1);
          t.erase(i);
          ref.erase(ref.begin() + i);
        } else if (kind == 2) {
          int l = ri(0, n), r = ri(0, n);
          if (l > r) std::swap(l, r);
          t.reverse(l, r);
          std::reverse(ref.begin() + l, ref.begin() + r);
        } else if (kind == 3) {
          int l = ri(0, n), r = ri(0, n);
          if (l > r) std::swap(l, r);
          if (ri(0, 3) == 0) {
            t.apply(l, r, 1);
            for (int i = l; i < r; i++) ref[z(i)] = Mat{1, 0};
          }
        } else if (n > 0) {
          int i = ri(0, n - 1);
          Mat m{ri(1, 9), ri(0, 9)};
          t.set(i, {m, 1});
          ref[z(i)] = m;
        }
        const int m = static_cast<int>(ref.size());
        assert(t.size() == m);
        int l = ri(0, m), r = ri(0, m);
        if (l > r) std::swap(l, r);
        Mat f{1, 0};
        for (int i = l; i < r; i++) f = Comp{}(f, ref[z(i)]);
        S got = t.prod(l, r);
        assert(got.f.a == f.a && got.f.b == f.b && got.len == r - l);
      }
      auto all = t.to_vector();
      assert(all.size() == ref.size());
      for (std::size_t i = 0; i < all.size(); i++) assert(all[i].f.a == ref[i].a && all[i].f.b == ref[i].b);
    }
  }
  {  // SEQ-03
    A::SplayMap<int, int> sm;
    std::map<int, int> ref;
    for (int q = 0; q < 5000; q++) {
      int k = ri(0, 60), op = ri(0, 2);
      if (op == 0) sm.set(k, q), ref[k] = q;
      else if (op == 1) assert(sm.erase(k) == (ref.erase(k) == 1));
      int* p = sm.find(k);
      auto it = ref.find(k);
      assert((p != nullptr) == (it != ref.end()));
      if (p) assert(*p == it->second);
      const int* lb = sm.lower_bound(k);
      auto jt = ref.lower_bound(k);
      assert((lb != nullptr) == (jt != ref.end()));
      if (lb) assert(*lb == jt->first);
      assert(sm.size() == ref.size());
    }
  }
  {  // SEQ-04 / 05 / 06
    std::vector<int> init(7, 0);
    A::PersistentArray<int> pa(init);
    std::vector<std::vector<int>> av{init};
    A::PersistentStack<int> ps;
    std::vector<std::vector<int>> sv{{}};
    A::PersistentQueue<int> pq;
    std::vector<std::deque<int>> qv{{}};
    for (int q = 0; q < 2000; q++) {
      int ver = ri(0, pa.versions() - 1), i = ri(0, 6), x = ri(0, 99);
      pa.set(ver, i, x);
      auto a = av[z(ver)];
      a[z(i)] = x;
      av.push_back(a);
      int vv = ri(0, static_cast<int>(av.size()) - 1), j = ri(0, 6);
      assert(pa.get(vv, j) == av[z(vv)][z(j)]);
      int sver = ri(0, static_cast<int>(sv.size()) - 1);
      if (sv[z(sver)].empty() || ri(0, 1)) {
        ps.push(sver, x);
        auto s = sv[z(sver)];
        s.push_back(x);
        sv.push_back(s);
      } else {
        ps.pop(sver);
        auto s = sv[z(sver)];
        s.pop_back();
        sv.push_back(s);
      }
      int last = static_cast<int>(sv.size()) - 1;
      assert(ps.size(last) == static_cast<int>(sv.back().size()) && ps.empty(last) == sv.back().empty());
      if (!sv.back().empty()) assert(ps.top(last) == sv.back().back());
      int qver = ri(0, static_cast<int>(qv.size()) - 1);
      if (qv[z(qver)].empty() || ri(0, 1)) {
        pq.push(qver, x);
        auto d = qv[z(qver)];
        d.push_back(x);
        qv.push_back(d);
      } else {
        pq.pop(qver);
        auto d = qv[z(qver)];
        d.pop_front();
        qv.push_back(d);
      }
      int lq = static_cast<int>(qv.size()) - 1;
      assert(pq.size(lq) == static_cast<int>(qv.back().size()));
      if (!qv.back().empty()) assert(pq.front(lq) == qv.back().front());
    }
  }
  {  // SEQ-07
    for (int trial = 0; trial < 200; trial++) {
      std::size_t n = z(ri(0, 200));
      A::DynamicBitset a(n), b(n);
      std::vector<char> ra(n), rb(n);
      for (std::size_t i = 0; i < n; i++) {
        if (ri(0, 1)) a.set(i), ra[i] = 1;
        if (ri(0, 1)) b.set(i), rb[i] = 1;
      }
      std::size_t s = z(ri(0, 210));
      auto sh = a << s, sr = a >> s, x = a ^ b, o = a | b, an = a & b, nt = ~a;
      std::size_t cnt = 0;
      for (std::size_t i = 0; i < n; i++) {
        assert(sh.test(i) == (i >= s && ra[i - s]));
        assert(sr.test(i) == (i + s < n && ra[i + s]));
        assert(x.test(i) == (ra[i] != rb[i]) && o.test(i) == (ra[i] || rb[i]) && an.test(i) == (ra[i] && rb[i]));
        assert(nt.test(i) == !ra[i]);
        cnt += ra[i];
      }
      assert(a.count() == cnt && nt.count() == n - cnt);
      std::size_t first = n;
      for (std::size_t i = 0; i < n; i++) if (ra[i]) { first = i; break; }
      assert(a.find_first() == first);
      if (first < n) {
        std::size_t nx = n;
        for (std::size_t i = first + 1; i < n; i++) if (ra[i]) { nx = i; break; }
        assert(a.find_next(first) == nx);
      }
    }
  }
  {  // SEQ-07 operator[]：仕様書の例
    A::DynamicBitset b(65);
    b[63] = true;
    b[64] = b[63];       // 64 ビットの境界をまたいで値をコピー
    bool saved = b[64];  // 現時点の値を保存
    b[64] ^= 1;          // b[64] は 0、saved と b[63] は 1
    const auto& view = b;
    if (view[63]) b[0] = 1;
    assert(saved && b.count() == 2 && b.test(0) && b.test(63) && !b.test(64));
    static_assert(std::is_same_v<decltype(view[0]), bool>);
    static_assert(std::is_same_v<decltype(b[0]), A::DynamicBitset::reference>);
    static_assert(!std::is_assignable_v<decltype(view[0]), bool>);
    auto ref = b[63];  // 元の位置を参照する
    b.reset(63);
    assert(!ref);
    ref = true;
    assert(b.test(63));
    b[1] = b[2] = true;
    assert(b.test(1) && b.test(2));
    b[2] = b[2];  // 自己代入
    assert(b.test(2));
    b[1] &= false, b[3] |= true;
    assert(!b.test(1) && b.test(3));
  }
  {  // SEQ-07 operator[]：長さ 1・63・64・65・129 で test / set と相互に読み書きし、他のビットを変えない
    for (std::size_t n : {std::size_t{1}, std::size_t{63}, std::size_t{64}, std::size_t{65}, std::size_t{129}}) {
      for (int trial = 0; trial < 40; trial++) {
        A::DynamicBitset a(n), other(n);
        std::vector<char> ra(n), ro(n);
        for (std::size_t i = 0; i < n; i++) {
          if (ri(0, 1)) a.set(i), ra[i] = 1;
          if (ri(0, 1)) other[i] = true, ro[i] = 1;
        }
        for (int q = 0; q < 50; q++) {
          std::size_t i = z(ri(0, static_cast<int>(n) - 1)), j = z(ri(0, static_cast<int>(n) - 1));
          int op = ri(0, 4);
          if (op == 0) a[i] = a[j], ra[i] = ra[j];  // 同じ語内または別の語から
          if (op == 1) a[i] = other[j], ra[i] = ro[j];  // 別のビット列から
          if (op == 2) a[i] ^= true, ra[i] ^= 1;
          if (op == 3) a[i].flip(), ra[i] ^= 1;
          if (op == 4) {
            bool v = ri(0, 1);
            a[i] = v, ra[i] = v;
          }
          for (std::size_t k = 0; k < n; k++) {
            assert(a.test(k) == static_cast<bool>(ra[k]) && static_cast<bool>(a[k]) == a.test(k));
            assert(std::as_const(a)[k] == a.test(k) && other.test(k) == static_cast<bool>(ro[k]));
          }
        }
      }
    }
  }
  {  // SEQ-08
    A::BinaryTrie<6> bt;
    std::multiset<unsigned long long> ref;  // 実際の値
    unsigned long long lazy = 0;
    for (int q = 0; q < 5000; q++) {
      int op = ri(0, 3);
      unsigned long long x = mt() % 64;
      if (op == 0) {
        bt.insert(x), ref.insert(x);
      } else if (op == 1 && !ref.empty()) {
        auto it = ref.begin();
        std::advance(it, ri(0, static_cast<int>(ref.size()) - 1));
        bt.erase(*it), ref.erase(it);
      } else if (op == 2) {
        bt.xor_all(x);
        std::multiset<unsigned long long> nr;
        for (auto v : ref) nr.insert(v ^ x);
        ref = nr;
        lazy ^= x;
      }
      assert(bt.size() == static_cast<int>(ref.size()));
      unsigned long long y = mt() % 64;
      assert(bt.count(y) == static_cast<int>(ref.count(y)));
      assert(bt.count_less(y) == static_cast<int>(std::distance(ref.begin(), ref.lower_bound(y))));
      if (!ref.empty()) {
        unsigned long long mn = ~0ULL, mx = 0;
        for (auto v : ref) mn = std::min(mn, v ^ y), mx = std::max(mx, v ^ y);
        assert(bt.min_xor(y) == mn && bt.max_xor(y) == mx);
        int k = ri(0, static_cast<int>(ref.size()) - 1);
        assert(bt.kth(k) == *std::next(ref.begin(), k));
      }
    }
    (void)lazy;
  }
  {  // SEQ-10
    A::InsertionOrderedSet<long long> s;
    std::vector<long long> ref;
    for (int q = 0; q < 3000; q++) {
      long long k = ri(0, 30);
      if (ri(0, 1)) {
        bool nw = std::find(ref.begin(), ref.end(), k) == ref.end();
        assert(s.insert(k) == nw);
        if (nw) ref.push_back(k);
      } else {
        auto it = std::find(ref.begin(), ref.end(), k);
        assert(s.erase(k) == (it != ref.end()));
        if (it != ref.end()) ref.erase(it);
      }
      assert(s.to_vector() == ref && s.size() == ref.size());
    }
  }
  return 0;
}
