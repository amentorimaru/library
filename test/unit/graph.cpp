#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/graph/graph.hpp"
#include "../../cpp/include/graph/mst.hpp"
#include "../../cpp/include/graph/shortest_path.hpp"
#include "../../cpp/include/tree/tree.hpp"

namespace A = amentorimaru;
using ll = long long;
using G = A::Graph<ll>;
static std::mt19937 mt(11);
static int rnd(int lo, int hi) { return lo + int(mt() % unsigned(hi - lo + 1)); }
static size_t z(int x) { return static_cast<size_t>(x); }

static void check_path(const G& g, const A::ShortestPath<ll>& sp, const std::vector<int>& src, int t) {
  auto p = sp.path(t);
  if (!sp.reachable(t)) {
    assert(!p);
    return;
  }
  assert(p && p->vertices.back() == t && p->edges.size() + 1 == p->vertices.size());
  assert(std::count(src.begin(), src.end(), p->vertices.front()));
  ll c = 0;
  for (size_t i = 0; i < p->edges.size(); i++) {
    auto& e = g.edges[z(p->edges[i])];
    bool fw = e.from == p->vertices[i] && e.to == p->vertices[i + 1];
    bool bw = e.to == p->vertices[i] && e.from == p->vertices[i + 1];
    assert(fw || bw);
    c += e.cost;
  }
  (void)c;
}

