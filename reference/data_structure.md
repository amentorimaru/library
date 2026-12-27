# データ構造（`data_structure/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## data_structure/collections.hpp

QUEUE-04 SWAG deque / QUEUE-05 削除可能ヒープ / QUEUE-06 meld 可能ヒープ / QUEUE-07 両端優先度付きキュー

```cpp
#include "data_structure/collections.hpp"
```

- **SWAGDeque**　`template <typename T, typename Op> struct SWAGDeque`<br>両端に出し入れでき、全体を op で畳んだ値を取れる deque（SWAG）
  - `SWAGDeque(Op op_, T e_)`<br>結合的な op と単位元 e で空の deque を作る
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `void push_front(const T& x)`<br>先頭に追加する。償却 O(1)
  - `void push_back(const T& x)`<br>末尾に追加する。償却 O(1)
  - `std::vector<T> sequence() const`<br>中身を先頭から順に返す。O(n)
  - `const T& front() const`<br>先頭を返す。O(1)
  - `const T& back() const`<br>末尾を返す。O(1)
  - `void pop_front()`<br>先頭を削除する。償却 O(1)
  - `void pop_back()`<br>末尾を削除する。償却 O(1)
  - `T fold() const`<br>先頭から順に op で畳んだ値を返す（空なら e）。O(1)
- **ErasableHeap**　`template <typename T, typename Cmp = std::less<T>> struct ErasableHeap`<br>任意の値を削除できるヒープ（既定は最大が top）
  - `void push(const T& x)`<br>x を追加する。O(log n)
  - `void erase(const T& x)`<br>入っている値 x を 1 個削除する。償却 O(log n)
  - `const T& top()`<br>先頭（既定は最大）を返す。償却 O(log n)
  - `void pop()`<br>先頭を削除する。償却 O(log n)
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
- **LeftistHeap**　`template <typename T, typename Cmp = std::less<T>> struct LeftistHeap`<br>併合できるヒープ（Leftist Heap）。ヒープは根の節点番号で表し、−1 が空
  - `int make(const T& x)`<br>x だけのヒープを作り、その根を返す。O(1)
  - `int meld(int a, int b)`<br>ヒープ a と b を併合した根を返す（破壊的）。O(log n)
  - `const T& top(int a) const`<br>ヒープ a の最小（Cmp の意味で）を返す。O(1)
  - `int pop(int a)`<br>ヒープ a の先頭を削除し、新しい根を返す。O(log n)
  - `int push(int a, const T& x)`<br>ヒープ a に x を追加し、新しい根を返す。O(log n)
- **DoubleEndedPQ**　`template <typename T = long long> struct DoubleEndedPQ`<br>最小と最大の両方を取り出せる優先度付きキュー
  - `void push(const T& x)`<br>x を追加する。O(log n)
  - `const T& min() const`<br>最小値を返す。O(1)
  - `const T& max() const`<br>最大値を返す。O(1)
  - `void pop_min()`<br>最小値を 1 個削除する。O(log n)
  - `void pop_max()`<br>最大値を 1 個削除する。O(log n)
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
- **MedianKeeper**　`template <typename T = long long> struct MedianKeeper`<br>中央値と、中央値からの絶対偏差の和を保つ多重集合
  - `void insert(const T& x)`<br>x を追加する。O(log n)
  - `void erase(const T& x)`<br>入っている値 x を 1 個削除する。O(log n)
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `const T& median() const`<br>下側の中央値を返す（非空）。O(1)
  - `T abs_sum() const`<br>Σ |x − 中央値| を返す。O(1)
- **TopKSum**　`template <typename T = long long> struct TopKSum`<br>大きい方から k 個の和を保つ多重集合
  - `explicit TopKSum(std::size_t k_)`<br>k を指定して作る
  - `void insert(const T& x)`<br>x を追加する。O(log n)
  - `void erase(const T& x)`<br>入っている値 x を 1 個削除する。O(log n)
  - `T sum() const`<br>大きい方から min(k, 個数) 個の和を返す。O(1)
  - `std::size_t size() const`<br>要素数を返す。O(1)
- **IntervalSet**　`template <typename T = long long> struct IntervalSet`<br>半開区間の和集合を互いに素な区間で持つ集合
  - `void insert(T l, T r)`<br>[l, r) を加える。O((触れた区間数 + 1) log n)
  - `void erase(T l, T r)`<br>[l, r) を取り除く。O((触れた区間数 + 1) log n)
  - `std::optional<std::pair<T, T>> find(T x) const`<br>x を含む区間を返す（無ければ nullopt）。O(log n)
  - `bool contains(T x) const`<br>x が含まれるか。O(log n)
  - `T covered() const`<br>被覆された長さの合計を返す。O(1)
  - `T next_free(T x) const`<br>x 以上で含まれない最小の値を返す。O(log n)
  - `std::vector<std::pair<T, T>> intervals() const`<br>区間の一覧を昇順で返す。O(区間数)
- **IntervalMap**　`template <typename T = long long, typename V = long long> struct IntervalMap`<br>[lo, hi) を区間ごとに色で塗り分けて持つ（隣接する同色は併合）
  - `IntervalMap(T lo_, T hi_, V init)`<br>[lo, hi) 全体を init で塗った状態で作る
  - `template <typename F> void assign(T l, T r, V v, F f)`<br>[l, r) を v で塗り、上書きされた各区間で f(l', r', 旧色) を呼ぶ。O((区間数 + 1) log n)
  - `void assign(T l, T r, V v)`<br>[l, r) を v で塗る。O((区間数 + 1) log n)
  - `const V& get(T x) const`<br>x の色を返す。O(log n)
  - `std::vector<std::tuple<T, T, V>> segments(T l, T r) const`<br>[l, r) 内の {l', r', 色} の列を返す。O(区間数 + log n)
