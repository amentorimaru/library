# 木（`tree/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## tree/euler_tour_tree.hpp

ADV-07 Euler Tour Tree

```cpp
#include "tree/euler_tour_tree.hpp"
```

- **EulerTourTree**　`template <typename T = long long> struct EulerTourTree`<br>辺の追加・削除ができる森の連結性と成分の和（Euler Tour Tree）
  - `explicit EulerTourTree(int n_)`<br>n 頂点・辺なし・値 0 で作る。O(n)
  - `explicit EulerTourTree(const std::vector<T>& v)`<br>頂点値 v・辺なしで作る。O(n)
  - `bool connected(int u, int v)`<br>同じ木か。期待 O(log n)
  - `void link(int u, int v)`<br>別の木の u と v を辺で結ぶ。期待 O(log n)
  - `void cut(int u, int v)`<br>辺 u–v を除く。期待 O(log n)
  - `int component_size(int v)`<br>v の木の頂点数を返す。期待 O(log n)
  - `T component_sum(int v)`<br>v の木の頂点値の和を返す。期待 O(log n)
  - `T get(int v)`<br>v の値を返す。期待 O(log n)
  - `void set(int v, T x)`<br>v の値を x にする。期待 O(log n)
  - `void add(int v, T x)`<br>v の値に x を加える。期待 O(log n)
  - `T subtree_sum(int v, int p)`<br>辺 v–p を切ったときの v 側の和を返す。期待 O(log n)

## tree/hld.hpp

ADV-01 Heavy-Light Decomposition / ADV-02 向き付きパス集約 / ADV-03 補助木（Virtual Tree）

```cpp
#include "tree/hld.hpp"
```

- **HLD**　`struct HLD`<br>重軽分解（Heavy-Light Decomposition）
  - **Segment**　`struct Segment`<br>パスを表す位置の区間 [l, r)（reversed なら道順は位置の降順）
  - メンバ　`std::vector<int> parent, depth, size, heavy, head, in, out, order`<br>親 parent・深さ depth・部分木の大きさ size・重い道の先頭 head・位置 in・部分木の終端 out・位置 i の頂点 order
  - `template <typename T> explicit HLD(const Graph<T>& g, int root = 0)`<br>無向辺で作った木 g を root で分解する。O(n)
  - `int lca(int u, int v) const`<br>LCA を返す。O(log n)
  - `int distance(int u, int v) const`<br>u, v 間の辺数を返す。O(log n)
  - `int la(int v, int k) const`<br>v の k 個上の祖先を返す（無ければ −1）。O(log n)
  - `int jump(int u, int v, int k) const`<br>u から v へ k 辺進んだ頂点を返す（無ければ −1）。O(log n)
  - `std::pair<int, int> subtree(int v) const`<br>v の部分木の位置の区間 {in, out} を返す。O(1)
  - `std::vector<Segment> path(int u, int v, bool edge = false) const`<br>u から v への道を位置の区間の列で返す（edge なら辺で、LCA を除く）。O(log n)
- `template <typename S, typename Op, typename Fwd, typename Rev> S path_fold(const HLD& h, int u, int v, S e, Op op, Fwd fwd, Rev rev, bool edge = false)`<br>u から v への道順の積を返す（fwd・rev は位置の昇順・降順の区間積）。O(log n × 区間積)
- **VirtualTree**　`struct VirtualTree`<br>補助木（頂点 vertices、親の添字 parent、親との辺数 weight）
- `VirtualTree virtual_tree(const HLD& h, std::vector<int> vs)`<br>頂点集合 vs の補助木（Virtual Tree）を返す。O(k log k + k log n)

## tree/link_cut_tree.hpp

ADV-06 Link-Cut Tree

```cpp
#include "tree/link_cut_tree.hpp"
```

