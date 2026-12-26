#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <functional>
#include <map>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/graph/graph_extra.hpp"
#include "../../cpp/include/graph/shortest_path.hpp"
#include "../../cpp/include/graph/shortest_path_extra.hpp"

namespace A = amentorimaru;
using G = A::Graph<long long>;

static std::mt19937_64 mt(7);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }

static G random_graph(int n, int m, bool directed, int maxc = 9, int minc = 1) {
  G g(n);
  for (int i = 0; i < m; i++) {
    int u = ri(0, n - 1), v = ri(0, n - 1);
    if (directed) g.add_edge(u, v, ri(minc, maxc));
    else g.add_undirected_edge(u, v, ri(minc, maxc));
  }
  return g;
}

static G random_dag(int n, int m, int minc = 1, int maxc = 9) {
  G g(n);
  std::vector<int> p(static_cast<std::size_t>(n));
  for (int i = 0; i < n; i++) p[static_cast<std::size_t>(i)] = i;
  std::shuffle(p.begin(), p.end(), mt);
  for (int i = 0; i < m && n >= 2; i++) {
    int a = ri(0, n - 1), b = ri(0, n - 1);
    if (a == b) continue;
    if (a > b) std::swap(a, b);
    g.add_edge(p[static_cast<std::size_t>(a)], p[static_cast<std::size_t>(b)], ri(minc, maxc));
  }
  return g;
}

static std::vector<std::vector<long long>> floyd(const G& g) {
  const std::size_t n = static_cast<std::size_t>(g.size());
  std::vector<std::vector<long long>> d(n, std::vector<long long>(n, A::infinity<long long>()));
  for (std::size_t i = 0; i < n; i++) d[i][i] = 0;
  for (auto& e : g.edges) {
    auto& x = d[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)];
    x = std::min(x, e.cost);
  }
  for (std::size_t k = 0; k < n; k++)
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < n; j++)
        if (d[i][k] != A::infinity<long long>() && d[k][j] != A::infinity<long long>())
          d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
  return d;
}

static void check_cycle_directed(const G& g, const std::vector<int>& c) {
  assert(!c.empty());
  for (std::size_t i = 0; i < c.size(); i++) {
    auto& e = g.edges[static_cast<std::size_t>(c[i])];
    auto& f = g.edges[static_cast<std::size_t>(c[(i + 1) % c.size()])];
    assert(e.to == f.from);
  }
}

