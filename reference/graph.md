# グラフ（`graph/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## graph/connectivity.hpp

CONN-01 強連結成分分解と縮約 DAG / CONN-02 Lowlink・橋・関節点 / CONN-03 二辺連結成分分解

```cpp
#include "graph/connectivity.hpp"
```

- **SccResult**　`template <typename T = long long> struct SccResult`<br>強連結成分分解の結果（成分数 count、成分番号 id、成分の頂点 groups、縮約 DAG dag）
- `template <typename T> SccResult<T> scc(const Graph<T>& g)`<br>有向グラフを強連結成分分解する（id はトポロジカル順）。O(n + m log m)
- **LowLink**　`struct LowLink`<br>lowlink の結果（ord、low、橋 bridges、関節点 articulation）
- `template <typename T> LowLink lowlink(const Graph<T>& g)`<br>無向グラフの橋と関節点を求める。O(n + m)
- **TwoEdgeCC**　`struct TwoEdgeCC`<br>二辺連結成分の結果（count、id、groups、橋でつないだ森 tree）
- `template <typename T> TwoEdgeCC two_edge_connected_components(const Graph<T>& g)`<br>無向グラフを二辺連結成分に分解する。O(n + m)
- **BiconnectedComponents**　`struct BiconnectedComponents`<br>二重連結成分の結果（各ブロックの辺 blocks・頂点 block_vertices、Block-Cut Tree）
- `template <typename T> BiconnectedComponents biconnected_components(const Graph<T>& g)`<br>無向グラフを二重連結成分に分解し Block-Cut Tree を作る。O(n + m log m)
- `template <typename T> std::vector<int> dominator_tree(const Graph<T>& g, int root)`<br>各頂点の直近支配点を返す（root は root、到達不可は −1）。O((n + m) log n)
- **TwoSat**　`struct TwoSat`<br>2-SAT
  - `explicit TwoSat(int n_)`<br>変数 n 個で作る
  - `void add_clause(int i, bool f, int j, bool h)`<br>節「x_i == f または x_j == h」を加える。O(1)
  - `void add_unit(int i, bool f)`<br>x_i == f を加える。O(1)
  - `bool satisfiable()`<br>充足可能か判定する。O(n + 節数)
  - `const std::vector<bool>& answer() const`<br>satisfiable() の後の割当を返す。O(1)
- **FunctionalGraph**　`struct FunctionalGraph`<br>Functional Graph（各頂点の行き先が 1 つ）の閉路と木の分解
  - メンバ　`std::vector<int> to, cycle_id, entry, depth, pos`<br>行き先 to、行き着く閉路 cycle_id、最初に入る閉路上の点 entry、そこまでの手数 depth、閉路内の位置 pos
  - メンバ　`std::vector<std::vector<int>> cycles`<br>各閉路の頂点（辿る順）
  - `explicit FunctionalGraph(const std::vector<int>& to_)`<br>行き先の列 to から作る。O(n)
  - `int size() const`<br>頂点数を返す。O(1)
  - `long long distance(int u, int v) const`<br>u から v への最小手数を返す（届かなければ −1）。O(1)
  - `int jump(int v, long long k)`<br>v の k 手先を返す。O(log n)（初回 O(n log n)）
- **Namori**　`struct Namori`<br>なもりグラフの分解結果（閉路 cycle・その辺 cycle_edges、閉路上か on_cycle、付属木の根 root・親 parent）
- `template <typename T> Namori namori(const Graph<T>& g)`<br>連結で辺数 = 頂点数の無向グラフを閉路と付属木に分解する。O(n)
- **Cactus**　`struct Cactus`<br>サボテングラフの分解結果（橋 bridges、各閉路の辺 cycles・頂点 cycle_vertices）
- `template <typename T> Cactus cactus(const Graph<T>& g)`<br>サボテングラフを橋と閉路に分解する。O(n + m)

## graph/dsu.hpp

UF-01 DSU と成分数