- **LinkCutTree**　`template <typename S, typename Op> struct LinkCutTree`<br>辺の追加・削除ができる森のパス積（Link-Cut Tree、op は結合的）
  - `LinkCutTree(int n, Op op_, S e_)`<br>n 頂点・辺なし・値 e で作る。O(n)
  - `LinkCutTree(const std::vector<S>& v, Op op_, S e_)`<br>頂点値 v・辺なしで作る。O(n)
  - `int size() const`<br>頂点数を返す。O(1)
  - `void evert(int v)`<br>v を木の根にする。償却 O(log n)
  - `int root(int v)`<br>v の木の現在の根を返す。償却 O(log n)
  - `bool connected(int u, int v)`<br>同じ木か。償却 O(log n)
  - `void link(int u, int v)`<br>別の木の u と v を辺で結ぶ。償却 O(log n)
  - `void cut(int u, int v)`<br>辺 u–v を除く。償却 O(log n)
  - `int parent(int v)`<br>現在の根から見た v の親を返す（根は −1）。償却 O(log n)
  - `int lca(int u, int v)`<br>現在の根での LCA を返す（非連結なら −1）。償却 O(log n)
  - `S prod(int u, int v)`<br>u から v への道順の頂点値の積を返す（u が根になる）。償却 O(log n)
  - `void set(int v, S x)`<br>v の値を x にする。償却 O(log n)
  - `S get(int v) const`<br>v の値を返す。償却 O(log n)

## tree/static_top_tree.hpp

ADV-08 Static Top Tree

```cpp
#include "tree/static_top_tree.hpp"
```

- **StaticTopTree**　`template <typename Path, typename Point, typename Vertex, typename AddVertex, typename Compress, typename Rake, typename AddEdge> struct StaticTopTree`<br>Static Top Tree（木 DP を頂点の更新ごとに O(log n) で再計算する）
  - `template <typename T> StaticTopTree(const Graph<T>& g, int root, Vertex vertex_, AddVertex add_vertex_, Compress compress_, Rake rake_, AddEdge add_edge_)`<br>木 g、根、クラスタを作る 5 つの関数から作る。O(n)
  - `void update(int v)`<br>頂点 v の情報を変えた後に呼んで再計算する。O(log n)
  - `const Path& whole() const`<br>木全体のクラスタを返す。O(1)
  - `const Path&(all)() const`<br>whole() と同じ。all マクロがあるときは (st.all)() と呼ぶか whole() を使う。O(1)
- `template <typename Path, typename Point, typename T, typename Vertex, typename AddVertex, typename Compress, typename Rake, typename AddEdge> StaticTopTree<Path, Point, Vertex, AddVertex, Compress, Rake, AddEdge> make_static_top_tree(const Graph<T>& g, int root, Vertex vertex, AddVertex add_vertex, Compress compress, Rake rake, AddEdge add_edge)`<br>型引数を推論して StaticTopTree を作る。O(n)

## tree/tree.hpp

TREE-01 根付き木と部分木サイズ / TREE-02 木の直径と中心 / TREE-03 Euler Tour / TREE-04 ダブリング LCA

```cpp
#include "tree/tree.hpp"
```

- **RootedTree**　`template <typename T = long long> struct RootedTree`<br>根付き木（親・深さ・部分木サイズ・Euler Tour・ダブリング LCA）
  - メンバ　`std::vector<int> parent, parent_edge, depth, size, order, in, out`<br>親 parent・親への辺 parent_edge・深さ depth・部分木の大きさ size・行きがけ順 order・部分木の区間 [in, out)
  - メンバ　`std::vector<T> dist`<br>根からの費用和
  - メンバ　`std::vector<std::vector<int>> children`<br>子の列
  - `explicit RootedTree(const Graph<T>& g, int root_ = 0)`<br>無向辺で作った木 g を root で根付ける。O(n log n)
  - `int kth_ancestor(int v, int k) const`<br>v の k 個上の祖先を返す（無ければ −1）。O(log n)
  - `int lca(int u, int v) const`<br>LCA を返す。O(log n)
  - `int length(int u, int v) const`<br>u, v 間の辺数を返す。O(log n)
  - `T distance(int u, int v) const`<br>u, v 間の費用和を返す。O(log n)
  - `int jump(int u, int v, int k) const`<br>u から v へ k 辺進んだ頂点を返す（超えれば −1）。O(log n)
  - `std::vector<int> path(int u, int v) const`<br>u から v への頂点列を返す。O(log n + パス長)
- **Diameter**　`template <typename T = long long> struct Diameter`<br>木の直径の結果（長さ length、端点間の頂点列 path、中心 centers）
- `template <typename T> Diameter<T> diameter(const Graph<T>& g)`<br>非負費用の木の直径と中心を返す。O(n)

