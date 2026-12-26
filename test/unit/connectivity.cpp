#undef NDEBUG
#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/graph/connectivity.hpp"

namespace A = amentorimaru;
using G = A::Graph<long long>;

static std::mt19937_64 mt(11);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(int x) { return static_cast<std::size_t>(x); }

// 頂点 banned と辺 banned_edge を使わない到達可能集合
static std::vector<char> reach(const G& g, int s, int banned = -1, int banned_edge = -1) {
  std::vector<char> r(z(g.size()), 0);
  if (s == banned) return r;
  std::vector<int> st{s};
  r[z(s)] = 1;
  while (!st.empty()) {
    int v = st.back();
    st.pop_back();
    for (auto& e : g[v]) {
      if (e.id == banned_edge || e.to == banned || r[z(e.to)]) continue;
      r[z(e.to)] = 1;
      st.push_back(e.to);
    }
  }
  return r;
}

static int components(const G& g, int banned = -1, int banned_edge = -1) {
  std::vector<char> seen(z(g.size()), 0);
  int c = 0;
  for (int v = 0; v < g.size(); v++) {
    if (v == banned || seen[z(v)]) continue;
    c++;
    auto r = reach(g, v, banned, banned_edge);
    for (int u = 0; u < g.size(); u++) if (r[z(u)]) seen[z(u)] = 1;
  }
  return c;
}

static void check_closed(const G& g, const std::vector<int>& vs, const std::vector<int>& es) {
  assert(vs.size() == es.size() && !vs.empty());
  for (std::size_t i = 0; i < es.size(); i++) {
    auto& e = g.edges[z(es[i])];
    int a = vs[i], b = vs[(i + 1) % vs.size()];
    assert((e.from == a && e.to == b) || (e.from == b && e.to == a));
  }
}