int main() {
  {  // GRAPH-02
    A::CSR<int> c(4, {{2, 10}, {0, 11}, {2, 12}, {3, 13}});
    assert(c.size() == 4 && c[1].size() == 0);
    std::vector<int> v(c[2].begin(), c[2].end());
    assert((v == std::vector<int>{10, 12}) && *c[0].begin() == 11);
  }
  for (int trial = 0; trial < 300; trial++) {
    const int n = ri(1, 7), m = ri(0, 9);
    {  // GRAPH-09: 閉路有無はトポロジカルソートと一致
      G g = random_graph(n, m, true);
      auto c = A::directed_cycle(g);
      assert(c.has_value() == !A::topological_sort(g).has_value());
      if (c) check_cycle_directed(g, *c);
    }
    {  // GRAPH-10: 閉路が無い ⇔ 森（m = n - 成分数）
      G g = random_graph(n, m, false);
      auto c = A::undirected_cycle(g);
      auto cc = A::connected_components(g);
      assert(c.has_value() == (g.edge_count() != n - cc.count));
      if (c) {
        std::set<int> ids(c->begin(), c->end());
        assert(ids.size() == c->size());
        // 辿れることを確認: 始点を決めて順に端点を移す
        auto& e0 = g.edges[static_cast<std::size_t>((*c)[0])];
        bool ok = false;
        for (int start : {e0.from, e0.to}) {
          int cur = start;
          bool good = true;
          for (int id : *c) {
            auto& e = g.edges[static_cast<std::size_t>(id)];
            if (e.from == cur) cur = e.to;
            else if (e.to == cur) cur = e.from;
            else { good = false; break; }
          }
          if (good && cur == start) ok = true;
        }
        assert(ok);
      }
    }
    for (int directed = 0; directed < 2; directed++) {  // GRAPH-11: 全探索と存在判定が一致
      G g = random_graph(n, std::min(m, 6), directed);
      const int me = g.edge_count();
      std::set<int> good_starts;
      std::vector<char> used(static_cast<std::size_t>(me), 0);
      std::function<bool(int, int)> rec = [&](int v, int k) {
        if (k == me) return true;
        for (auto& e : g[v]) {
          if (used[static_cast<std::size_t>(e.id)]) continue;
          used[static_cast<std::size_t>(e.id)] = 1;
          bool r = rec(e.to, k + 1);
          used[static_cast<std::size_t>(e.id)] = 0;
          if (r) return true;
        }
        return false;
      };
      for (int s = 0; s < n; s++) if (me > 0 && rec(s, 0)) good_starts.insert(s);
      auto check = [&](const A::Path& p, int s) {
        assert(static_cast<int>(p.edges.size()) == me && p.vertices.size() == p.edges.size() + 1);
        std::set<int> ids(p.edges.begin(), p.edges.end());
        assert(static_cast<int>(ids.size()) == me);
        assert(s < 0 || p.vertices[0] == s);
        for (std::size_t i = 0; i < p.edges.size(); i++) {
          auto& e = g.edges[static_cast<std::size_t>(p.edges[i])];
          int a = p.vertices[i], b = p.vertices[i + 1];
          assert((e.from == a && e.to == b) || (!directed && e.from == b && e.to == a));
        }
        if (me > 0) assert(good_starts.count(p.vertices[0]));
      };
      auto r = A::euler_path(g, directed);
      if (me == 0) {
        assert(r && r->edges.empty() && (r->vertices == std::vector<int>{0}));
      } else {
        assert(r.has_value() == !good_starts.empty());
        if (r) check(*r, -1);
        for (int s = 0; s < n; s++) {
          auto rs = A::euler_path(g, directed, s);
          assert(rs.has_value() == (good_starts.count(s) == 1));
          if (rs) check(*rs, s);
        }
      }
    }
    {  // GRAPH-12
      G g = random_dag(n, m);
      auto d = floyd(g);
      std::vector<std::pair<int, int>> qs;
      for (int i = 0; i < 150; i++) qs.push_back({ri(0, n - 1), ri(0, n - 1)});
      auto r = A::dag_reachability(g, qs);
      for (std::size_t i = 0; i < qs.size(); i++)
        assert(r[i] == (d[static_cast<std::size_t>(qs[i].first)][static_cast<std::size_t>(qs[i].second)] != A::infinity<long long>()));
    }
    {  // GRAPH-13: 区間辺を展開したグラフの Dijkstra と一致
      A::RangeEdgeGraph<long long> h(n);
      G flat(n);
      for (int i = 0; i < m; i++) {
        int l1 = ri(0, n), r1 = ri(0, n), l2 = ri(0, n), r2 = ri(0, n);
        if (l1 > r1) std::swap(l1, r1);
        if (l2 > r2) std::swap(l2, r2);
        long long c = ri(1, 9);
        h.add_range_edge(l1, r1, l2, r2, c);
        for (int a = l1; a < r1; a++) for (int b = l2; b < r2; b++) flat.add_edge(a, b, c);
      }
      int s = ri(0, n - 1);
      auto x = A::dijkstra(h.g, s);
      auto y = A::dijkstra(flat, s);
      for (int v = 0; v < n; v++) assert(x.dist[static_cast<std::size_t>(v)] == y.dist[static_cast<std::size_t>(v)]);
    }
    {  // GRAPH-14
      G g = random_graph(n, ri(0, n * n), false);
      std::vector<std::vector<char>> adj(static_cast<std::size_t>(n), std::vector<char>(static_cast<std::size_t>(n), 0));
      for (auto& e : g.edges) adj[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)] = adj[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.from)] = 1;
      G comp(n);
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (!adj[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)]) comp.add_undirected_edge(a, b);
      auto x = A::complement_components(g);
      auto y = A::connected_components(comp);
      assert(x.count == y.count && x.id == y.id);
    }
    {  // PATH-08
      G g = random_dag(n, m, -5, 9);
      std::vector<int> src{ri(0, n - 1)};
      auto sp = A::dag_path(g, src);
      auto lp = A::dag_path(g, src, true);
      // 全経路の列挙で確認
      const std::size_t un = static_cast<std::size_t>(n);
      std::vector<long long> mn(un, A::infinity<long long>()), mx(un, -A::infinity<long long>());
      std::function<void(int, long long)> rec = [&](int v, long long d) {
        mn[static_cast<std::size_t>(v)] = std::min(mn[static_cast<std::size_t>(v)], d);
        mx[static_cast<std::size_t>(v)] = std::max(mx[static_cast<std::size_t>(v)], d);
        for (auto& e : g[v]) rec(e.to, d + e.cost);
      };
      rec(src[0], 0);
      for (std::size_t v = 0; v < un; v++) {
        assert(static_cast<bool>(sp.reached[v]) == (mn[v] != A::infinity<long long>()));
        if (sp.reached[v]) assert(sp.dist[v] == mn[v] && lp.dist[v] == mx[v]);
      }
    }
    {  // PATH-09 / PATH-11 / PATH-12 / PATH-14
      G g = random_graph(n, m, true, 4, 0);
      auto d = floyd(g);
      int s = ri(0, n - 1);
      auto x = A::dial(g, s, 4);
      for (std::size_t v = 0; v < static_cast<std::size_t>(n); v++) {
        long long want = d[static_cast<std::size_t>(s)][v] == A::infinity<long long>() ? -1 : d[static_cast<std::size_t>(s)][v];
        assert(x.dist[v] == want);
        int t = static_cast<int>(v);
        assert(A::astar(g, s, t, [](int) { return 0; }) == want);
      }
      G neg = random_graph(n, m, true, 9, -3);
      auto j = A::johnson(neg);
      // 負閉路判定は Bellman-Ford と比べる
      bool negcyc = false;
      for (int v = 0; v < n; v++) {
        auto bf = A::bellman_ford(neg, v);
        for (auto st : bf.state) if (st == A::BellmanFord<long long>::NEG_INF) negcyc = true;
      }
      assert(j.has_value() == !negcyc);
      if (j) {
        auto fd = floyd(neg);
        assert(*j == fd);
      }
      // 最短閉路: d[v][u] + c(u→v) の最小（自己ループ含む）
      std::optional<long long> want;
      for (auto& e : g.edges) {
        auto back = d[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.from)];
        if (back == A::infinity<long long>()) continue;
        if (!want || back + e.cost < *want) want = back + e.cost;
      }
      assert(A::shortest_cycle(g) == want);
    }
    {  // PATH-14 無向: 単純閉路の全列挙と比較
      G g = random_graph(n, std::min(m, 7), false, 9, 0);
      std::optional<long long> want;
      const int me = g.edge_count();
      for (int mask = 1; mask < (1 << me); mask++) {
        // 辺集合が 1 つの閉路をなすか: 全頂点の次数が 0 か 2（自己ループは 2）で、辺が連結
        std::vector<int> deg(static_cast<std::size_t>(n), 0);
        G sub(n);
        long long w = 0;
        for (int i = 0; i < me; i++) if (mask >> i & 1) {
          auto& e = g.edges[static_cast<std::size_t>(i)];
          deg[static_cast<std::size_t>(e.from)]++, deg[static_cast<std::size_t>(e.to)]++;
          sub.add_undirected_edge(e.from, e.to);
          w += e.cost;
        }
        bool ok = true;
        int comps = 0;
        auto cc = A::connected_components(sub);
        std::set<int> used;
        for (int v = 0; v < n; v++) {
          if (deg[static_cast<std::size_t>(v)] != 0 && deg[static_cast<std::size_t>(v)] != 2) ok = false;
          if (deg[static_cast<std::size_t>(v)]) used.insert(cc.id[static_cast<std::size_t>(v)]);
        }
        comps = static_cast<int>(used.size());
        if (ok && comps == 1 && (!want || w < *want)) want = w;
      }
      assert(A::shortest_cycle_undirected(g) == want);
    }
    {  // PATH-13: 長さ L 以下の歩道を DFS で列挙して比べる（費用は正）
      G g = random_graph(n, m, true, 3, 1);
      int s = ri(0, n - 1), t = ri(0, n - 1), k = ri(1, 6);
      std::vector<long long> all;
      std::function<void(int, long long)> rec = [&](int v, long long d) {
        if (d > 10) return;
        if (v == t) all.push_back(d);
        for (auto& e : g[v]) rec(e.to, d + e.cost);
      };
      rec(s, 0);
      std::sort(all.begin(), all.end());
      auto r = A::k_shortest_walks(g, s, t, k);
      std::size_t small = 0;
      for (std::size_t i = 0; i < r.size(); i++) if (r[i] <= 10) assert(r[i] == all[i]), small++;
      if (r.size() < static_cast<std::size_t>(k)) assert(small == all.size());
    }
  }
  {  // PATH-10
    A::RadixHeap<int> h;
    std::multiset<unsigned long long> ref;
    unsigned long long last = 0;
    for (int it = 0; it < 20000; it++) {
      if (ref.empty() || mt() % 3) {
        unsigned long long k = last + mt() % 1000;
        if (mt() % 50 == 0) k = last + (mt() >> 2);
        h.push(k, 0);
        ref.insert(k);
      } else {
        assert(h.top_key() == *ref.begin());
        auto [k, v] = h.pop();
        (void)v;
        assert(k == *ref.begin());
        ref.erase(ref.begin());
        last = k;
      }
      assert(h.size() == ref.size());
    }
  }
  {  // 例: 0→1 が 5、0→2 が 1、2→1 が 2
    G g(3);
    g.add_edge(0, 1, 5), g.add_edge(0, 2, 1), g.add_edge(2, 1, 2);
    auto r = A::dial(g, 0, 5);
    assert((r.dist == std::vector<long long>{0, 3, 1}));
    assert((A::k_shortest_walks(g, 0, 1, 3) == std::vector<long long>{3, 5}));
  }
  return 0;
}
