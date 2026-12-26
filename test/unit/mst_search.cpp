#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/graph/graph_search.hpp"
#include "../../cpp/include/graph/mst.hpp"
#include "../../cpp/include/graph/mst_extra.hpp"
#include "../../cpp/include/graph/shortest_path.hpp"

namespace A = amentorimaru;
using G = A::Graph<long long>;

static std::mt19937_64 mt(13);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(int x) { return static_cast<std::size_t>(x); }

static bool is_spanning_tree(int n, const std::vector<std::pair<int, int>>& es) {
  if (static_cast<int>(es.size()) != n - 1) return false;
  A::DSU d(n);
  for (auto [u, v] : es) {
    if (d.same(u, v)) return false;
    d.merge(u, v);
  }
  return true;
}

int main() {
  for (int trial = 0; trial < 300; trial++) {
    const int n = ri(1, 7), m = ri(0, 12);
    G g(n);
    for (int i = 0; i < m; i++) g.add_undirected_edge(ri(0, n - 1), ri(0, n - 1), ri(0, 9));
    auto kr = A::kruskal(n, g.edges);
    {  // MST-02
      if (A::DSU(n).count() > 0) {
        A::DSU d(n);
        for (auto& e : g.edges) d.merge(e.from, e.to);
        if (d.count() == 1) {
          std::vector<std::vector<long long>> w(z(n), std::vector<long long>(z(n), A::infinity<long long>()));
          for (auto& e : g.edges) {
            if (e.from == e.to) continue;
            auto& x = w[z(e.from)][z(e.to)];
            x = std::min(x, e.cost);
            w[z(e.to)][z(e.from)] = x;
          }
          auto pr = A::prim(w);
          assert(pr.cost == kr.cost && pr.parent[0] == -1);
          std::vector<std::pair<int, int>> es;
          long long c = 0;
          for (int v = 1; v < n; v++) es.push_back({v, pr.parent[z(v)]}), c += w[z(v)][z(pr.parent[z(v)])];
          assert(is_spanning_tree(n, es) && c == pr.cost);
        }
      }
    }
    {  // MST-03
      auto b = A::boruvka(n, g.edges);
      assert(b.cost == kr.cost && b.edges.size() == kr.edges.size());
      A::DSU d(n);
      for (int e : b.edges) {
        auto& ed = g.edges[z(e)];
        assert(!d.same(ed.from, ed.to));
        d.merge(ed.from, ed.to);
      }
    }
    {  // MST-04
      std::vector<long long> xs(z(n)), ys(z(n));
      for (int i = 0; i < n; i++) xs[z(i)] = ri(-5, 5), ys[z(i)] = ri(-5, 5);
      std::vector<A::Edge<long long>> all;
      for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
          all.push_back({i, j, std::abs(xs[z(i)] - xs[z(j)]) + std::abs(ys[z(i)] - ys[z(j)]), static_cast<int>(all.size())});
      auto want = A::kruskal(n, all);
      auto [cost, es] = A::manhattan_mst(xs, ys);
      assert(cost == want.cost && is_spanning_tree(n, es));
      long long c = 0;
      for (auto [u, v] : es) c += std::abs(xs[z(u)] - xs[z(v)]) + std::abs(ys[z(u)] - ys[z(v)]);
      assert(c == cost);
    }
    {  // MST-05: 親の割当を総当たり
      G d(n);
      for (int i = 0; i < m; i++) d.add_edge(ri(0, n - 1), ri(0, n - 1), ri(-3, 9));
      const int root = ri(0, n - 1);
      auto r = A::directed_mst(n, d.edges, root);
      // 各頂点の入辺を選ぶ全組合せ
      std::vector<std::vector<int>> inc(z(n));
      for (auto& e : d.edges) if (e.to != root && e.from != e.to) inc[z(e.to)].push_back(e.id);
      long long best = A::infinity<long long>();
      std::vector<int> pick(z(n), -1);
      std::function<void(int)> rec = [&](int v) {
        if (v == n) {
          // 全点が root に届くか
          for (int s = 0; s < n; s++) {
            int x = s, steps = 0;
            while (x != root && steps <= n) x = d.edges[z(pick[z(x)])].from, steps++;
            if (x != root) return;
          }
          long long c = 0;
          for (int u = 0; u < n; u++) if (u != root) c += d.edges[z(pick[z(u)])].cost;
          best = std::min(best, c);
          return;
        }
        if (v == root) return rec(v + 1);
        for (int e : inc[z(v)]) pick[z(v)] = e, rec(v + 1);
      };
      rec(0);
      assert(r.has_value() == (best != A::infinity<long long>()));
      if (r) {
        assert(r->cost == best && r->parent[z(root)] == -1);
        long long c = 0;
        for (int v = 0; v < n; v++) {
          if (v == root) continue;
          auto& e = d.edges[z(r->parent_edge[z(v)])];
          assert(e.to == v && e.from == r->parent[z(v)]);
          c += e.cost;
        }
        assert(c == best);
        for (int s = 0; s < n; s++) {
          int x = s, steps = 0;
          while (x != root && steps <= n) x = r->parent[z(x)], steps++;
          assert(x == root);
        }
      }
    }
    {  // MST-06: 辺部分集合の総当たり
      std::vector<std::pair<int, int>> es;
      for (auto& e : g.edges) es.push_back({e.from, e.to});
      long long want = 0, wantd = 0;
      const int root = ri(0, n - 1);
      for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(static_cast<unsigned>(mask)) != n - 1) continue;
        std::vector<std::pair<int, int>> sub;
        for (int i = 0; i < m; i++) if (mask >> i & 1) sub.push_back(es[z(i)]);
        if (is_spanning_tree(n, sub)) want++;
        // 有向: 各辺 u→v として、root 以外の各点の入次数がちょうど 1 で root に戻れる
        std::vector<int> par(z(n), -1), indeg(z(n), 0);
        bool ok = true;
        for (auto [u, v] : sub) {
          if (u == v || v == root) { ok = false; break; }
          if (indeg[z(v)]++) { ok = false; break; }
          par[z(v)] = u;
        }
        if (ok) {
          for (int s = 0; s < n && ok; s++) {
            int x = s, steps = 0;
            while (x != root && x >= 0 && steps <= n) x = par[z(x)], steps++;
            if (x != root) ok = false;
          }
          if (ok) wantd++;
        }
      }
      if (n == 1) want = wantd = 1;
      assert(A::count_spanning_trees(n, es, 998244353) == want % 998244353);
      assert(A::count_arborescences(n, es, root, 998244353) == wantd % 998244353);
    }
    {  // MST-07: 辺部分集合の総当たり（m 小）
      const int k = std::min(n, ri(1, 4));
      std::vector<int> term;
      for (int v = 0; v < n; v++) term.push_back(v);
      std::shuffle(term.begin(), term.end(), mt);
      term.resize(z(k));
      long long want = -1;
      for (int mask = 0; mask < (1 << m); mask++) {
        A::DSU d(n);
        long long c = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) d.merge(g.edges[z(i)].from, g.edges[z(i)].to), c += g.edges[z(i)].cost;
        bool ok = true;
        for (int t : term) if (!d.same(t, term[0])) ok = false;
        if (ok && (want < 0 || c < want)) want = c;
      }
      assert(A::steiner_tree(g, term) == want);
    }
    {  // MST-08〜12
      G s(n);
      std::set<std::pair<int, int>> es;
      for (int i = 0; i < m; i++) {
        int u = ri(0, n - 1), v = ri(0, n - 1);
        if (u == v || es.count({std::min(u, v), std::max(u, v)})) continue;
        es.insert({std::min(u, v), std::max(u, v)});
        s.add_undirected_edge(u, v);
      }
      auto adjm = [&](int u, int v) { return es.count({std::min(u, v), std::max(u, v)}) > 0; };
      int mis = 0, clique = 0, mvc = n;
      std::vector<std::vector<int>> maximal;
      for (int mask = 0; mask < (1 << n); mask++) {
        bool ind = true, cl = true, cover = true;
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) {
          bool a = mask >> u & 1, b = mask >> v & 1;
          if (a && b && adjm(u, v)) ind = false;
          if (a && b && !adjm(u, v)) cl = false;
          if (!a && !b && adjm(u, v)) cover = false;
        }
        int c = __builtin_popcount(static_cast<unsigned>(mask));
        if (ind) mis = std::max(mis, c);
        if (cl) {
          clique = std::max(clique, c);
          bool mx = true;
          for (int v = 0; v < n; v++) {
            if (mask >> v & 1) continue;
            bool all = true;
            for (int u = 0; u < n; u++) if ((mask >> u & 1) && !adjm(u, v)) all = false;
            if (all) mx = false;
          }
          if (mx && mask) {
            std::vector<int> vs;
            for (int v = 0; v < n; v++) if (mask >> v & 1) vs.push_back(v);
            maximal.push_back(vs);
          }
        }
        if (cover) mvc = std::min(mvc, c);
      }
      auto check_ind = [&](const std::vector<int>& vs, bool clique_mode) {
        for (std::size_t i = 0; i < vs.size(); i++) for (std::size_t j = i + 1; j < vs.size(); j++) assert(adjm(vs[i], vs[j]) == clique_mode);
      };
      auto I = A::maximum_independent_set(s);
      assert(static_cast<int>(I.size()) == mis);
      check_ind(I, false);
      auto C = A::maximum_clique(s);
      assert(static_cast<int>(C.size()) == clique);
      check_ind(C, true);
      std::vector<std::vector<int>> got;
      A::maximal_cliques(s, [&](const std::vector<int>& vs) { got.push_back(vs); });
      std::sort(got.begin(), got.end());
      std::sort(maximal.begin(), maximal.end());
      assert(got == maximal);
      for (int k = 0; k <= n; k++) {
        auto vc = A::vertex_cover_at_most(s, k);
        assert(vc.has_value() == (k >= mvc));
        if (vc) {
          assert(static_cast<int>(vc->size()) <= k);
          for (auto [u, v] : es) assert(std::count(vc->begin(), vc->end(), u) || std::count(vc->begin(), vc->end(), v));
        }
      }
      // 彩色数: 色数 k で塗れるかを総当たり
      int chi = n == 0 ? 0 : n;
      for (int k = 1; k < n && chi == n; k++) {
        std::vector<int> col(z(n), 0);
        std::function<bool(int)> rec = [&](int v) {
          if (v == n) return true;
          for (int c = 0; c < k; c++) {
            bool ok = true;
            for (int u = 0; u < v; u++) if (col[z(u)] == c && adjm(u, v)) ok = false;
            if (!ok) continue;
            col[z(v)] = c;
            if (rec(v + 1)) return true;
          }
          return false;
        };
        if (rec(0)) chi = k;
      }
      assert(A::chromatic_number(s) == chi);
      // MST-13
      std::set<std::array<int, 3>> tri, got3;
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int c = b + 1; c < n; c++)
        if (adjm(a, b) && adjm(b, c) && adjm(a, c)) tri.insert({a, b, c});
      int calls = 0;
      A::for_each_triangle(s, [&](int a, int b, int c) {
        std::array<int, 3> t{a, b, c};
        std::sort(t.begin(), t.end());
        got3.insert(t);
        calls++;
      });
      assert(got3 == tri && calls == static_cast<int>(tri.size()));
      // MST-14
      bool has4 = false;
      std::vector<int> p{0, 1, 2, 3};
      for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int c = 0; c < n; c++) for (int d = 0; d < n; d++) {
        std::set<int> st{a, b, c, d};
        if (st.size() == 4 && adjm(a, b) && adjm(b, c) && adjm(c, d) && adjm(d, a)) has4 = true;
      }
      auto f4 = A::four_cycle(s);
      assert(f4.has_value() == has4);
      if (f4) {
        auto [a, b, c, d] = *f4;
        std::set<int> st{a, b, c, d};
        assert(st.size() == 4 && adjm(a, b) && adjm(b, c) && adjm(c, d) && adjm(d, a));
      }
    }
  }
  {  // 例: 三角形の辺 1, 2, 5 なら最小費用 3
    G g(3);
    g.add_undirected_edge(0, 1, 1), g.add_undirected_edge(1, 2, 2), g.add_undirected_edge(0, 2, 5);
    assert(A::boruvka(3, g.edges).cost == 3 && A::chromatic_number(g) == 3);
  }
  return 0;
}