- **DynamicMex**　`struct DynamicMex`<br>多重集合の mex を保つ（値 0..N−1 が対象）
  - `explicit DynamicMex(int n_)`<br>値の範囲 N を指定して作る。O(N log N)
  - `void insert(long long x)`<br>x を追加する。O(log N)
  - `void erase(long long x)`<br>x を 1 個削除する。O(log N)
  - `int mex() const`<br>含まれない最小の非負整数を返す。O(1)
- **OrderedMultiset**　`template <typename T = long long> struct OrderedMultiset`<br>順序統計つき多重集合（乱択 treap）
  - `int size() const`<br>要素数を返す。O(1)
  - `void insert(const T& k)`<br>k を追加する。期待 O(log n)
  - `bool erase(const T& k)`<br>k を 1 個削除し、削除できたら true。期待 O(log n)
  - `int count_less(const T& k) const`<br>k 未満の個数を返す。期待 O(log n)
  - `int count_less_equal(const T& k) const`<br>k 以下の個数を返す。期待 O(log n)
  - `int count(const T& k) const`<br>k の個数を返す。期待 O(log n)
  - `const T& kth(int k) const`<br>小さい方から k 番目（0 始まり）を返す。期待 O(log n)
- **IntegerSet**　`struct IntegerSet`<br>[0, N) の整数集合（64 分木のビット列、前後の要素を高速に探す）
  - `explicit IntegerSet(int n_)`<br>範囲 N を指定して作る。O(N / 64)
  - `bool contains(int x) const`<br>x が含まれるか。O(1)
  - `bool insert(int x)`<br>x を追加し、新規なら true。O(log_64 N)
  - `bool erase(int x)`<br>x を削除し、あれば true。O(log_64 N)
  - `int size() const`<br>要素数を返す。O(1)
  - `int next(int x) const`<br>x 以上の最小の要素を返す（無ければ −1）。O(log_64 N)
  - `int prev(int x) const`<br>x 以下の最大の要素を返す（無ければ −1）。O(log_64 N)

## data_structure/fenwick.hpp

SEG-01 Fenwick Tree / SEG-02 Fenwick Tree 上の二分探索 / SEG-03 区間加算・区間和 BIT

```cpp
#include "data_structure/fenwick.hpp"
```

- **Fenwick**　`template <typename T = long long> struct Fenwick`<br>一点加算・区間和の Fenwick Tree（BIT）
  - `explicit Fenwick(int n_ = 0)`<br>長さ n の全 0 で作る。O(n)
  - `template <typename U> explicit Fenwick(const std::vector<U>& v)`<br>列 v から作る。O(n)
  - `int size() const`<br>長さを返す。O(1)
  - `void add(int i, T x)`<br>a[i] += x。O(log n)
  - `T sum(int r) const`<br>a[0] + … + a[r−1] を返す。O(log n)
  - `T sum(int l, int r) const`<br>[l, r) の和を返す。O(log n)
  - `int lower_bound(T k) const`<br>a が非負のとき、a[0] + … + a[i] >= k となる最小の i を返す（無ければ n）。O(log n)
- **RangeAddFenwick**　`template <typename T = long long> struct RangeAddFenwick`<br>区間加算・区間和の BIT
  - `explicit RangeAddFenwick(int n = 0)`<br>長さ n の全 0 で作る。O(n)
  - `int size() const`<br>長さを返す。O(1)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える。O(log n)
  - `T sum(int r) const`<br>[0, r) の和を返す。O(log n)
  - `T sum(int l, int r) const`<br>[l, r) の和を返す。O(log n)
  - `T get(int i) const`<br>a[i] を返す。O(log n)

## data_structure/hash_table.hpp

SEQ-11 HashSet / SEQ-09 HashMap（整数キー）

```cpp
#include "data_structure/hash_table.hpp"
```

- **HashSet**　`template <typename K = long long> struct HashSet`<br>整数キーのハッシュ集合（オープンアドレス法）
  - `explicit HashSet(std::size_t n)`<br>n 個分の容量を確保して作る。O(n)
  - `void reserve(std::size_t n)`<br>n 個分の容量を確保する。O(容量)
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `bool contains(K k) const`<br>k を含むか。期待 O(1)
  - `std::size_t count(K k) const`<br>k を含めば 1、なければ 0 を返す。期待 O(1)
  - `bool insert(K k)`<br>k を追加し、新規なら true。期待償却 O(1)
  - `bool erase(K k)`<br>k を削除し、あれば true。期待 O(1)
  - `void clear()`<br>全削除する。O(容量)
  - `const_iterator begin() const`<br>範囲 for 用（順序は不定）
- **HashMap**　`template <typename K = long long, typename V = long long> struct HashMap`<br>整数キーのハッシュマップ（オープンアドレス法）
  - `explicit HashMap(std::size_t n)`<br>n 個分の容量を確保して作る。O(n)
  - `void reserve(std::size_t n)`<br>n 個分の容量を確保する。O(容量)
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `bool contains(K k) const`<br>k を含むか。期待 O(1)
  - `std::size_t count(K k) const`<br>k を含めば 1、なければ 0 を返す。期待 O(1)
  - `V* find(K k)`<br>k の値へのポインタを返す（無ければ nullptr、挿入しない）。期待 O(1)
  - `V& operator[](K k)`<br>k の値の参照を返す（無ければ V{} で挿入）。期待償却 O(1)
  - `bool insert(K k, V v)`<br>k が無ければ (k, v) を挿入して true、あれば何もせず false。期待償却 O(1)
  - `bool erase(K k)`<br>k を削除し、あれば true。期待 O(1)
  - `void clear()`<br>全削除する。O(容量)
  - `iterator begin()`<br>範囲 for 用（pair<K, V>&、順序は不定）