int main() {
  for (int trial = 0; trial < 400; trial++) {
    const int n = ri(1, 8), m = ri(0, 12);
    {  // CONN-01
      G g(n);
      for (int i = 0; i < m; i++) g.add_edge(ri(0, n - 1), ri(0, n - 1), ri(1, 5));
      auto r = A::scc(g);
      std::vector<std::vector<char>> R;
      for (int v = 0; v < n; v++) R.push_back(reach(g, v));
      for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) assert((r.id[z(u)] == r.id[z(v)]) == (R[z(u)][z(v)] && R[z(v)][z(u)]));
      for (auto& e : g.edges) assert(r.id[z(e.from)] <= r.id[z(e.to)]);
      int total = 0;
      for (auto& gr : r.groups) total += static_cast<int>(gr.size()), assert(std::is_sorted(gr.begin(), gr.end()));
      assert(total == n && static_cast<int>(r.groups.size()) == r.count);
      std::set<std::pair<int, int>> pairs;
      for (auto& e : g.edges) if (r.id[z(e.from)] != r.id[z(e.to)]) pairs.insert({r.id[z(e.from)], r.id[z(e.to)]});
      assert(static_cast<std::size_t>(r.dag.edge_count()) == pairs.size());
      for (auto& e : r.dag.edges) {
        long long mn = 1 << 30;
        for (auto& f : g.edges) if (r.id[z(f.from)] == e.from && r.id[z(f.to)] == e.to) mn = std::min(mn, f.cost);
        assert(e.cost == mn && e.from < e.to);
      }
    }
    G g(n);
    for (int i = 0; i < m; i++) g.add_undirected_edge(ri(0, n - 1), ri(0, n - 1));
    const int base = components(g);
    {  // CONN-02
      auto lk = A::lowlink(g);
      std::vector<int> br, art;
      for (int e = 0; e < g.edge_count(); e++) if (components(g, -1, e) > base) br.push_back(e);
      for (int v = 0; v < n; v++) {
        // v を除いた成分数が増えれば関節点（孤立点を除くと 1 減る）
        if (components(g, v) > base) art.push_back(v);
      }
      assert(lk.bridges == br && lk.articulation == art);
    }
    {  // CONN-03
      auto r = A::two_edge_connected_components(g);
      auto lk = A::lowlink(g);
      G nb(n);
      std::set<int> brs(lk.bridges.begin(), lk.bridges.end());
      for (auto& e : g.edges) if (!brs.count(e.id)) nb.add_undirected_edge(e.from, e.to);
      for (int u = 0; u < n; u++) {
        auto R = reach(nb, u);
        for (int v = 0; v < n; v++) assert((r.id[z(u)] == r.id[z(v)]) == static_cast<bool>(R[z(v)]));
      }
      assert(r.tree.edge_count() == static_cast<int>(lk.bridges.size()));
      assert(!A::two_edge_connected_components(r.tree).count || r.tree.size() == r.count);
    }
    {  // CONN-04: 各辺がちょうど 1 ブロック。同じブロックの 2 辺は 1 点を除いても連結のまま
      auto r = A::biconnected_components(g);
      std::vector<int> cnt(z(g.edge_count()), 0), blk(z(g.edge_count()), -1);
      for (std::size_t b = 0; b < r.blocks.size(); b++) for (int e : r.blocks[b]) cnt[z(e)]++, blk[z(e)] = static_cast<int>(b);
      for (int c : cnt) assert(c == 1);
      for (int v = 0; v < n; v++) if (g[v].empty()) {
        int k = 0;
        for (auto& bv : r.block_vertices) if (bv == std::vector<int>{v}) k++;
        assert(k == 1);
      }
      // 自己ループでない 2 辺 e, f が同じブロック ⇔ e と f を含む単純閉路がある ⇔
      // どの 1 頂点 x を除いても（x が端点なら残りの端点同士で）つながっている、を総当たりで確かめる
      for (int e = 0; e < g.edge_count(); e++) for (int f = e + 1; f < g.edge_count(); f++) {
        auto& E = g.edges[z(e)];
        auto& F = g.edges[z(f)];
        if (E.from == E.to || F.from == F.to) {
          assert(blk[z(e)] != blk[z(f)]);
          continue;
        }
        bool same = true;
        // e と f の端点集合が 1 点で接し、その点を除くと分断されるなら別ブロック
        for (int x = 0; x < n && same; x++) {
          int a = E.from != x ? E.from : E.to, b = F.from != x ? F.from : F.to;
          auto R = reach(g, a, x);
          if (!R[z(b)]) same = false;
        }
        // 平行辺 2 本（同じ端点）は x がどちらの端点でも残りが同じ点になり同じブロック
        assert(same == (blk[z(e)] == blk[z(f)]));
      }
      for (auto& bv : r.block_vertices) assert(std::is_sorted(bv.begin(), bv.end()));
      assert(r.block_cut_tree.size() == n + static_cast<int>(r.blocks.size()));
    }
    {  // CONN-05
      G d(n);
      for (int i = 0; i < m; i++) d.add_edge(ri(0, n - 1), ri(0, n - 1));
      int root = ri(0, n - 1);
      auto idom = A::dominator_tree(d, root);
      auto R = reach(d, root);
      for (int v = 0; v < n; v++) {
        if (!R[z(v)]) {
          assert(idom[z(v)] == -1);
          continue;
        }
        if (v == root) {
          assert(idom[z(v)] == root);
          continue;
        }
        std::vector<int> doms;
        for (int x = 0; x < n; x++) if (x != v && !reach(d, root, x)[z(v)]) doms.push_back(x);
        const int id = idom[z(v)];
        assert(std::find(doms.begin(), doms.end(), id) != doms.end());
        // 他の支配点はすべて idom を支配する
        for (int x : doms) if (x != id) assert(!reach(d, root, x)[z(id)]);
      }
    }
    {  // CONN-06
      const int k = ri(1, 6), c = ri(0, 12);
      A::TwoSat ts(k);
      std::vector<std::array<int, 4>> cl;
      for (int i = 0; i < c; i++) {
        std::array<int, 4> x{ri(0, k - 1), ri(0, 1), ri(0, k - 1), ri(0, 1)};
        cl.push_back(x);
        ts.add_clause(x[0], x[1], x[2], x[3]);
      }
      if (ri(0, 1)) {
        std::array<int, 4> x{ri(0, k - 1), ri(0, 1), 0, 0};
        x[2] = x[0], x[3] = x[1];
        cl.push_back(x);
        ts.add_unit(x[0], x[1]);
      }
      auto ok = [&](const std::vector<bool>& a) {
        for (auto& x : cl) if (a[z(x[0])] != static_cast<bool>(x[1]) && a[z(x[2])] != static_cast<bool>(x[3])) return false;
        return true;
      };
      bool any = false;
      for (int mask = 0; mask < (1 << k); mask++) {
        std::vector<bool> a(z(k));
        for (int i = 0; i < k; i++) a[z(i)] = mask >> i & 1;
        if (ok(a)) any = true;
      }
      assert(ts.satisfiable() == any);
      if (any) assert(ok(ts.answer()));
    }
    {  // CONN-07 / CONN-08
      std::vector<int> to(z(n));
      for (auto& x : to) x = ri(0, n - 1);
      A::FunctionalGraph fg(to);
      for (int u = 0; u < n; u++) {
        std::vector<int> walk{u};
        for (int i = 0; i < 3 * n; i++) walk.push_back(to[z(walk.back())]);
        for (int v = 0; v < n; v++) {
          long long want = -1;
          for (std::size_t i = 0; i < walk.size(); i++) if (walk[i] == v) { want = static_cast<long long>(i); break; }
          assert(fg.distance(u, v) == want);
        }
        for (int k = 0; k <= 3 * n; k++) assert(fg.jump(u, k) == walk[z(k)]);
        assert(fg.jump(u, 1000000007LL) == walk[z(fg.depth[z(u)] + static_cast<int>((1000000007LL - fg.depth[z(u)]) % static_cast<long long>(fg.cycles[z(fg.cycle_id[z(u)])].size())))]);
        assert(fg.pos[z(fg.entry[z(u)])] >= 0 && walk[z(fg.depth[z(u)])] == fg.entry[z(u)]);
      }
      for (auto& c : fg.cycles) for (std::size_t i = 0; i < c.size(); i++) assert(to[z(c[i])] == c[(i + 1) % c.size()]);
    }
    {  // CONN-09: 全域木に 1 本足す
      G t(n);
      for (int v = 1; v < n; v++) t.add_undirected_edge(v, ri(0, v - 1));
      t.add_undirected_edge(ri(0, n - 1), ri(0, n - 1));
      auto r = A::namori(t);
      check_closed(t, r.cycle, r.cycle_edges);
      std::set<int> cyc(r.cycle.begin(), r.cycle.end());
      assert(cyc.size() == r.cycle.size());
      for (int v = 0; v < n; v++) {
        assert(static_cast<bool>(r.on_cycle[z(v)]) == (cyc.count(v) == 1));
        assert(cyc.count(r.root[z(v)]));
        if (!r.on_cycle[z(v)]) {
          int p = r.parent[z(v)];
          bool adj = false;
          for (auto& e : t[v]) if (e.to == p) adj = true;
          assert(adj && r.root[z(p)] == r.root[z(v)]);
        }
      }
      // 閉路の辺を 1 本除くと木（連結）になる
      assert(components(t, -1, r.cycle_edges[0]) == 1);
    }
    {  // CONN-10: 木に閉路を付け足して作るサボテン
      G c(1);
      int cycles = 0;
      for (int step = 0; step < 6; step++) {
        int at = ri(0, c.size() - 1);
        int len = ri(0, 4);  // 0 は橋で葉を足す
        if (len == 0) {
          c.adj.emplace_back();
          c.add_undirected_edge(at, c.size() - 1);
          continue;
        }
        cycles++;
        int prev = at;
        for (int i = 1; i < len; i++) {
          c.adj.emplace_back();
          c.add_undirected_edge(prev, c.size() - 1);
          prev = c.size() - 1;
        }
        c.add_undirected_edge(prev, at);
      }
      auto r = A::cactus(c);
      assert(static_cast<int>(r.cycles.size()) == cycles);
      std::vector<int> cnt(z(c.edge_count()), 0);
      for (int b : r.bridges) cnt[z(b)]++, assert(components(c, -1, b) == 2);
      for (std::size_t k = 0; k < r.cycles.size(); k++) {
        check_closed(c, r.cycle_vertices[k], r.cycles[k]);
        for (int e : r.cycles[k]) cnt[z(e)]++;
      }
      for (int x : cnt) assert(x == 1);
    }
  }
  {  // 例: 0↔1, 1→2
    G g(3);
    g.add_edge(0, 1), g.add_edge(1, 0), g.add_edge(1, 2);
    auto r = A::scc(g);
    assert(r.count == 2 && r.id[0] == r.id[1] && r.id[1] < r.id[2] && r.dag.edge_count() == 1);
  }
  return 0;
}