```cpp
#include "graph/dsu.hpp"
```

- **DSU**　`struct DSU`<br>Union-Find（素集合データ構造）
  - `explicit DSU(int n = 0)`<br>n 個の単点集合で作る。O(n)
  - `int merge(int a, int b)`<br>a と b の成分を併合し、代表元を返す。償却 O(α(n))
  - `bool same(int a, int b)`<br>同じ成分か。償却 O(α(n))
  - `int leader(int v)`<br>代表元を返す。償却 O(α(n))
  - `int size(int v)`<br>v の成分の大きさを返す。償却 O(α(n))
  - `int count() const`<br>成分の数を返す。O(1)
  - `std::vector<std::vector<int>> groups()`<br>全成分の頂点の列（各成分は昇順）を返す。O(n)

## graph/dsu_extra.hpp

UF-04 部分永続 DSU / UF-05 永続 DSU / UF-06 区間並列 Union-Find / UF-07 Union-Find 木

```cpp
#include "graph/dsu_extra.hpp"
```

- **PartiallyPersistentDSU**　`struct PartiallyPersistentDSU`<br>部分永続 Union-Find（過去の時刻の状態を問い合わせる）
  - `explicit PartiallyPersistentDSU(int n)`<br>n 個の単点集合で作る。O(n)
  - `int now() const`<br>現在の時刻（merge の回数）を返す。O(1)
  - `int leader(int v, int time) const`<br>時刻 time の代表元を返す。O(log n)
  - `int leader(int v) const`<br>現在の代表元を返す。O(log n)
  - `bool same(int a, int b, int time) const`<br>時刻 time に同じ成分か。O(log n)
  - `int size(int v, int time) const`<br>時刻 time の成分の大きさを返す。O(log n)
  - `int merge(int a, int b)`<br>併合して時刻を 1 進め、新しい時刻を返す。O(log n)
- **PersistentDSU**　`struct PersistentDSU`<br>永続 Union-Find（版ごとの状態を残す）
  - `explicit PersistentDSU(int n_)`<br>n 個の単点集合を版 0 として作る。O(n)
  - `int versions() const`<br>版の数を返す。O(1)
  - `int leader(int ver, int v) const`<br>版 ver の代表元を返す。O(log² n)
  - `bool same(int ver, int a, int b) const`<br>版 ver で同じ成分か。O(log² n)
  - `int size(int ver, int v) const`<br>版 ver の成分の大きさを返す。O(log² n)
  - `int merge(int ver, int a, int b)`<br>版 ver で a, b を併合した新しい版の番号を返す。O(log² n)
- **RangeParallelDSU**　`struct RangeParallelDSU`<br>区間どうしをまとめて併合する Union-Find
  - `explicit RangeParallelDSU(int n_)`<br>n 個の単点集合で作る。O(n log n)
  - `template <typename F> void merge(int a, int b, int len, F f)`<br>全 i < len で a+i と b+i を併合し、別成分だった組ごとに f(x, y) を呼ぶ。全体 O((n log n + q) α(n))
  - `void merge(int a, int b, int len)`<br>全 i < len で a+i と b+i を併合する
  - `int leader(int v)`<br>代表元を返す。償却 O(α(n))
  - `bool same(int a, int b)`<br>同じ成分か。償却 O(α(n))
  - `int size(int v)`<br>成分の大きさを返す。償却 O(α(n))
  - `int count() const`<br>成分の数を返す。O(1)
- **UnionFindTree**　`struct UnionFindTree`<br>辺を順に併合したときの併合木（Union-Find 木）
  - `UnionFindTree(int n_, const std::vector<std::pair<int, int>>& edges)`<br>edges を順に併合して作る。O(n log n + m α(n))
  - `int first_time(int u, int v) const`<br>u と v が初めて同じ成分になった辺の添字を返す（u == v は −1、別のままなら −2）。O(log n)