## data_structure/multi.hpp

MULTI-01 二次元 BIT / MULTI-02 疎な二次元 BIT / MULTI-03 二次元 Segment Tree / MULTI-04 二次元 Sparse Table

```cpp
#include "data_structure/multi.hpp"
```

- **Fenwick2D**　`template <typename T = long long> struct Fenwick2D`<br>二次元 BIT（一点加算・矩形和）
  - `Fenwick2D(int h_, int w_)`<br>h × w の全 0 で作る。O(HW)
  - `void add(int x, int y, T v)`<br>(x, y) に v を加える。O(log H log W)
  - `T sum(int x, int y) const`<br>[0, x) × [0, y) の和を返す。O(log H log W)
  - `T sum(int x1, int y1, int x2, int y2) const`<br>[x1, x2) × [y1, y2) の和を返す。O(log H log W)
- **SparseFenwick2D**　`template <typename T = long long, typename C = long long> struct SparseFenwick2D`<br>更新点を先に登録する疎な二次元 BIT
  - `explicit SparseFenwick2D(std::vector<std::pair<C, C>> points)`<br>更新しうる点の列から作る。O(n log² n)
  - `void add(C x, C y, T v)`<br>登録した点 (x, y) に v を加える。O(log² n)
  - `T sum(C x1, C y1, C x2, C y2) const`<br>[x1, x2) × [y1, y2) の和を返す（座標は任意）。O(log² n)
- **SegTree2D**　`template <typename S, typename Op> struct SegTree2D`<br>二次元 Segment Tree（op は可換かつ結合的）
  - `SegTree2D(int h_, int w_, Op op_, S e_)`<br>h × w を単位元 e で埋めて作る。O(HW)
  - `SegTree2D(const std::vector<std::vector<S>>& g, Op op_, S e_)`<br>二次元配列 g から作る。O(HW)
  - `void set(int x, int y, S v)`<br>(x, y) を v にする。O(log H log W)
  - `S get(int x, int y) const`<br>(x, y) の値を返す。O(1)
  - `S prod(int x1, int y1, int x2, int y2) const`<br>[x1, x2) × [y1, y2) の積を返す。O(log H log W)
- **SparseTable2D**　`template <typename S, typename Op> struct SparseTable2D`<br>二次元 Sparse Table（op は冪等。min・max・gcd など）
  - `SparseTable2D(const std::vector<std::vector<S>>& g, Op op_)`<br>二次元配列 g から作る。O(HW log H log W)
  - `S prod(int x1, int y1, int x2, int y2) const`<br>空でない矩形 [x1, x2) × [y1, y2) の積を返す。O(1)
- **RangeTree**　`template <typename C = long long> struct RangeTree`<br>静的な点集合の矩形数え上げ・列挙（領域木）
  - `explicit RangeTree(const std::vector<std::pair<C, C>>& p)`<br>点の列から作る。O(n log n)
  - `int count(C x1, C y1, C x2, C y2) const`<br>[x1, x2) × [y1, y2) 内の点の個数を返す。O(log² n)
  - `std::vector<int> enumerate(C x1, C y1, C x2, C y2) const`<br>[x1, x2) × [y1, y2) 内の点の添字を返す。O(log² n + k)
- **KDTree**　`template <typename C = long long, int D = 2> struct KDTree`<br>最近点探索の KD-tree
  - `explicit KDTree(const std::vector<P>& p)`<br>点の列から作る。O(n log n)
  - `std::pair<int, C> nearest(const P& q) const`<br>q に最も近い点の {添字, 二乗距離} を返す。平均は速く最悪 O(n)
- `template <typename W, typename C> std::vector<W> rectangle_sum(const std::vector<std::tuple<C, C, W>>& points, const std::vector<std::array<C, 4>>& rects)`<br>各矩形内の点の重みの和を返す（オフライン）。O((n + q) log(n + q))
- `template <typename A = long long, typename C> A union_area(const std::vector<std::array<C, 4>>& rects)`<br>軸平行な矩形の和集合の面積を返す。O(n log n)

## data_structure/queue.hpp

QUEUE-01 単調スタック / QUEUE-02 スライド最小・最大 / QUEUE-03 SWAG キュー

```cpp
#include "data_structure/queue.hpp"
```

- `template <typename T, typename Comp> std::vector<int> nearest(const std::vector<T>& a, Comp comp, bool right)`<br>各 i について comp(a[i], a[j]) が真になる最も近い j を右（right = true）か左に探す（無ければ n か −1）。O(n)
- `template <typename T> std::vector<int> next_greater(const std::vector<T>& a)`<br>各 i の右側で最初に a[j] > a[i] となる j を返す（無ければ n）。O(n)
- `template <typename T> std::vector<int> next_smaller(const std::vector<T>& a)`<br>各 i の右側で最初に a[j] < a[i] となる j を返す（無ければ n）。O(n)
- `template <typename T> std::vector<int> prev_greater(const std::vector<T>& a)`<br>各 i の左側で最初に a[j] > a[i] となる j を返す（無ければ −1）。O(n)
- `template <typename T> std::vector<int> prev_smaller(const std::vector<T>& a)`<br>各 i の左側で最初に a[j] < a[i] となる j を返す（無ければ −1）。O(n)
- `template <typename T, typename Comp> std::vector<T> sliding_best(const std::vector<T>& a, int k, Comp better)`<br>幅 k の全窓で better の意味の最良値を返す。O(n)
- `template <typename T> std::vector<T> sliding_min(const std::vector<T>& a, int k)`<br>幅 k の全窓の最小値を返す（n − k + 1 個）。O(n)
- `template <typename T> std::vector<T> sliding_max(const std::vector<T>& a, int k)`<br>幅 k の全窓の最大値を返す（n − k + 1 個）。O(n)
- **SWAG**　`template <typename T, typename Op> struct SWAG`<br>全体を op で畳んだ値を取れるキュー（SWAG。op は結合的なら非可換でよい）
  - `SWAG(Op op_, T e_)`<br>結合的な op と単位元 e で空のキューを作る
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `void push(const T& x)`<br>末尾に x を追加する。O(1)
  - `void pop()`<br>先頭を削除する。償却 O(1)
  - `T fold() const`<br>先頭から順に op で畳んだ値を返す（空なら e）。O(1)

