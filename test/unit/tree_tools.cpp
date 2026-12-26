#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <functional>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/include/tree/euler_tour_tree.hpp"
#include "../../cpp/include/tree/hld.hpp"
#include "../../cpp/include/tree/link_cut_tree.hpp"
#include "../../cpp/include/tree/static_top_tree.hpp"
#include "../../cpp/include/tree/tree.hpp"
#include "../../cpp/include/tree/tree_advanced.hpp"
#include "../../cpp/include/tree/tree_extra.hpp"

namespace A = amentorimaru;
using G = A::Graph<long long>;

static std::mt19937_64 mt(5);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(int x) { return static_cast<std::size_t>(x); }

static G random_tree(int n, bool shuffle_labels = true) {
  std::vector<int> p(z(n));
  for (int i = 0; i < n; i++) p[z(i)] = i;
  if (shuffle_labels) std::shuffle(p.begin(), p.end(), mt);
  G g(n);
  for (int v = 1; v < n; v++) {
    int u = ri(std::max(0, v - (ri(0, 1) ? 2 : v)), v - 1);  // 道に近い木と一様な木を混ぜる
    g.add_undirected_edge(p[z(u)], p[z(v)], ri(1, 9));
  }
  return g;
}

// 2 次正方行列（非可換な積の確認用）mod 素数
struct Mat {
  long long a, b, c, d;
};
static const long long P = 1000003;
static Mat mul(const Mat& x, const Mat& y) {
  return {(x.a * y.a + x.b * y.c) % P, (x.a * y.b + x.b * y.d) % P, (x.c * y.a + x.d * y.c) % P, (x.c * y.b + x.d * y.d) % P};
}
static bool eq(const Mat& x, const Mat& y) { return x.a == y.a && x.b == y.b && x.c == y.c && x.d == y.d; }
static const Mat I{1, 0, 0, 1};