- `template <typename F> void offline_dynamic_connectivity(int n, const std::vector<std::tuple<int, int, int>>& ops, F on_query)`<br>辺の追加・削除と連結性の質問をオフラインで処理する（質問で on_query(i, dsu)）。O(q log q log n)

## graph/flow.hpp

FLOW-01 最大流と最小カット / FLOW-02 最小費用流と slope / FLOW-03 上下限制約付きフロー

```cpp
#include "graph/flow.hpp"
```

- **MaxFlow**　`template <typename Cap = long long> struct MaxFlow`<br>最大流（Dinic）
  - **EdgeInfo**　`struct EdgeInfo`<br>辺の情報 {from, to, cap, flow}
  - `explicit MaxFlow(int n_ = 0)`<br>n 頂点で作る
  - `int add_edge(int from, int to, Cap cap)`<br>容量 cap の辺 from → to を加え、辺番号を返す。O(1)
  - `EdgeInfo get_edge(int i) const`<br>辺 i の情報を返す。O(1)
  - `std::vector<EdgeInfo> edges() const`<br>全辺の情報を返す。O(m)
  - `void change_edge(int i, Cap cap, Cap flow)`<br>辺 i の容量と流量を変える。O(1)
  - `Cap flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`<br>s から t へ（limit まで）流し、追加で流した量を返す。O(n² m)
  - `std::vector<bool> min_cut(int s) const`<br>直前の flow の後に s から残余グラフで届く頂点（最小カットの s 側）を返す。O(n + m)
- **MinCostFlow**　`template <typename Cap = long long, typename Cost = long long> struct MinCostFlow`<br>最小費用流（負の費用の辺も可）
  - **EdgeInfo**　`struct EdgeInfo`<br>辺の情報 {from, to, cap, flow, cost}
  - `explicit MinCostFlow(int n_ = 0)`<br>n 頂点で作る
  - `int add_edge(int from, int to, Cap cap, Cost cost)`<br>容量 cap・単価 cost の辺 from → to を加え、辺番号を返す。O(1)
  - `EdgeInfo get_edge(int i) const`<br>辺 i の情報を返す。O(1)
  - `std::vector<EdgeInfo> edges() const`<br>全辺の情報を返す。O(m)
  - `std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`<br>流量と費用の折れ点列（先頭 {0, 0}）を返す。O(F (n + m) log m)
  - `std::pair<Cap, Cost> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`<br>s から t へ limit まで流し {流量, 費用} を返す。O(F (n + m) log m)
  - `std::optional<Cost> exact(int s, int t, Cap f)`<br>流量ちょうど f の最小費用を返す（流せなければ nullopt）。O(F (n + m) log m)
- **BoundedFlow**　`template <typename Cap = long long> struct BoundedFlow`<br>流量の下限・上限つきフロー
  - `explicit BoundedFlow(int n_)`<br>n 頂点で作る
  - `int add_edge(int u, int v, Cap lo, Cap hi)`<br>流量が [lo, hi] の辺 u → v を加え、辺番号を返す。O(1)
  - `Cap flow_of(int i) const`<br>辺 i の流量を返す。O(1)
  - `bool circulation()`<br>全辺の制約を満たす循環流があるか。最大流 1 回
  - `std::optional<Cap> max_flow(int s, int t)`<br>制約を満たす s → t 最大流量を返す（不可能なら nullopt）。最大流 2 回
- **ProjectSelection**　`struct ProjectSelection`<br>燃やす埋める問題（2 値変数の費用最小化を最小カットで解く）
  - `explicit ProjectSelection(int n_)`<br>変数 n 個で作る
  - `void add_linear(int i, long long a)`<br>x_i = 1 のとき費用 a を加える。O(1)
  - `void add_unary(int i, long long c0, long long c1)`<br>x_i = 0 なら c0、1 なら c1 の費用を加える。O(1)
  - `void add_if(int i, int a, int j, int b, long long c)`<br>x_i == a かつ x_j == b なら費用 c（>= 0、a != b）を加える。O(1)
  - `void add_pair(int i, int j, long long c00, long long c01, long long c10, long long c11)`<br>(x_i, x_j) ごとの費用を加える（c01 + c10 >= c00 + c11）。O(1)
  - `std::pair<long long, std::vector<int>> solve() const`<br>{最小費用, 割当} を返す。最大流 1 回