## data_structure/segtree.hpp

SEG-04 Segment Tree / SEG-05 区間加算・最小値 / SEG-06 区間更新・区間和 / SEG-07 区間 affine 変換・区間和

```cpp
#include "data_structure/segtree.hpp"
```

- **SegTree**　`template <typename S, typename Op> struct SegTree`<br>一点更新・区間積の Segment Tree（op は結合的、e は単位元）
  - `SegTree(int n_, Op op_, S e_)`<br>長さ n を e で埋めて作る。O(n)
  - `SegTree(const std::vector<S>& v, Op op_, S e_)`<br>列 v から作る。O(n)
  - `void set(int p, S x)`<br>a[p] = x にする。O(log n)
  - `S get(int p) const`<br>a[p] を返す。O(1)
  - `S prod(int l, int r) const`<br>op(a[l], …, a[r−1]) を返す。O(log n)
  - `S all_prod() const`<br>全体の積を返す。O(1)
  - `template <typename F> int max_right(int l, F pred) const`<br>pred(prod(l, r)) が真となる最大の r を返す（pred(e) は真）。O(log n)
  - `template <typename F> int min_left(int r, F pred) const`<br>pred(prod(l, r)) が真となる最小の l を返す。O(log n)
- **LazySegTree**　`template <typename S, typename F, typename Op, typename Mapping, typename Composition> struct LazySegTree`<br>区間作用・区間積の遅延 Segment Tree（mapping(f, x) で作用、composition(f, g) は g の後に f）
  - `LazySegTree(int n_, Op op_, S e_, Mapping m_, Composition c_, F id_)`<br>長さ n を e で埋めて作る。O(n)
  - `LazySegTree(const std::vector<S>& v, Op op_, S e_, Mapping m_, Composition c_, F id_)`<br>列 v から作る。O(n)
  - `void set(int p, S x)`<br>a[p] = x にする。O(log n)
  - `S get(int p)`<br>a[p] を返す。O(log n)
  - `S prod(int l, int r)`<br>op(a[l], …, a[r−1]) を返す。O(log n)
  - `S all_prod() const`<br>全体の積を返す。O(1)
  - `void apply(int p, const F& f)`<br>a[p] に作用 f をかける。O(log n)
  - `void apply(int l, int r, const F& f)`<br>[l, r) に作用 f をかける。O(log n)
  - `template <typename G> int max_right(int l, G pred)`<br>pred(prod(l, r)) が真となる最大の r を返す（pred(e) は真）。O(log n)
  - `template <typename G> int min_left(int r, G pred)`<br>pred(prod(l, r)) が真となる最小の l を返す（pred(e) は真）。O(log n)
- **PresetSeg**　`template <typename T, typename Op> struct PresetSeg : SegTree<T, Op>`
  - `void add(int i, T x)`<br>a[i] に x を加える。O(log n)
- **MinSegTree**　`template <typename T = long long> struct MinSegTree : PresetSeg<T, detail::MinOp<T>>`<br>一点更新・区間最小（空区間は inf、省略時は T の最大値）
  - `explicit MinSegTree(const std::vector<T>& v, T inf = std::numeric_limits<T>::max())`<br>列 v から作る。O(n)
  - `explicit MinSegTree(int n_, T inf = std::numeric_limits<T>::max())`<br>長さ n を inf で埋めて作る。O(n)
  - `T min(int l, int r) const`<br>[l, r) の最小値を返す（空なら inf）。O(log n)
  - `int argmin(int l, int r) const`<br>[l, r) で最小値をとる最も左の位置を返す（l < r）。O(log n)
- **MaxSegTree**　`template <typename T = long long> struct MaxSegTree : PresetSeg<T, detail::MaxOp<T>>`<br>一点更新・区間最大（空区間は minus_inf、省略時は T の最小値）
  - `explicit MaxSegTree(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest())`<br>列 v から作る。O(n)
  - `explicit MaxSegTree(int n_, T minus_inf = std::numeric_limits<T>::lowest())`<br>長さ n を minus_inf で埋めて作る。O(n)
  - `T max(int l, int r) const`<br>[l, r) の最大値を返す（空なら minus_inf）。O(log n)
  - `int argmax(int l, int r) const`<br>[l, r) で最大値をとる最も左の位置を返す（l < r）。O(log n)