int main() {
  {  // guide の例
    G g(3);
    g.add_edge(0, 1, 5), g.add_edge(0, 2, 1), g.add_edge(2, 1, 2);
    assert((A::dijkstra(g, 0).dist == std::vector<ll>{0, 3, 1}));
    assert((A::bfs(g, 0).dist == std::vector<ll>{0, 1, 1}));
    G d(3);
    d.add_edge(0, 2), d.add_edge(1, 2);
    assert((*A::topological_sort(d, true) == std::vector<int>{0, 1, 2}));
    d.add_edge(2, 0);
    assert(!A::topological_sort(d));
    G t(4);
    t.add_undirected_edge(0, 1), t.add_undirected_edge(1, 2), t.add_undirected_edge(1, 3);
    A::RootedTree<ll> rt(t, 0);
    assert(rt.lca(2, 3) == 1 && rt.length(2, 3) == 2);
    G tri(3);
    tri.add_undirected_edge(0, 1, 1), tri.add_undirected_edge(1, 2, 2), tri.add_undirected_edge(0, 2, 5);
    auto f = A::kruskal(tri.size(), tri.edges);
    assert(f.cost == 3 && (f.edges == std::vector<int>{0, 1}));
  }
  for (int it = 0; it < 400; it++) {
    const int n = rnd(1, 8), m = rnd(0, 14);
    const ll INF = A::infinity<ll>();
    // 有向・非負
    G g(n), gu(n), g01(n), gneg(n);
    std::vector<std::vector<ll>> d(z(n), std::vector<ll>(z(n), INF)), du = d, d01 = d, dun = d, dneg = d;
    for (int i = 0; i < n; i++) d[z(i)][z(i)] = du[z(i)][z(i)] = d01[z(i)][z(i)] = dun[z(i)][z(i)] = dneg[z(i)][z(i)] = 0;
    for (int k = 0; k < m; k++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      ll c = rnd(0, 9), b = rnd(0, 1), w = rnd(-3, 9);
      g.add_edge(u, v, c), d[z(u)][z(v)] = std::min(d[z(u)][z(v)], c);
      g01.add_edge(u, v, b), d01[z(u)][z(v)] = std::min(d01[z(u)][z(v)], b);
      gu.add_undirected_edge(u, v, 1);
      dun[z(u)][z(v)] = dun[z(v)][z(u)] = std::min(dun[z(u)][z(v)], 1LL);
      gneg.add_edge(u, v, w), dneg[z(u)][z(v)] = std::min(dneg[z(u)][z(v)], w);
    }
    assert(!A::floyd_warshall(d) && !A::floyd_warshall(d01) && !A::floyd_warshall(dun));
    std::vector<int> src = {rnd(0, n - 1)};
    if (mt() % 2) src.push_back(rnd(0, n - 1));
    auto best = [&](const std::vector<std::vector<ll>>& dd, int v) {
      ll b = INF;
      for (int s : src) b = std::min(b, dd[z(s)][z(v)]);
      return b == INF ? -1 : b;
    };
    auto sp = A::dijkstra(g, src), s01 = A::zero_one_bfs(g01, src), sb = A::bfs(gu, src);
    for (int v = 0; v < n; v++) {
      assert(sp.dist[z(v)] == best(d, v) && s01.dist[z(v)] == best(d01, v) && sb.dist[z(v)] == best(dun, v));
      check_path(g, sp, src, v), check_path(g01, s01, src, v), check_path(gu, sb, src, v);
      if (auto p = sp.path(v)) {
        ll c = 0;
        for (int e : p->edges) c += g.edges[z(e)].cost;
        assert(c == sp.dist[z(v)]);
      }
    }
    // Bellman-Ford：負閉路を通れる頂点は下限なし
    bool negcyc = A::floyd_warshall(dneg);
    int s = src[0];
    auto bf = A::bellman_ford(gneg, s);
    std::vector<char> on_neg(z(n), 0);
    for (int x = 0; x < n; x++)
      if (dneg[z(x)][z(x)] < 0) on_neg[z(x)] = 1;
    assert(negcyc == (std::count(on_neg.begin(), on_neg.end(), 1) > 0));
    // 到達可能性（費用無視）
    std::vector<std::vector<char>> reach(z(n), std::vector<char>(z(n), 0));
    for (int i = 0; i < n; i++) reach[z(i)][z(i)] = 1;
    for (auto& e : gneg.edges) reach[z(e.from)][z(e.to)] = 1;
    for (int k = 0; k < n; k++)
      for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
          if (reach[z(i)][z(k)] && reach[z(k)][z(j)]) reach[z(i)][z(j)] = 1;
    for (int v = 0; v < n; v++) {
      bool neg = false;
      for (int x = 0; x < n; x++)
        if (on_neg[z(x)] && reach[z(s)][z(x)] && reach[z(x)][z(v)]) neg = true;
      if (!reach[z(s)][z(v)]) assert(bf.state[z(v)] == A::BellmanFord<ll>::UNREACHABLE);
      else if (neg) assert(bf.state[z(v)] == A::BellmanFord<ll>::NEG_INF);
      else assert(bf.state[z(v)] == A::BellmanFord<ll>::FINITE && bf.dist[z(v)] == dneg[z(s)][z(v)]);
    }
    // 逆グラフ
    auto r = A::reversed(g);
    for (auto& e : r.edges) assert(g.edges[z(e.id)].from == e.to && g.edges[z(e.id)].to == e.from);
    // DFS 順
    auto o = A::dfs_order(gu);
    assert(o.pre.size() == z(n) && o.post.size() == z(n));
    std::vector<int> pos(z(n)), fin(z(n));
    for (int i = 0; i < n; i++) pos[z(o.pre[z(i)])] = i, fin[z(o.post[z(i)])] = i;
    for (int v = 0; v < n; v++)
      if (o.parent[z(v)] >= 0) assert(pos[z(o.parent[z(v)])] < pos[z(v)] && fin[z(o.parent[z(v)])] > fin[z(v)]);
    // DFS 木では無向グラフの非木辺は祖先・子孫を結ぶ
    for (auto& e : gu.edges) {
      int a = e.from, b = e.to;
      if (pos[z(a)] > pos[z(b)]) std::swap(a, b);
      assert(pos[z(b)] < pos[z(a)] + 1 || fin[z(b)] <= fin[z(a)]);
    }
    // 連結成分
    auto cc = A::connected_components(gu);
    for (int a = 0; a < n; a++)
      for (int b = 0; b < n; b++) assert((cc.id[z(a)] == cc.id[z(b)]) == (dun[z(a)][z(b)] != INF));
    assert(cc.count == *std::max_element(cc.id.begin(), cc.id.end()) + 1);
    // 二部判定
    auto bp = A::bipartite(gu);
    bool brute = false;
    for (int mask = 0; mask < (1 << n) && !brute; mask++) {
      bool ok = true;
      for (auto& e : gu.edges) ok &= ((mask >> e.from) & 1) != ((mask >> e.to) & 1);
      brute = ok;
    }
    assert(bp.ok == brute);
    if (bp.ok) {
      for (auto& e : gu.edges) assert(bp.color[z(e.from)] != bp.color[z(e.to)]);
    } else {
      auto& c = bp.odd_cycle;
      assert(c.size() % 2 == 1);
      assert(std::set<int>(c.begin(), c.end()).size() == c.size());
      for (size_t i = 0; i < c.size(); i++) assert(dun[z(c[i])][z(c[(i + 1) % c.size()])] == 1 || (c.size() == 1));
    }
    // トポロジカルソート
    auto ts = A::topological_sort(g);
    bool cyc = false;
    for (int x = 0; x < n; x++)
      for (int y = 0; y < n; y++)
        if (x != y && d[z(x)][z(y)] != INF && d[z(y)][z(x)] != INF) cyc = true;
    for (auto& e : g.edges)
      if (e.from == e.to) cyc = true;
    assert(bool(ts) == !cyc);
    if (ts) {
      std::vector<int> p(z(n));
      for (int i = 0; i < n; i++) p[z((*ts)[z(i)])] = i;
      for (auto& e : g.edges) assert(p[z(e.from)] < p[z(e.to)]);
      auto lex = A::topological_sort(g, true);
      std::vector<int> perm(z(n));
      for (int i = 0; i < n; i++) perm[z(i)] = i;
      do {  // 辞書順最小を全探索で確認
        std::vector<int> q(z(n));
        for (int i = 0; i < n; i++) q[z(perm[z(i)])] = i;
        bool ok = true;
        for (auto& e : g.edges) ok &= q[z(e.from)] < q[z(e.to)];
        if (ok) break;
      } while (std::next_permutation(perm.begin(), perm.end()));
      assert(*lex == perm);
    }
    // Kruskal：全部分集合のうち全域森の最小費用と一致
    if (m <= 10) {
      G w(n);
      for (int k = 0; k < m; k++) w.add_undirected_edge(rnd(0, n - 1), rnd(0, n - 1), rnd(0, 5));
      auto f = A::kruskal(n, w.edges);
      int comp = A::connected_components(w).count;
      ll bestc = INF;
      for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(unsigned(mask)) != n - comp) continue;
        A::DSU ds(n);
        bool ok = true;
        ll c = 0;
        for (int k = 0; k < m; k++)
          if (mask >> k & 1) {
            auto& e = w.edges[z(k)];
            if (ds.same(e.from, e.to)) ok = false;
            ds.merge(e.from, e.to), c += e.cost;
          }
        if (ok) bestc = std::min(bestc, c);
      }
      assert(f.cost == bestc && int(f.edges.size()) == n - comp);
    }
  }
  // 木
  for (int it = 0; it < 500; it++) {
    const int n = rnd(1, 12);
    G t(n);
    for (int v = 1; v < n; v++) t.add_undirected_edge(rnd(0, v - 1), v, rnd(0, 9));
    int root = rnd(0, n - 1);
    A::RootedTree<ll> rt(t, root);
    // 愚直：全点対の経路を BFS で
    std::vector<std::vector<int>> par(z(n));
    for (int s = 0; s < n; s++) {
      auto b = A::bfs(t, s);
      par[z(s)] = b.prev_vertex;
    }
    auto naive_path = [&](int u, int v) {  // v を始点とする BFS 木で u から辿る
      std::vector<int> p;
      for (int x = u; x != -1; x = par[z(v)][z(x)]) p.push_back(x);
      return p;
    };
    auto dj = A::dijkstra(t, root);
    for (int v = 0; v < n; v++) {
      assert(rt.dist[z(v)] == dj.dist[z(v)]);
      assert(rt.depth[z(v)] == int(naive_path(v, root).size()) - 1);
      // 部分木と Euler Tour
      int cnt = 0;
      for (int u = 0; u < n; u++) {
        auto p = naive_path(u, root);
        bool desc = std::count(p.begin(), p.end(), v) > 0;
        cnt += desc;
        bool in_range = rt.in[z(v)] <= rt.in[z(u)] && rt.in[z(u)] < rt.out[z(v)];
        assert(desc == in_range);
      }
      assert(rt.size[z(v)] == cnt && rt.order[z(rt.in[z(v)])] == v);
      for (int k = 0; k <= n; k++) {
        auto p = naive_path(v, root);
        assert(rt.kth_ancestor(v, k) == (k < int(p.size()) ? p[z(k)] : -1));
      }
    }
    for (int u = 0; u < n; u++)
      for (int v = 0; v < n; v++) {
        auto p = naive_path(u, v);
        assert(rt.path(u, v) == p);
        int l = rt.lca(u, v), best = -1;
        for (int x : p)
          if (best < 0 || rt.depth[z(x)] < rt.depth[z(best)]) best = x;
        assert(l == best && rt.length(u, v) == int(p.size()) - 1);
        ll c = 0;
        for (size_t i = 0; i + 1 < p.size(); i++) c += A::dijkstra(t, p[i]).dist[z(p[i + 1])];
        assert(rt.distance(u, v) == c);
        for (int k = 0; k <= n; k++) assert(rt.jump(u, v, k) == (k < int(p.size()) ? p[z(k)] : -1));
      }
    // 直径
    auto dm = A::diameter(t);
    ll L = 0;
    std::vector<ll> ecc(z(n), 0);
    for (int s = 0; s < n; s++) {
      auto b = A::dijkstra(t, s);
      for (int v = 0; v < n; v++) L = std::max(L, b.dist[z(v)]), ecc[z(s)] = std::max(ecc[z(s)], b.dist[z(v)]);
    }
    assert(dm.length == L && rt.distance(dm.path.front(), dm.path.back()) == L);
    assert(dm.path == rt.path(dm.path.front(), dm.path.back()));
    assert(!dm.centers.empty());
    // 直径上の頂点のうち離心率が最小（直径上の頂点では max(d(a,x), L-d(a,x)) が離心率に等しい）
    ll me = INT64_MAX;
    for (int v : dm.path) me = std::min(me, ecc[z(v)]);
    for (int c : dm.centers) assert(ecc[z(c)] == me);
  }
  std::puts("graph: ok");
}