- `template <typename T> std::pair<T, std::vector<int>> stoer_wagner(std::vector<std::vector<T>> w)`<br>重み行列の無向大域最小カット {重み, 片側の頂点} を返す。O(n³)
- **GomoryHuTree**　`template <typename Cap = long long> struct GomoryHuTree`<br>Gomory-Hu 木（全点対の最小カット）
  - `GomoryHuTree(int n_, const std::vector<std::tuple<int, int, Cap>>& edges)`<br>n 頂点と無向辺 {u, v, cap} から作る。最大流 n − 1 回
  - `Cap min_cut(int u, int v) const`<br>u と v の最小カットの値を返す。O(n)

## graph/graph.hpp

GRAPH-01 辺番号付き隣接リスト / GRAPH-03 逆グラフ / GRAPH-04 反復 DFS と行き帰り順

```cpp
#include "graph/graph.hpp"
```

- **Edge**　`template <typename T = long long> struct Edge`<br>辺 {from, to, cost, id}
- **Graph**　`template <typename T = long long> struct Graph`<br>辺番号付きの隣接リスト
  - メンバ　`std::vector<std::vector<Edge<T>>> adj`<br>隣接リスト（adj[v] は v から出る辺）
  - メンバ　`std::vector<Edge<T>> edges`<br>追加した順の辺（edges[id]）
  - `explicit Graph(int n = 0)`<br>n 頂点 0 辺で作る。O(n)
  - `int size() const`<br>頂点数を返す。O(1)
  - `int edge_count() const`<br>辺数を返す。O(1)
  - `const std::vector<Edge<T>>& operator[](int v) const`<br>v から出る辺の列を返す。O(1)
  - `int add_edge(int u, int v, T cost = 1)`<br>有向辺 u → v を追加し、辺番号を返す。O(1)
  - `int add_undirected_edge(int u, int v, T cost = 1)`<br>無向辺（両向きを同じ番号）を追加し、辺番号を返す。O(1)
  - `void read(int m, bool directed, bool weighted, bool one_indexed = true, std::istream& is = std::cin)`<br>m 本の辺を読む（有向か、重み付きか、1 始まりか）。O(m)
- `template <typename T> Graph<T> reversed(const Graph<T>& g)`<br>全辺を逆向きにしたグラフを返す（辺番号は同じ）。O(n + m)
- **DfsOrder**　`struct DfsOrder`<br>dfs_order の結果（行きがけ順 pre、帰りがけ順 post、親 parent）
- `template <typename T> DfsOrder dfs_order(const Graph<T>& g, int root = -1)`<br>再帰なしの DFS で行きがけ順・帰りがけ順・親を返す（root = −1 なら全頂点から）。O(n + m)
- **Components**　`struct Components`<br>連結成分の数 count と各頂点の成分番号 id
- `template <typename T> Components connected_components(const Graph<T>& g)`<br>無向グラフの連結成分を返す。O(n + m)
- **Bipartite**　`struct Bipartite`<br>二部判定の結果（ok、色 color、奇閉路 odd_cycle）
- `template <typename T> Bipartite bipartite(const Graph<T>& g)`<br>無向グラフを二部判定し、二部でなければ奇閉路を返す。O(n + m)
- `template <typename T> std::optional<std::vector<int>> topological_sort(const Graph<T>& g, bool lexicographic = false)`<br>トポロジカル順を返す（閉路なら nullopt、lexicographic で辞書順最小）。O(n + m)（辞書順は O(n + m log n)）

## graph/graph_extra.hpp

GRAPH-02 CSR / GRAPH-09 有向閉路復元 / GRAPH-10 無向閉路復元 / GRAPH-11 Euler 路