- **SumSegTree**　`template <typename T = long long> struct SumSegTree : PresetSeg<T, detail::SumOp<T>>`<br>一点更新・区間和
  - `explicit SumSegTree(const std::vector<T>& v)`<br>列 v から作る。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit SumSegTree(const std::vector<U>& v)`<br>要素型の違う列 v から作る（T に変換して集計）。O(n)
  - `explicit SumSegTree(int n_)`<br>長さ n の全 0 で作る。O(n)
  - `T sum(int l, int r) const`<br>[l, r) の和を返す。O(log n)
- **RangeAddMin**　`template <typename T = long long> struct RangeAddMin`<br>区間加算・区間最小
  - `explicit RangeAddMin(const std::vector<T>& v, T inf = std::numeric_limits<T>::max())`<br>列 v から作る（inf は空区間の最小値。省略時は T の最大値）。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAddMin(const std::vector<U>& v, T inf = std::numeric_limits<T>::max())`<br>要素型の違う列 v から作る（T に変換）。O(n)
  - `explicit RangeAddMin(int n, T inf = std::numeric_limits<T>::max())`<br>長さ n の全 0 で作る。O(n)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える。O(log n)
  - `T min(int l, int r)`<br>[l, r) の最小値を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAddMax**　`template <typename T = long long> struct RangeAddMax`<br>区間加算・区間最大
  - `explicit RangeAddMax(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest())`<br>列 v から作る（minus_inf は空区間の最大値。省略時は T の最小値）。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAddMax(const std::vector<U>& v, T minus_inf = std::numeric_limits<T>::lowest())`<br>要素型の違う列 v から作る（T に変換）。O(n)
  - `explicit RangeAddMax(int n, T minus_inf = std::numeric_limits<T>::lowest())`<br>長さ n の全 0 で作る。O(n)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える。O(log n)
  - `T max(int l, int r)`<br>[l, r) の最大値を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAddSum**　`template <typename T = long long> struct RangeAddSum`<br>区間加算・区間和
  - `explicit RangeAddSum(const std::vector<T>& v)`<br>列 v から作る。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAddSum(const std::vector<U>& v)`<br>要素型の違う列 v から作る（T に変換して集計）。O(n)
  - `explicit RangeAddSum(int n)`<br>長さ n の全 0 で作る。O(n)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える。O(log n)
  - `T sum(int l, int r)`<br>[l, r) の和を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAssignMin**　`template <typename T = long long> struct RangeAssignMin`<br>区間代入・区間最小
  - `explicit RangeAssignMin(const std::vector<T>& v, T inf = std::numeric_limits<T>::max())`<br>列 v から作る（inf は空区間の最小値。省略時は T の最大値）。O(n)
  - `explicit RangeAssignMin(int n, T inf = std::numeric_limits<T>::max())`<br>長さ n の全 0 で作る。O(n)
  - `void assign(int l, int r, T x)`<br>[l, r) を x にする。O(log n)
  - `T min(int l, int r)`<br>[l, r) の最小値を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAssignMax**　`template <typename T = long long> struct RangeAssignMax`<br>区間代入・区間最大
  - `explicit RangeAssignMax(const std::vector<T>& v, T minus_inf = std::numeric_limits<T>::lowest())`<br>列 v から作る（minus_inf は空区間の最大値。省略時は T の最小値）。O(n)
  - `explicit RangeAssignMax(int n, T minus_inf = std::numeric_limits<T>::lowest())`<br>長さ n の全 0 で作る。O(n)
  - `void assign(int l, int r, T x)`<br>[l, r) を x にする。O(log n)
  - `T max(int l, int r)`<br>[l, r) の最大値を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAssignSum**　`template <typename T = long long> struct RangeAssignSum`<br>区間代入・区間和
  - `explicit RangeAssignSum(const std::vector<T>& v)`<br>列 v から作る。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAssignSum(const std::vector<U>& v)`<br>要素型の違う列 v から作る（T に変換して集計）。O(n)
  - `explicit RangeAssignSum(int n)`<br>長さ n の全 0 で作る。O(n)
  - `void assign(int l, int r, T x)`<br>[l, r) を x にする。O(log n)
  - `T sum(int l, int r)`<br>[l, r) の和を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **RangeAffineSum**　`template <typename T = long long> struct RangeAffineSum`<br>区間 affine 変換（x → ax + b）・区間和
  - `explicit RangeAffineSum(const std::vector<T>& v)`<br>列 v から作る。O(n)
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAffineSum(const std::vector<U>& v)`<br>要素型の違う列 v から作る（T に変換して集計）。O(n)
  - `explicit RangeAffineSum(int n)`<br>長さ n の全 0 で作る。O(n)
  - `void affine(int l, int r, T a, T b)`<br>[l, r) の各値を a x + b にする。O(log n)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える（affine(l, r, 1, x)）。O(log n)
  - `void assign(int l, int r, T x)`<br>[l, r) を x にする（affine(l, r, 0, x)）。O(log n)
  - `T sum(int l, int r)`<br>[l, r) の和を返す。O(log n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n)
  - `T get(int i)`<br>a[i] を返す。O(log n)
- **DualSegTree**　`template <typename F, typename Composition> struct DualSegTree`<br>区間作用・一点取得の双対 Segment Tree（後から加えた作用が外側）
  - `DualSegTree(int n_, Composition c_, F id_)`<br>長さ n を恒等作用 id で埋めて作る。O(n)
  - `void apply(int l, int r, const F& f)`<br>[l, r) に作用 f をかける。O(log n)
  - `F get(int p) const`<br>位置 p にかかった作用の合成を返す。O(log n)
- **SparseTable**　`template <typename T, typename Op> struct SparseTable`<br>静的な区間積（op は結合的かつ冪等。min・max・gcd など）
  - `SparseTable(const std::vector<T>& v, Op op_)`<br>列 v から作る。O(n log n)
  - `T prod(int l, int r) const`<br>[l, r)（l < r）の積を返す。O(1)