int main() {
  for (int trial = 0; trial < 200; trial++) {
    const int n = ri(1, 12);
    G g = random_tree(n);
    const int root = ri(0, n - 1);
    A::RootedTree<long long> t(g, root);
    {  // TREE-05
      A::LcaRmq<long long> l(t);
      for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) assert(l.lca(u, v) == t.lca(u, v));
    }
    {  // TREE-10
      A::TreeImos<long long> im(t);
      std::vector<long long> want(z(n), 0), want_e(z(n > 0 ? n - 1 : 0), 0);
      for (int q = 0; q < 10; q++) {
        int u = ri(0, n - 1), v = ri(0, n - 1);
        long long x = ri(-5, 5);
        int kind = ri(0, 2);
        if (kind == 0) {
          im.subtree_add(u, x);
          for (int w = 0; w < n; w++) if (t.in[z(u)] <= t.in[z(w)] && t.in[z(w)] < t.out[z(u)]) want[z(w)] += x;
        } else if (kind == 1) {
          im.path_add(u, v, x);
          for (int w : t.path(u, v)) want[z(w)] += x;
        } else {
          im.path_edge_add(u, v, x);
          auto p = t.path(u, v);
          for (std::size_t i = 0; i + 1 < p.size(); i++) {
            int a = p[i], b = p[i + 1];
            int child = t.parent[z(a)] == b ? a : b;
            want_e[z(t.parent_edge[z(child)])] += x;
          }
        }
      }
      assert(im.vertex_values() == want && im.edge_values() == want_e);
    }
    {  // TREE-11: 各根での「根からの距離の和」と部分木の頂点数の積など
      struct S {
        long long cnt, sum;  // 頂点数、上端からの距離和
      };
      auto res = A::rerooting(
          g, S{0, 0}, [](S a, S b) { return S{a.cnt + b.cnt, a.sum + b.sum}; },
          [](S x, const A::Edge<long long>& e) { return S{x.cnt, x.sum + x.cnt * e.cost}; },
          [](S x, int) { return S{x.cnt + 1, x.sum}; });
      for (int r = 0; r < n; r++) {
        A::RootedTree<long long> tr(g, r);
        long long s = 0;
        for (auto d : tr.dist) s += d;
        assert(res[z(r)].cnt == n && res[z(r)].sum == s);
      }
    }
    {  // TREE-12
      auto c = A::centroids(g);
      std::vector<int> want;
      for (int v = 0; v < n; v++) {
        A::RootedTree<long long> tr(g, v);
        int mx = 0;
        for (int ch : tr.children[z(v)]) mx = std::max(mx, tr.size[z(ch)]);
        if (2 * mx <= n) want.push_back(v);
      }
      assert(c == want && !c.empty() && c.size() <= 2);
    }
    {  // TREE-13: ラベルを付け替えた木は同型、ランダムな木とは総当たりの同型判定と比べる
      std::vector<int> p(z(n));
      for (int i = 0; i < n; i++) p[z(i)] = i;
      std::shuffle(p.begin(), p.end(), mt);
      G h(n);
      for (auto& e : g.edges) h.add_undirected_edge(p[z(e.from)], p[z(e.to)]);
      assert(A::tree_isomorphic(g, h));
      if (n <= 7) {
        G other = random_tree(n);
        std::set<std::pair<int, int>> eo;
        for (auto& e : other.edges) eo.insert({std::min(e.from, e.to), std::max(e.from, e.to)});
        bool want = false;
        std::vector<int> q(z(n));
        for (int i = 0; i < n; i++) q[z(i)] = i;
        do {
          bool ok = true;
          for (auto& e : g.edges) {
            int a = q[z(e.from)], b = q[z(e.to)];
            if (!eo.count({std::min(a, b), std::max(a, b)})) { ok = false; break; }
          }
          if (ok) { want = true; break; }
        } while (std::next_permutation(q.begin(), q.end()));
        assert(A::tree_isomorphic(g, other) == want);
      }
      // 根付きの形番号: 同じ番号 ⇔ 部分木の正準形が一致
      A::TreeIsomorphism d;
      auto ids = d.ids(t);
      std::function<std::string(int)> canon = [&](int v) {
        std::vector<std::string> cs;
        for (int c : t.children[z(v)]) cs.push_back(canon(c));
        std::sort(cs.begin(), cs.end());
        std::string s = "(";
        for (auto& c : cs) s += c;
        return s + ")";
      };
      for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) assert((ids[z(u)] == ids[z(v)]) == (canon(u) == canon(v)));
    }
    {  // TREE-14
      std::vector<int> a(z(n));
      for (auto& x : a) x = ri(0, 5);
      auto c = A::cartesian_tree(a);
      std::function<void(int, int, int)> check = [&](int v, int l, int r) {  // v は [l, r) の根
        if (l >= r) { assert(v == -1); return; }
        int m = l;
        for (int i = l; i < r; i++) if (a[z(i)] < a[z(m)]) m = i;  // 最小値の最左
        assert(v == m);
        check(c.left[z(v)], l, v);
        check(c.right[z(v)], v + 1, r);
        if (c.left[z(v)] >= 0) assert(c.parent[z(c.left[z(v)])] == v);
        if (c.right[z(v)] >= 0) assert(c.parent[z(c.right[z(v)])] == v);
      };
      check(c.root, 0, n);
      assert(c.parent[z(c.root)] == -1);
    }
    A::HLD h(g, root);
    {  // ADV-01
      for (int u = 0; u < n; u++) {
        assert(h.subtree(u).first == h.in[z(u)] && h.out[z(u)] - h.in[z(u)] == t.size[z(u)]);
        for (int k = 0; k <= n; k++) assert(h.la(u, k) == t.kth_ancestor(u, k));
        for (int v = 0; v < n; v++) {
          assert(h.lca(u, v) == t.lca(u, v) && h.distance(u, v) == t.length(u, v));
          for (int k = -1; k <= n; k++) assert(h.jump(u, v, k) == (k < 0 ? -1 : t.jump(u, v, k)));
          for (int edge = 0; edge < 2; edge++) {
            std::vector<int> seq;
            for (auto s : h.path(u, v, edge)) {
              assert(s.l < s.r);
              if (s.reversed) for (int p = s.r - 1; p >= s.l; p--) seq.push_back(h.order[z(p)]);
              else for (int p = s.l; p < s.r; p++) seq.push_back(h.order[z(p)]);
            }
            auto want = t.path(u, v);
            if (edge) want.erase(std::find(want.begin(), want.end(), t.lca(u, v)));
            assert(seq == want);
          }
        }
      }
      // heavy の子は in + 1
      for (int v = 0; v < n; v++) if (h.heavy[z(v)] >= 0) assert(h.in[z(h.heavy[z(v)])] == h.in[z(v)] + 1);
    }
    {  // ADV-02
      std::vector<Mat> val(z(n));
      for (auto& m : val) m = Mat{ri(0, 9), ri(0, 9), ri(0, 9), ri(0, 9)};
      auto fwd = [&](int l, int r) { Mat m = I; for (int p = l; p < r; p++) m = mul(m, val[z(h.order[z(p)])]); return m; };
      auto rev = [&](int l, int r) { Mat m = I; for (int p = r - 1; p >= l; p--) m = mul(m, val[z(h.order[z(p)])]); return m; };
      for (int q = 0; q < 20; q++) {
        int u = ri(0, n - 1), v = ri(0, n - 1);
        Mat want = I;
        for (int w : t.path(u, v)) want = mul(want, val[z(w)]);
        assert(eq(A::path_fold(h, u, v, I, mul, fwd, rev), want));
      }
    }
    {  // ADV-03
      std::vector<int> vs;
      for (int i = ri(1, 5); i-- > 0;) vs.push_back(ri(0, n - 1));
      auto vt = A::virtual_tree(h, vs);
      std::set<int> want(vs.begin(), vs.end());
      for (int a : vs) for (int b : vs) want.insert(t.lca(a, b));
      assert(std::set<int>(vt.vertices.begin(), vt.vertices.end()) == want && vt.vertices.size() == want.size());
      for (std::size_t i = 0; i < vt.vertices.size(); i++) {
        int v = vt.vertices[i];
        if (vt.parent[i] < 0) {
          assert(i == 0);
          continue;
        }
        int p = vt.vertices[z(vt.parent[i])];
        // p は v の真の祖先で、間に集合の点が無い
        assert(t.lca(p, v) == p && p != v && vt.weight[i] == t.depth[z(v)] - t.depth[z(p)]);
        for (int x = t.parent[z(v)]; x != p; x = t.parent[z(x)]) assert(!want.count(x));
      }
    }
    {  // ADV-04
      auto cd = A::centroid_decomposition(g);
      assert(static_cast<int>(cd.order.size()) == n && cd.parent[z(cd.root)] == -1);
      // 各重心は、自分より level が大きい（後で除く）点だけからなる成分で重心
      for (int c = 0; c < n; c++) {
        const int lv = cd.level[z(c)];
        if (cd.parent[z(c)] >= 0) assert(cd.level[z(cd.parent[z(c)])] == lv - 1);
        std::vector<int> comp{c};
        std::vector<char> seen(z(n), 0);
        seen[z(c)] = 1;
        for (std::size_t i = 0; i < comp.size(); i++)
          for (auto& e : g[comp[i]])
            if (!seen[z(e.to)] && cd.level[z(e.to)] > lv) seen[z(e.to)] = 1, comp.push_back(e.to);
        for (auto& e : g[c]) {
          if (cd.level[z(e.to)] <= lv) continue;
          // e.to 側の大きさ
          std::vector<int> part{e.to};
          std::vector<char> s2(z(n), 0);
          s2[z(e.to)] = 1, s2[z(c)] = 1;
          for (std::size_t i = 0; i < part.size(); i++)
            for (auto& f : g[part[i]])
              if (!s2[z(f.to)] && cd.level[z(f.to)] > lv) s2[z(f.to)] = 1, part.push_back(f.to);
          assert(2 * part.size() <= comp.size());
        }
        int depth = 0;
        for (int x = c; cd.parent[z(x)] >= 0; x = cd.parent[z(x)]) depth++;
        assert(depth == lv && (1 << lv) <= n);
      }
    }
    {  // ADV-05: 部分木の異なる色の数
      std::vector<int> col(z(n));
      for (auto& c : col) c = ri(0, 3);
      std::vector<int> cnt(4, 0), got(z(n), -1);
      int kinds = 0;
      long long ops = 0;
      std::vector<char> in(z(n), 0);
      A::dsu_on_tree(
          h, [&](int v) { assert(!in[z(v)]); in[z(v)] = 1; ops++; if (cnt[z(col[z(v)])]++ == 0) kinds++; },
          [&](int v) { assert(in[z(v)]); in[z(v)] = 0; ops++; if (--cnt[z(col[z(v)])] == 0) kinds--; },
          [&](int v) {
            for (int w = 0; w < n; w++) assert(static_cast<bool>(in[z(w)]) == (h.in[z(v)] <= h.in[z(w)] && h.in[z(w)] < h.out[z(v)]));
            got[z(v)] = kinds;
          });
      for (int v = 0; v < n; v++) {
        std::set<int> s;
        for (int w = 0; w < n; w++) if (t.in[z(v)] <= t.in[z(w)] && t.in[z(w)] < t.out[z(v)]) s.insert(col[z(w)]);
        assert(got[z(v)] == static_cast<int>(s.size()));
      }
    }
    {  // ADV-09
      auto c = A::tree_distance_counts(g);
      std::vector<long long> want(z(n), 0);
      for (int u = 0; u < n; u++) for (int v = u; v < n; v++) want[z(t.length(u, v))]++;
      assert(c == want);
    }
    if (n >= 2) {  // ADV-10
      auto code = A::prufer_code(g);
      assert(static_cast<int>(code.size()) == n - 2);
      auto es = A::prufer_decode(code);
      std::set<std::pair<int, int>> a, b;
      for (auto& e : g.edges) a.insert({std::min(e.from, e.to), std::max(e.from, e.to)});
      for (auto& [u, v] : es) b.insert({std::min(u, v), std::max(u, v)});
      assert(a == b);
    }
    {  // ADV-08: dp[v] = a[v] (1 + Σ dp[子]) mod P を点更新付きで
      std::vector<long long> a(z(n));
      for (auto& x : a) x = ri(0, 9);
      struct Aff {
        long long A, B;  // X ↦ A X + B（X は穴に入る重い子の dp）
      };
      auto stt = A::make_static_top_tree<Aff, long long>(
          g, root, [&](int v) { return Aff{a[z(v)], a[z(v)]}; },
          [&](long long pt, int v) { return Aff{a[z(v)], a[z(v)] * (1 + pt) % P}; },
          [](Aff top, Aff bot) { return Aff{top.A * bot.A % P, (top.A * bot.B + top.B) % P}; },
          [](long long x, long long y) { return (x + y) % P; }, [](Aff p) { return p.B; });
      for (int q = 0; q < 8; q++) {
        std::vector<long long> dp(z(n));
        for (std::size_t i = z(n); i-- > 0;) {
          int v = t.order[i];
          long long s = 1;
          for (int c : t.children[z(v)]) s += dp[z(c)];
          dp[z(v)] = a[z(v)] * (s % P) % P;
        }
        assert(stt.all().B == dp[z(root)]);
        int v = ri(0, n - 1);
        a[z(v)] = ri(0, 9);
        stt.update(v);
      }
    }
  }
  {  // ADV-06 / ADV-07: 森を動的に変えて素朴な実装と比べる
    for (int trial = 0; trial < 30; trial++) {
      const int n = ri(1, 10);
      std::vector<Mat> val(z(n));
      std::vector<long long> w(z(n));
      for (auto& m : val) m = Mat{ri(0, 9), ri(0, 9), ri(0, 9), ri(0, 9)};
      for (auto& x : w) x = ri(0, 9);
      A::LinkCutTree<Mat, Mat (*)(const Mat&, const Mat&)> lct(val, mul, I);
      A::EulerTourTree<long long> ett(w);
      std::set<std::pair<int, int>> edges;
      auto adj = [&](int v) {
        std::vector<int> r;
        for (auto [a, b] : edges) { if (a == v) r.push_back(b); if (b == v) r.push_back(a); }
        return r;
      };
      auto find_path = [&](int s, int t) {  // s から t への頂点列（無ければ空）
        std::vector<int> par(z(n), -2), st{s};
        par[z(s)] = -1;
        while (!st.empty()) {
          int v = st.back();
          st.pop_back();
          for (int u : adj(v)) if (par[z(u)] == -2) par[z(u)] = v, st.push_back(u);
        }
        std::vector<int> p;
        if (par[z(t)] == -2) return p;
        for (int v = t; v != -1; v = par[z(v)]) p.push_back(v);
        std::reverse(p.begin(), p.end());
        return p;
      };
      for (int q = 0; q < 300; q++) {
        int u = ri(0, n - 1), v = ri(0, n - 1);
        int op = ri(0, 4);
        bool conn = !find_path(u, v).empty();
        assert(lct.connected(u, v) == conn && ett.connected(u, v) == conn);
        if (op == 0 && !conn) {
          lct.link(u, v), ett.link(u, v);
          edges.insert({std::min(u, v), std::max(u, v)});
        } else if (op == 1 && !edges.empty()) {
          auto it = edges.begin();
          std::advance(it, ri(0, static_cast<int>(edges.size()) - 1));
          auto [a, b] = *it;
          edges.erase(it);
          if (ri(0, 1)) std::swap(a, b);
          lct.cut(a, b), ett.cut(a, b);
        } else if (op == 2) {
          Mat m{ri(0, 9), ri(0, 9), ri(0, 9), ri(0, 9)};
          val[z(u)] = m;
          lct.set(u, m);
          w[z(u)] = ri(0, 9);
          ett.set(u, w[z(u)]);
        } else if (conn) {
          auto p = find_path(u, v);
          Mat want = I;
          for (int x : p) want = mul(want, val[z(x)]);
          assert(eq(lct.prod(u, v), want));
          // 根を決めて lca と parent
          int r = ri(0, n - 1);
          if (!find_path(r, u).empty()) {
            lct.evert(r);
            auto pu = find_path(r, u), pv = find_path(r, v);
            std::size_t k = 0;
            while (k < pu.size() && k < pv.size() && pu[k] == pv[k]) k++;
            assert(lct.lca(u, v) == pu[k - 1]);
            assert(lct.parent(u) == (pu.size() >= 2 ? pu[pu.size() - 2] : -1));
            assert(lct.root(v) == r);
          }
        }
        // 成分の大きさと和
        std::vector<int> comp;
        for (int x = 0; x < n; x++) if (!find_path(u, x).empty()) comp.push_back(x);
        long long s = 0;
        for (int x : comp) s += w[z(x)];
        assert(ett.component_size(u) == static_cast<int>(comp.size()) && ett.component_sum(u) == s);
        auto nb = adj(u);
        if (!nb.empty()) {
          int p = nb[z(ri(0, static_cast<int>(nb.size()) - 1))];
          edges.erase({std::min(u, p), std::max(u, p)});
          long long s2 = 0;
          for (int x = 0; x < n; x++) if (!find_path(u, x).empty()) s2 += w[z(x)];
          edges.insert({std::min(u, p), std::max(u, p)});
          assert(ett.subtree_sum(u, p) == s2);
        }
      }
    }
  }
  {  // 例: 道 0–1–2–3–4 で 1 と 4 の補助木は 1–4（長さ 3）
    G g(5);
    for (int i = 0; i + 1 < 5; i++) g.add_undirected_edge(i, i + 1);
    A::HLD h(g, 0);
    auto vt = A::virtual_tree(h, {4, 1});
    assert((vt.vertices == std::vector<int>{1, 4}) && vt.parent[1] == 0 && vt.weight[1] == 3);
  }
  return 0;
}