```cpp
#include "graph/graph_extra.hpp"
```

- **CSR**　`template <typename E> struct CSR`<br>CSR 形式の隣接リスト
  - `CSR(int n, const std::vector<std::pair<int, E>>& edges)`<br>{始点, 値} の列から作る（同じ始点は入力順）。O(n + m)
  - `int size() const`<br>頂点数を返す。O(1)
  - `Range operator[](int v) const`<br>v の要素の範囲（range-for 可）を返す。O(1)
- `template <typename T> std::optional<std::vector<int>> directed_cycle(const Graph<T>& g)`<br>有向閉路の辺番号の列を返す（無ければ nullopt）。O(n + m)
- `template <typename T> std::optional<std::vector<int>> undirected_cycle(const Graph<T>& g)`<br>無向グラフの閉路の辺番号の列を返す（無ければ nullopt）。O(n + m)
- `template <typename T> std::optional<Path> euler_path(const Graph<T>& g, bool directed, int start = -1)`<br>全辺を 1 度ずつ通る路（Euler 路）を返す（無ければ nullopt）。O(n + m)
- `template <typename T> std::vector<bool> dag_reachability(const Graph<T>& g, const std::vector<std::pair<int, int>>& queries)`<br>DAG で各質問 {s, t} について s から t へ行けるかを返す。O((n + m) ⌈q / 64⌉)
- **RangeEdgeGraph**　`template <typename T = long long> struct RangeEdgeGraph`<br>区間から区間へ辺を張れるグラフ（補助頂点つき）
  - メンバ　`Graph<T> g`<br>補助頂点込みの Graph（頂点 0..n−1 が元の点）
  - `explicit RangeEdgeGraph(int n_)`<br>n 頂点で作る。O(n)
  - `int add_edge(int u, int v, T c)`<br>点 u から点 v へ費用 c の辺を加える。O(1)
  - `void add_range_edge(int l1, int r1, int l2, int r2, T c)`<br>[l1, r1) の各点から [l2, r2) の各点へ費用 c の辺を加える。O(log n)
- **ComplementComponents**　`struct ComplementComponents`<br>補グラフの連結成分（count、id）
- `template <typename T> ComplementComponents complement_components(const Graph<T>& g)`<br>無向グラフの補グラフの連結成分を返す。O(n + m)

## graph/graph_search.hpp

MST-08 最小頂点被覆の小サイズ探索 / MST-09 最大独立集合 / MST-10 最大クリーク / MST-11 極大クリーク列挙

```cpp
#include "graph/graph_search.hpp"
```

- `template <typename T> std::optional<std::vector<int>> vertex_cover_at_most(const Graph<T>& g, int k)`<br>大きさ k 以下の頂点被覆を返す（無ければ nullopt）。O(2^k (n + m))
- `template <typename T> std::vector<int> maximum_independent_set(const Graph<T>& g)`<br>最大独立集合を返す（n <= 64、40 程度まで実用）。指数時間
- `template <typename T> std::vector<int> maximum_clique(const Graph<T>& g)`<br>最大クリークを返す（n <= 64）。指数時間
- `template <typename T, typename F> void maximal_cliques(const Graph<T>& g, F f)`<br>全極大クリークについて f(頂点の昇順列) を呼ぶ（n <= 64）。指数時間
- `template <typename T> int chromatic_number(const Graph<T>& g)`<br>彩色数を返す（n <= 30、自己ループがあれば −1）。O(2^n n)
- `template <typename T, typename F> void for_each_triangle(const Graph<T>& g, F f)`<br>単純グラフの三角形ごとに f(a, b, c) を呼ぶ。O(n + m√m)
- `template <typename T> std::optional<std::array<int, 4>> four_cycle(const Graph<T>& g)`<br>長さ 4 の閉路を 1 つ返す（無ければ nullopt）。O(n² + m)

## graph/matching.hpp

FLOW-08 二部最大マッチング / FLOW-09 二部グラフの最小頂点被覆 / FLOW-10 一般グラフ最大マッチング