## data_structure/segtree_extra.hpp

SEG-08 区間反転・転倒数 / SEG-09 区間 gcd / SEG-11 動的 Segment Tree / SEG-12 永続 Segment Tree

```cpp
#include "data_structure/segtree_extra.hpp"
```

- **FlipInversion**　`struct FlipInversion`<br>0/1 列の区間反転と区間内の転倒数
  - `explicit FlipInversion(const std::vector<int>& a)`<br>0/1 列 a から作る。O(n)
  - `void flip(int l, int r)`<br>[l, r) の 0 と 1 を入れ替える。O(log n)
  - `long long inversions(int l, int r)`<br>[l, r) 内の i < j かつ a_i = 1, a_j = 0 の組数を返す。O(log n)
  - `long long ones(int l, int r)`<br>[l, r) の 1 の個数を返す。O(log n)
- **RangeGcd**　`template <typename T = long long> struct RangeGcd`<br>一点更新・区間 gcd
  - `explicit RangeGcd(const std::vector<T>& v)`<br>列 v から作る。O(n)
  - `void set(int i, T x)`<br>a[i] = x にする。O(log n) 回の gcd
  - `T gcd(int l, int r) const`<br>[l, r) の gcd を返す（空なら 0）。O(log n) 回の gcd
- **DynamicSegTree**　`template <typename S, typename Op> struct DynamicSegTree`<br>添字 [lo, hi)（long long）を必要な節点だけ作る動的 Segment Tree
  - `DynamicSegTree(long long lo_, long long hi_, Op op_, S e_)`<br>範囲 [lo, hi)、op、単位元 e で作る。O(1)
  - `void set(long long i, S x)`<br>a[i] = x にする。O(log(hi − lo))
  - `S get(long long i) const`<br>a[i] を返す。O(log(hi − lo))
  - `S prod(long long l, long long r) const`<br>[l, r) の積を返す。O(log(hi − lo))
- **PersistentSegTree**　`template <typename S, typename Op> struct PersistentSegTree`<br>永続 Segment Tree（版ごとの値を残す）
  - `PersistentSegTree(const std::vector<S>& v, Op op_, S e_)`<br>列 v を版 0 として作る。O(n)
  - `int versions() const`<br>版の数を返す。O(1)
  - `int set(int ver, int i, const S& x)`<br>版 ver の a[i] を x にした新しい版の番号を返す。O(log n)
  - `S prod(int ver, int l, int r) const`<br>版 ver の [l, r) の積を返す。O(log n)
  - `S get(int ver, int i) const`<br>版 ver の a[i] を返す。O(log n)
- **SegTreeBeats**　`struct SegTreeBeats`<br>区間 chmin・chmax・加算と区間和・最大・最小（Segment Tree Beats）
  - `explicit SegTreeBeats(const std::vector<long long>& v)`<br>列 v から作る。O(n)
  - `void chmin(int l, int r, long long x)`<br>[l, r) の各値を min(a_i, x) にする。償却 O(log² n)
  - `void chmax(int l, int r, long long x)`<br>[l, r) の各値を max(a_i, x) にする。償却 O(log² n)
  - `void add(int l, int r, long long x)`<br>[l, r) に x を加える。O(log² n)
  - `long long sum(int l, int r)`<br>[l, r) の和を返す。O(log n)
  - `long long max(int l, int r)`<br>[l, r) の最大値を返す。O(log n)
  - `long long min(int l, int r)`<br>[l, r) の最小値を返す。O(log n)
- **DisjointSparseTable**　`template <typename S, typename Op> struct DisjointSparseTable`<br>静的な区間積（op は結合的なら冪等・可換でなくてよい）
  - `DisjointSparseTable(const std::vector<S>& v, Op op_)`<br>列 v から作る。O(n log n)
  - `S prod(int l, int r) const`<br>[l, r)（l < r）の積を返す。O(1)
- **LinearRmq**　`template <typename T, typename Cmp = std::less<T>> struct LinearRmq`<br>線形構築の区間最小位置（RMQ）
  - `explicit LinearRmq(const std::vector<T>& v, Cmp cmp_ = Cmp{})`<br>列 v から作る。O(n)
  - `int argmin(int l, int r) const`<br>[l, r)（l < r）の最小の位置（同値は左）を返す。O(1)

## data_structure/sequence.hpp

SEQ-01 暗黙 Treap / SEQ-02 反転・遅延伝播付き列 / SEQ-03 Splay Tree / SEQ-04 永続配列 / SEQ-05 永続スタック

```cpp
#include "data_structure/sequence.hpp"
```

- **ImplicitTreap**　`template <typename S, typename F, typename Op, typename Mapping, typename Composition> struct ImplicitTreap`<br>列を乱択 treap で持ち、挿入・削除・区間作用・区間積・区間反転をする（演算は LazySegTree と同じ約束）
  - `ImplicitTreap(Op op_, S e_, Mapping m_, Composition c_, F id_)`<br>空の列を作る
  - `int size() const`<br>長さを返す。O(1)
  - `void insert(int i, const S& x)`<br>位置 i に x を挿入する。期待 O(log n)
  - `void erase(int i)`<br>位置 i を削除する。期待 O(log n)
  - `S prod(int l, int r)`<br>[l, r) の積を返す。期待 O(log n)
  - `void apply(int l, int r, const F& f)`<br>[l, r) に作用 f をかける。期待 O(log n)
  - `void reverse(int l, int r)`<br>[l, r) を反転する。期待 O(log n)
  - `S get(int i)`<br>位置 i の値を返す。期待 O(log n)
  - `void set(int i, const S& x)`<br>位置 i の値を x にする。期待 O(log n)
  - `std::vector<S> to_vector()`<br>列全体を vector で返す。O(n)