## tree/tree_advanced.hpp

ADV-04 重心分解 / ADV-05 DSU on Tree / ADV-09 木上の距離別ペア数 / ADV-10 Prüfer 列の変換と復元

```cpp
#include "tree/tree_advanced.hpp"
```

- **CentroidDecomposition**　`struct CentroidDecomposition`<br>重心分解の結果（分解木の根 root・親 parent・深さ level、重心を選んだ順 order）
- `template <typename T> CentroidDecomposition centroid_decomposition(const Graph<T>& g)`<br>木を重心分解する。O(n log n)
- `template <typename Add, typename Remove, typename Query> void dsu_on_tree(const HLD& h, Add add, Remove remove, Query query)`<br>各頂点 v で部分木の頂点だけを add した状態で query(v) を呼ぶ（DSU on Tree）。O(n log n) 回の add・remove
- `template <typename T> std::vector<long long> tree_distance_counts(const Graph<T>& g)`<br>無重み木で距離 d の頂点対の個数 res[d] を返す。O(n log² n)
- `template <typename T> std::vector<int> prufer_code(const Graph<T>& g)`<br>ラベル付き木の Prüfer 列を返す（n >= 2）。O(n)
- `std::vector<std::pair<int, int>> prufer_decode(const std::vector<int>& code)`<br>Prüfer 列から木の辺の列を返す。O(n)

## tree/tree_extra.hpp

TREE-05 RMQ による LCA / TREE-10 部分木・パスの差分加算 / TREE-11 全方位木 DP / TREE-12 重心

```cpp
#include "tree/tree_extra.hpp"
```

- **LcaRmq**　`template <typename T = long long> struct LcaRmq`<br>RootedTree から作る O(1) LCA（Sparse Table）
  - `explicit LcaRmq(const RootedTree<T>& tr)`<br>RootedTree tr から作る（tr への参照を保持）。O(n log n)
  - `int lca(int u, int v) const`<br>LCA を返す。O(1)
- **TreeImos**　`template <typename T, typename X = long long> struct TreeImos`<br>木の部分木・パスへの差分加算をまとめて反映する
  - `explicit TreeImos(const RootedTree<T>& tr)`<br>RootedTree tr から作る（tr への参照を保持）。O(n)
  - `void subtree_add(int v, X x)`<br>v の部分木の全頂点に x を加える。O(1)
  - `void path_add(int u, int v, X x)`<br>u–v パス上の全頂点に x を加える。O(log n)
  - `void path_edge_add(int u, int v, X x)`<br>u–v パス上の全辺に x を加える。O(log n)
  - `std::vector<X> vertex_values() const`<br>各頂点の値を返す。O(n)
  - `std::vector<X> edge_values() const`<br>辺番号ごとの値を返す。O(n)
- `template <typename T, typename S, typename Merge, typename PutEdge, typename PutVertex> std::vector<S> rerooting(const Graph<T>& g, S e, Merge merge, PutEdge put_edge, PutVertex put_vertex)`<br>全方位木 DP で各頂点を根としたときの値を返す。O(n)
- `template <typename T> std::vector<int> centroids(const Graph<T>& g)`<br>木の重心（1 個か 2 個、昇順）を返す。O(n)
- **TreeIsomorphism**　`struct TreeIsomorphism`<br>根付き部分木の形を共有の辞書で番号付けする（同じ番号 ⇔ 同型）
  - `int count() const`<br>辞書の大きさ（形の種類数）を返す。O(1)
  - `template <typename T> std::vector<int> ids(const RootedTree<T>& t)`<br>RootedTree t の各頂点の部分木の形番号を返す。O(n log n)
- `template <typename T> bool tree_isomorphic(const Graph<T>& a, const Graph<T>& b)`<br>根なし木どうしが同型か。O(n log n)
- **CartesianTree**　`struct CartesianTree`<br>Cartesian Tree（根 root、親 parent、左右の子 left・right）
- `template <typename V, typename Cmp = std::less<V>> CartesianTree cartesian_tree(const std::vector<V>& a, Cmp cmp = Cmp{})`<br>列 a の Cartesian Tree（最小を根、同値は左が祖先）を返す。O(n)