```cpp
#include "graph/matching.hpp"
```

- **BipartiteMatching**　`struct BipartiteMatching`<br>二部グラフの最大マッチング（Hopcroft–Karp）
  - メンバ　`std::vector<int> match_l, match_r, dist`<br>左の相手 match_l・右の相手 match_r（無ければ −1）
  - `BipartiteMatching(int l, int r)`<br>左 l 頂点・右 r 頂点で作る
  - `void add_edge(int l, int r)`<br>辺 (l, r) を加える。O(1)
  - `int solve()`<br>最大マッチングの大きさを返す。O(m √n)
  - `std::vector<std::pair<int, int>> pairs() const`<br>マッチした {l, r} の列を返す。O(L)
  - `std::pair<std::vector<int>, std::vector<int>> min_vertex_cover() const`<br>solve() 後の最小頂点被覆 {左の頂点, 右の頂点} を返す。O(n + m)
- `std::vector<int> general_matching(int n, const std::vector<std::pair<int, int>>& edges)`<br>一般グラフの最大マッチングの相手 mate を返す（無ければ −1）。O(n³)
- **WeightedMatching**　`struct WeightedMatching`<br>一般グラフの最大重みマッチング
  - `explicit WeightedMatching(int n_)`<br>n 頂点で作る。O(n²)
  - `void add_edge(int u, int v, long long w)`<br>重み w（正の整数）の辺を加える。O(1)
  - `std::pair<long long, std::vector<int>> solve()`<br>{重みの和, 相手 mate} を返す。O(n³)
- `template <typename T> std::pair<T, std::vector<int>> hungarian(const std::vector<std::vector<T>>& a)`<br>n × m（n <= m）の費用表で行ごとに相異なる列を割り当てる最小費用 {費用, 列} を返す。O(n² m)
- `std::vector<int> stable_matching(const std::vector<std::vector<int>>& pa, const std::vector<std::vector<int>>& pb)`<br>左に最適な安定マッチング（左 i の相手）を返す。O(n²)
- `template <typename T> std::vector<std::vector<int>> dag_path_cover(const Graph<T>& g)`<br>DAG の最小パス被覆（道ごとの頂点列）を返す。O(m √n)
- `std::vector<int> bipartite_edge_coloring(int L, int R, const std::vector<std::pair<int, int>>& edges)`<br>二部グラフの辺を最大次数 Δ 色で塗り、辺ごとの色を返す。O(m (n + Δ))

## graph/mst.hpp

MST-01 Kruskal 法

```cpp
#include "graph/mst.hpp"
```

- **SpanningForest**　`template <typename T = long long> struct SpanningForest`<br>全域森（費用の総和 cost と採用した辺番号 edges）
- `template <typename T> SpanningForest<T> kruskal(int n, const std::vector<Edge<T>>& edges)`<br>最小全域森を返す（Kruskal 法）。O(n + m log m)

## graph/mst_extra.hpp

MST-02 Prim 法 / MST-03 Borůvka 法 / MST-04 Manhattan MST / MST-05 有向最小全域木

```cpp
#include "graph/mst_extra.hpp"
```