- `template <typename S, typename F, typename Op, typename Mapping, typename Composition> ImplicitTreap<S, F, Op, Mapping, Composition> make_treap(const std::vector<S>& v, Op op, S e, Mapping m, Composition c, F id)`<br>列 v から ImplicitTreap を作る。O(n)
- **SplayMap**　`template <typename K = long long, typename V = long long> struct SplayMap`<br>順序付き辞書（splay 木）
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `V* find(const K& k)`<br>k の値へのポインタを返す（無ければ nullptr）。償却 O(log n)
  - `const K* lower_bound(const K& k)`<br>k 以上の最小のキーへのポインタを返す（無ければ nullptr）。償却 O(log n)
  - `void set(const K& k, const V& v)`<br>k の値を v にする（無ければ追加）。償却 O(log n)
  - `bool erase(const K& k)`<br>k を削除し、あれば true。償却 O(log n)
- **PersistentArray**　`template <typename T = long long> struct PersistentArray`<br>永続配列（版ごとの値を残す）
  - `explicit PersistentArray(const std::vector<T>& v)`<br>列 v を版 0 として作る。O(n)
  - `int versions() const`<br>版の数を返す。O(1)
  - `const T& get(int ver, int i) const`<br>版 ver の a[i] を返す。O(log n)
  - `int set(int ver, int i, const T& v)`<br>版 ver の a[i] を v にした新しい版の番号を返す。O(log n)
- **PersistentStack**　`template <typename T = long long> struct PersistentStack`<br>永続スタック（版 0 は空）
  - `int push(int ver, const T& x)`<br>版 ver に x を積んだ新しい版の番号を返す。O(1)
  - `int pop(int ver)`<br>版 ver から 1 個取り除いた新しい版の番号を返す。O(1)
  - `bool empty(int ver) const`<br>版 ver が空か。O(1)
  - `int size(int ver) const`<br>版 ver の要素数を返す。O(1)
  - `const T& top(int ver) const`<br>版 ver の先頭を返す。O(1)
- **PersistentQueue**　`template <typename T = long long> struct PersistentQueue`<br>永続キュー（版 0 は空）
  - `int push(int vr, const T& x)`<br>版 vr の末尾に x を加えた新しい版の番号を返す。O(log q)
  - `int pop(int vr)`<br>版 vr の先頭を除いた新しい版の番号を返す。O(1)
  - `int size(int vr) const`<br>版 vr の要素数を返す。O(1)
  - `bool empty(int vr) const`<br>版 vr が空か。O(1)
  - `const T& front(int vr) const`<br>版 vr の先頭を返す。O(log q)
- **DynamicBitset**　`struct DynamicBitset`<br>長さを実行時に決める bitset
  - `explicit DynamicBitset(std::size_t n_ = 0)`<br>長さ n の全 0 で作る。O(n / 64)
  - `std::size_t size() const`<br>長さを返す。O(1)
  - `void resize(std::size_t m)`<br>長さを m に変える。O(m / 64)
  - `bool test(std::size_t i) const`<br>ビット i を返す。O(1)
  - `void set(std::size_t i, bool v = true)`<br>ビット i を v にする。O(1)
  - `void reset(std::size_t i)`<br>ビット i を 0 にする。O(1)
  - `void flip(std::size_t i)`<br>ビット i を反転する。O(1)
  - **reference**　`class reference`<br>1 ビットを参照する代理オブジェクト（bool へ変換でき、bool や別のビットを代入できる）
    - `operator bool() const`<br>参照先のビットを返す。O(1)
    - `reference& operator=(bool v)`<br>参照先のビットを v にする。O(1)
    - `reference& flip()`<br>参照先のビットを反転する。O(1)
  - `reference operator[](std::size_t i)`<br>ビット i を読み書きする（0 ≤ i < size()）。非 const は reference、const は bool を返す。O(1)
  - `DynamicBitset& operator&=(const DynamicBitset& o)`<br>ビットごとの演算 & | ^ ~ << >>（と複合代入）。O(n / 64)
  - `bool operator==(const DynamicBitset& o) const`<br>等しいか。O(n / 64)
  - `std::size_t count() const`<br>1 の個数を返す。O(n / 64)
  - `bool any() const`<br>1 があるか。O(n / 64)
  - `std::size_t find_first() const`<br>最初の 1 の位置を返す（無ければ n）。O(n / 64)
  - `std::size_t find_next(std::size_t i) const`<br>i より後の最初の 1 の位置を返す（無ければ n）。O(n / 64)
- **BinaryTrie**　`template <int B = 30> struct BinaryTrie`<br>[0, 2^B) の整数の多重集合（Binary Trie、全体 xor つき）
  - `int size() const`<br>要素数を返す。O(1)
  - `void xor_all(std::uint64_t v)`<br>全要素を x ^ v に置き換える。O(1)
  - `void insert(std::uint64_t x, int k = 1)`<br>x を k 個追加する。O(B)
  - `int count(std::uint64_t x) const`<br>x の個数を返す。O(B)
  - `void erase(std::uint64_t x, int k = 1)`<br>x を k 個削除する。O(B)
  - `std::uint64_t min_xor(std::uint64_t v) const`<br>min (a ^ v) を返す（非空）。O(B)
  - `std::uint64_t max_xor(std::uint64_t v) const`<br>max (a ^ v) を返す（非空）。O(B)
  - `std::uint64_t kth(int k) const`<br>小さい方から k 番目（0 始まり）を返す。O(B)
  - `int count_less(std::uint64_t y) const`<br>y 未満の個数を返す。O(B)