- **PrimResult**　`template <typename T = long long> struct PrimResult`<br>Prim 法の結果（cost と親 parent）
- `template <typename T> PrimResult<T> prim(const std::vector<std::vector<T>>& w)`<br>重み行列の最小全域木を返す（Prim 法）。O(n²)
- `template <typename T> SpanningForest<T> boruvka(int n, const std::vector<Edge<T>>& edges)`<br>最小全域森を返す（Borůvka 法）。O((n + m) log n)
- `template <typename T> std::pair<T, std::vector<std::pair<int, int>>> manhattan_mst(const std::vector<T>& xs, const std::vector<T>& ys)`<br>平面上の点の L1 距離での最小全域木 {費用, 辺} を返す。O(n log n)
- **DirectedMst**　`template <typename T = long long> struct DirectedMst`<br>有向最小全域木の結果（cost、親 parent、採用辺 parent_edge）
- `template <typename T> std::optional<DirectedMst<T>> directed_mst(int n, const std::vector<Edge<T>>& edges, int root)`<br>root からの有向最小全域木を返す（届かない点があれば nullopt）。O(m log n)
- `long long count_spanning_trees(int n, const std::vector<std::pair<int, int>>& edges, long long mod = 998244353)`<br>無向グラフの全域木の個数 mod 素数を返す。O(n³ + m)
- `long long count_arborescences(int n, const std::vector<std::pair<int, int>>& edges, int root, long long mod = 998244353)`<br>root から各点へ向かう有向全域木の個数 mod 素数を返す。O(n³ + m)
- `template <typename T> T steiner_tree(const Graph<T>& g, const std::vector<int>& terminals)`<br>terminals をすべてつなぐ最小費用を返す（つなげなければ −1）。O(3^k n + 2^k (n + m) log m)

## graph/rollback_dsu.hpp

UF-03 復元可能 DSU（経路圧縮なし、サイズ併合）

```cpp
#include "graph/rollback_dsu.hpp"
```

- **RollbackDSU**　`struct RollbackDSU`<br>併合を取り消せる Union-Find
  - `explicit RollbackDSU(int n = 0)`<br>n 個の単点集合で作る。O(n)
  - `int leader(int v) const`<br>代表元を返す。O(log n)
  - `bool same(int a, int b) const`<br>同じ成分か。O(log n)
  - `int size(int v) const`<br>成分の大きさを返す。O(log n)
  - `int count() const`<br>成分の数を返す。O(1)
  - `bool merge(int a, int b)`<br>併合して true（同じ成分なら false）。どちらも履歴に積む。O(log n)
  - `void undo()`<br>最後の merge を取り消す。O(1)
  - `int snapshot() const`<br>現在の履歴位置を返す。O(1)
  - `void rollback(int t)`<br>履歴位置 t まで戻す。O(取り消す回数)

## graph/shortest_path.hpp

PATH-01 BFS / PATH-02 多始点 BFS / PATH-03 0-1 BFS / PATH-04 Dijkstra / PATH-05 経路と辺列の復元

```cpp
#include "graph/shortest_path.hpp"
```

- **Path**　`struct Path`<br>経路（頂点列 vertices と辺番号の列 edges）
- **ShortestPath**　`template <typename T = long long> struct ShortestPath`<br>単一始点最短路の結果
  - メンバ　`std::vector<T> dist`<br>最寄りの始点からの距離（未到達は −1）
  - メンバ　`std::vector<int> prev_vertex, prev_edge`<br>最短路木での直前の頂点と辺番号（始点と未到達は −1）
  - `bool reachable(int v) const`<br>v に到達したか。O(1)
  - `std::optional<Path> path(int t) const`<br>始点から t への経路を返す（未到達なら nullopt）。O(経路長)
- `template <typename T, typename S> ShortestPath<T> bfs(const Graph<T>& g, const S& sources)`<br>辺数で測る最短路（BFS、始点は 1 個か vector）。O(n + m)
- `template <typename T, typename S> ShortestPath<T> zero_one_bfs(const Graph<T>& g, const S& sources)`<br>費用 0 / 1 の最短路（0-1 BFS）。O(n + m)
- `template <typename T, typename S> ShortestPath<T> dijkstra(const Graph<T>& g, const S& sources)`<br>非負費用の最短路（Dijkstra）。O((n + m) log m)
- **BellmanFord**　`template <typename T = long long> struct BellmanFord`<br>Bellman-Ford の結果（dist と、状態 UNREACHABLE / FINITE / NEG_INF）
- `template <typename T> BellmanFord<T> bellman_ford(const Graph<T>& g, int s)`<br>負の費用を許す単一始点最短路（負閉路の影響は NEG_INF）。O(nm)
- `template <typename T> bool floyd_warshall(std::vector<std::vector<T>>& d)`<br>隣接行列 d をその場で全点対最短距離にし、負閉路があれば true。O(n³)