- **InsertionOrderedSet**　`template <typename K = long long> struct InsertionOrderedSet`<br>挿入順を保つ整数キーの集合
  - `std::size_t size() const`<br>要素数を返す。O(1)
  - `bool contains(K k) const`<br>k を含むか。期待 O(1)
  - `bool insert(K k)`<br>k を末尾に追加し、新規なら true。期待 O(1)
  - `bool erase(K k)`<br>k を削除し、あれば true。期待 O(1)
  - `template <typename F> void for_each(F f) const`<br>残っている要素を登録順に f へ渡す。O(n)
  - `std::vector<K> to_vector() const`<br>残っている要素を登録順に返す。O(n)

## data_structure/wavelet.hpp

MULTI-07 静的区間頻度 / MULTI-08 区間の異なる値の個数 / MULTI-09 簡潔ビットベクトル / MULTI-10 Wavelet Matrix

```cpp
#include "data_structure/wavelet.hpp"
```

- **RangeFrequency**　`template <typename T = long long> struct RangeFrequency`<br>静的な列の区間内の値の個数
  - `explicit RangeFrequency(const std::vector<T>& v)`<br>列 v から作る。O(n log n)
  - `int count(int l, int r, const T& x) const`<br>[l, r) 中の x の個数を返す。O(log n)
- `template <typename T> std::vector<int> distinct_count(const std::vector<T>& v, const std::vector<std::pair<int, int>>& queries)`<br>各区間 [l, r) の異なる値の個数を返す（オフライン）。O((n + q) log n)
- **BitVector**　`struct BitVector`<br>rank・select つきの簡潔ビットベクトル
  - `explicit BitVector(int n_ = 0)`<br>長さ n の全 0 で作る。O(n / 64)
  - `void set(int i)`<br>ビット i を 1 にする（build 前）。O(1)
  - `void build()`<br>rank 用の表を作る。O(n / 64)
  - `bool access(int i) const`<br>ビット i を返す。O(1)
  - `int rank1(int k) const`<br>[0, k) の 1 の個数を返す。O(1)
  - `int rank0(int k) const`<br>[0, k) の 0 の個数を返す。O(1)
  - `int ones() const`<br>1 の総数を返す。O(1)
  - `int select1(int k) const`<br>k 番目（0 始まり）の 1 の位置を返す（無ければ −1）。O(log n)
  - `int select0(int k) const`<br>k 番目（0 始まり）の 0 の位置を返す（無ければ −1）。O(log n)
- **WaveletMatrix**　`template <typename T = long long> struct WaveletMatrix`<br>静的な列の区間 k 番目・値の範囲の個数（Wavelet Matrix）
  - `explicit WaveletMatrix(const std::vector<T>& v)`<br>列 v から作る。O(n log n)
  - `T access(int i) const`<br>a[i] を返す。O(log σ)
  - `T kth_smallest(int l, int r, int k) const`<br>[l, r) で小さい方から k 番目（0 始まり）を返す。O(log σ)
  - `T kth_largest(int l, int r, int k) const`<br>[l, r) で大きい方から k 番目（0 始まり）を返す。O(log σ)
  - `int range_freq(int l, int r, const T& lo, const T& hi) const`<br>[l, r) で値が [lo, hi) の個数を返す。O(log σ)
  - `std::optional<T> prev_value(int l, int r, const T& hi) const`<br>[l, r) で hi 未満の最大値を返す（無ければ nullopt）。O(log σ)
  - `std::optional<T> next_value(int l, int r, const T& lo) const`<br>[l, r) で lo 以上の最小値を返す（無ければ nullopt）。O(log σ)
- **WeightedWaveletMatrix**　`template <typename T = long long, typename W = long long> struct WeightedWaveletMatrix`<br>重み付き Wavelet Matrix（値の範囲の重み和・小さい方から k 個の重み和）
  - `template <typename U> WeightedWaveletMatrix(const std::vector<T>& v, const std::vector<U>& w)`<br>キー列 v と重み列 w から作る。O(n log n)
  - `W sum(int l, int r, const T& lo, const T& hi) const`<br>[l, r) で値が [lo, hi) の要素の重み和を返す。O(log σ)
  - `int count(int l, int r, const T& lo, const T& hi) const`<br>[l, r) で値が [lo, hi) の個数を返す。O(log σ)
  - `W kth_smallest_sum(int l, int r, int k) const`<br>[l, r) で小さい方から k 個の重み和を返す（同値は前の位置から）。O(log σ)
- **DynamicWaveletMatrix**　`template <int B> struct DynamicWaveletMatrix`<br>挿入・削除できる Wavelet Matrix（値は [0, 2^B)）
  - `int size() const`<br>長さを返す。O(1)
  - `void insert(int i, U x)`<br>位置 i に x を挿入する。O(B log n)
  - `void erase(int i)`<br>位置 i を削除する。O(B log n)
  - `U access(int i) const`<br>a[i] を返す。O(B log n)
  - `void set(int i, U x)`<br>a[i] を x にする。O(B log n)
  - `U kth_smallest(int l, int r, int k) const`<br>[l, r) で小さい方から k 番目（0 始まり）を返す。O(B log n)
  - `int count_less(int l, int r, U c) const`<br>[l, r) で c 未満の個数を返す。O(B log n)
  - `int range_freq(int l, int r, U lo, U hi) const`<br>[l, r) で値が [lo, hi) の個数を返す。O(B log n)
  - `int rank(int r, U x) const`<br>[0, r) の x の個数を返す。O(B log n)