## graph/shortest_path_extra.hpp

PATH-08 DAG 最短路・最長路 / PATH-09 Dial 法 / PATH-10 Radix Heap / PATH-11 Johnson 法

```cpp
#include "graph/shortest_path_extra.hpp"
```

- **DagPath**　`template <typename T = long long> struct DagPath`<br>DAG 上の最短路・最長路の結果（dist、到達 reached、直前の辺 prev_edge）
- `template <typename T, typename S> DagPath<T> dag_path(const Graph<T>& g, const S& sources, bool longest = false)`<br>DAG 上の最短路（longest なら最長路）。負の費用も可。O(n + m)
- `template <typename T, typename S> ShortestPath<T> dial(const Graph<T>& g, const S& sources, int max_cost)`<br>費用が 0..max_cost の整数の最短路（Dial 法）。O(n + m + n max_cost)
- **RadixHeap**　`template <typename V> struct RadixHeap`<br>単調な優先度付きキュー（Radix Heap、キーは直前に pop したキー以上）
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `void push(std::uint64_t key, V val)`<br>キー key で val を追加する。O(1)
  - `std::uint64_t top_key()`<br>最小キーを返す。償却 O(64)
  - `std::pair<std::uint64_t, V> pop()`<br>最小キーの {キー, 値} を取り出す。償却 O(64)
- `template <typename T> std::optional<std::vector<std::vector<T>>> johnson(const Graph<T>& g)`<br>負の費用を許す全点対最短距離（負閉路なら nullopt、未到達は infinity）。O(nm log m)
- `template <typename T = long long, typename Goal, typename Nb, typename H> T astar(int n, int s, Goal is_goal, Nb neighbors, H h)`<br>暗黙グラフの A* 探索で最初に見つかるゴールまでの距離を返す（無ければ −1）。最悪 O((n + m) log m)
- `template <typename T, typename H> T astar(const Graph<T>& g, int s, int t, H h)`<br>Graph 上で s から t への A* 探索の距離を返す（無ければ −1）。最悪 O((n + m) log m)
- `template <typename T> std::vector<T> k_shortest_walks(const Graph<T>& g, int s, int t, int k)`<br>s から t への歩道の長さを短い順に最大 k 個返す。O(n + km log(km))
- `template <typename T> std::optional<T> shortest_cycle(const Graph<T>& g)`<br>有向グラフの最小閉路長を返す（無ければ nullopt）。O(n (n + m) log m)
- `template <typename T> std::optional<T> shortest_cycle_undirected(const Graph<T>& g)`<br>無向グラフの最小閉路長を返す（無ければ nullopt）。O(n (n + m) log m)

## graph/weighted_dsu.hpp

UF-02 重み付き DSU（ポテンシャル付き Union-Find）

```cpp
#include "graph/weighted_dsu.hpp"
```

- **WeightedDSU**　`template <typename T = long long> struct WeightedDSU`<br>ポテンシャル付き Union-Find（x[b] − x[a] = w の関係を管理する）
  - `explicit WeightedDSU(int n = 0)`<br>n 個の単点集合で作る。O(n)
  - `int leader(int v)`<br>代表元を返す。償却 O(α(n))
  - `T weight(int v)`<br>x[v] − x[代表元] を返す。償却 O(α(n))
  - `bool same(int a, int b)`<br>同じ成分か。償却 O(α(n))
  - `int size(int v)`<br>成分の大きさを返す。償却 O(α(n))
  - `int count() const`<br>成分の数を返す。O(1)
  - `std::optional<T> diff(int a, int b)`<br>同じ成分なら x[b] − x[a] を返す（別なら nullopt）。償却 O(α(n))
  - `bool merge(int a, int b, T w)`<br>x[b] − x[a] = w を加え、矛盾すれば false（状態は変えない）。償却 O(α(n))
