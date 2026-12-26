# API リファレンス

`scripts/gen_reference.py` がヘッダの宣言から生成する（手で編集しない）。各ヘッダの include 先、名前空間、公開されている型・関数の宣言を並べる。
説明・計算量・制約は各ヘッダ冒頭のコメントにある。使い道から探すときは [問題から引くガイド](guide/README.md)。

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru` の中にある。表の「名前空間」はその中の位置（例 `amentorimaru::stern_brocot`）。
- `inline`・`constexpr`・`noexcept` は省いて載せる。内部用（`*detail*` 名前空間、private）は載せない。

## 目次

- **基盤**（`base/`）: [base](#ref-base-base-hpp)、[debug](#ref-base-debug-hpp)、[types](#ref-base-types-hpp)
- **入出力**（`io/`）: [fast_io](#ref-io-fast-io-hpp)、[io](#ref-io-io-hpp)
- **配列**（`array/`）: [array](#ref-array-array-hpp)、[prefix_sum](#ref-array-prefix-sum-hpp)
- **ビット演算**（`bit/`）: [enumerate](#ref-bit-enumerate-hpp)
- **データ構造**（`data_structure/`）: [collections](#ref-data-structure-collections-hpp)、[fenwick](#ref-data-structure-fenwick-hpp)、[hash_table](#ref-data-structure-hash-table-hpp)、[multi](#ref-data-structure-multi-hpp)、[queue](#ref-data-structure-queue-hpp)、[segtree](#ref-data-structure-segtree-hpp)、[segtree_extra](#ref-data-structure-segtree-extra-hpp)、[sequence](#ref-data-structure-sequence-hpp)、[wavelet](#ref-data-structure-wavelet-hpp)
- **数学**（`math/`）: [bigint](#ref-math-bigint-hpp)、[combinatorics](#ref-math-combinatorics-hpp)、[convolution](#ref-math-convolution-hpp)、[fps](#ref-math-fps-hpp)、[fraction](#ref-math-fraction-hpp)、[game](#ref-math-game-hpp)、[gf2](#ref-math-gf2-hpp)、[integer](#ref-math-integer-hpp)、[matrix](#ref-math-matrix-hpp)、[modint](#ref-math-modint-hpp)、[ntt](#ref-math-ntt-hpp)、[ntt_avx2](#ref-math-ntt-avx2-hpp)、[ntt_primes](#ref-math-ntt-primes-hpp)、[numeric](#ref-math-numeric-hpp)、[prime](#ref-math-prime-hpp)、[set_function](#ref-math-set-function-hpp)
- **グラフ**（`graph/`）: [connectivity](#ref-graph-connectivity-hpp)、[dsu](#ref-graph-dsu-hpp)、[dsu_extra](#ref-graph-dsu-extra-hpp)、[flow](#ref-graph-flow-hpp)、[graph](#ref-graph-graph-hpp)、[graph_extra](#ref-graph-graph-extra-hpp)、[graph_search](#ref-graph-graph-search-hpp)、[matching](#ref-graph-matching-hpp)、[mst](#ref-graph-mst-hpp)、[mst_extra](#ref-graph-mst-extra-hpp)、[rollback_dsu](#ref-graph-rollback-dsu-hpp)、[shortest_path](#ref-graph-shortest-path-hpp)、[shortest_path_extra](#ref-graph-shortest-path-extra-hpp)、[weighted_dsu](#ref-graph-weighted-dsu-hpp)
- **木**（`tree/`）: [euler_tour_tree](#ref-tree-euler-tour-tree-hpp)、[hld](#ref-tree-hld-hpp)、[link_cut_tree](#ref-tree-link-cut-tree-hpp)、[static_top_tree](#ref-tree-static-top-tree-hpp)、[tree](#ref-tree-tree-hpp)、[tree_advanced](#ref-tree-tree-advanced-hpp)、[tree_extra](#ref-tree-tree-extra-hpp)
- **グリッド**（`grid/`）: [grid](#ref-grid-grid-hpp)
- **DP**（`dp/`）: [dp](#ref-dp-dp-hpp)、[dp_extra](#ref-dp-dp-extra-hpp)、[optimization](#ref-dp-optimization-hpp)
- **探索**（`search/`）: [binary_search](#ref-search-binary-search-hpp)、[search](#ref-search-search-hpp)
- **文字列**（`string/`）: [aho_corasick](#ref-string-aho-corasick-hpp)、[rolling_hash](#ref-string-rolling-hash-hpp)、[string](#ref-string-string-hpp)、[string_algo](#ref-string-string-algo-hpp)、[string_index](#ref-string-string-index-hpp)、[suffix_array](#ref-string-suffix-array-hpp)、[trie](#ref-string-trie-hpp)
- **幾何**（`geometry/`）: [circle](#ref-geometry-circle-hpp)、[geometry](#ref-geometry-geometry-hpp)
- **ヒューリスティック**（`heuristic/`）: [ahc](#ref-heuristic-ahc-hpp)、[annealing](#ref-heuristic-annealing-hpp)、[beam_tools](#ref-heuristic-beam-tools-hpp)、[beamsearch](#ref-heuristic-beamsearch-hpp)、[local_search](#ref-heuristic-local-search-hpp)
- **乱数**（`random/`）: [random](#ref-random-random-hpp)、[seed](#ref-random-seed-hpp)
- **その他**（`other/`）: [offline](#ref-other-offline-hpp)、[timer](#ref-other-timer-hpp)
- **テスト補助**（`testing/`）: [testing](#ref-testing-testing-hpp)

## 基盤

<a id="ref-base-base-hpp"></a>

### base/base.hpp

BASE-01 整数型と INF 定数 / BASE-02 chmin・chmax / BASE-03 多次元 vector 生成 / BASE-05 再帰ラムダ

```cpp
#include "base/base.hpp"
```

- 別名　`using ll = long long`
- 別名　`using ull = unsigned long long`
- 別名　`using i128 = __int128`
- 別名　`using u128 = unsigned __int128`
- `template <typename T = long long> T infinity()`
- 定数　`int INF32 = infinity<int>()`
- 定数　`long long INF64 = infinity<long long>()`
- `template <typename T, typename U> bool chmin(T& a, const U& b)`
- `template <typename T, typename U> bool chmax(T& a, const U& b)`
- `template <typename T> std::vector<T> make_vec(std::size_t n, const T& init)`
- `template <typename T, typename... Args> auto make_vec(std::size_t n, Args... rest)`
- **RecLambda**　`template <typename F> struct RecLambda`
  - `F f`
  - `template <typename... Args> decltype(auto)operator()(Args&&... args) const`
  - `template <typename... Args> decltype(auto)operator()(Args&&... args)`
- `template <typename F> RecLambda<std::decay_t<F>> rec_lambda(F&& f)`
- `template <typename C> int isize(const C& c)`
- **Enumerate**　`template <typename C> struct Enumerate`
  - `C c`
  - `using It = decltype(std::begin(std::declval<C&>()))`
  - **iterator**　`struct iterator`
    - `std::size_t i`
    - `It it`
    - 演算子　`*` `++` `!=` `==`
  - `iterator begin()`
  - `iterator end()`
- `template <typename C> Enumerate<C> enumerate(C&& c)`
- **StaticVector**　`template <typename T, std::size_t N> struct StaticVector`
  - `std::size_t n = 0`
  - `std::size_t size() const`
  - `bool empty() const`
  - `static std::size_t capacity()`
  - `void push_back(const T& x)`
  - `void pop_back()`
  - `void clear()`
  - `T& back()`
  - `T& operator[](std::size_t i)`
  - `const T& operator[](std::size_t i) const`
  - `T* begin()`
  - `T* end()`
  - `const T* begin() const`
  - `const T* end() const`
- **FlatIndex**　`template <std::size_t K> struct FlatIndex`
  - `std::array<std::size_t, K> dims`
  - `explicit FlatIndex(const std::array<std::size_t, K>& d)`
  - `std::size_t size() const`
  - `template <typename... I> std::size_t operator()(I... idx) const`
  - `std::array<std::size_t, K> unflatten(std::size_t id) const`

<a id="ref-base-debug-hpp"></a>

### base/debug.hpp

BASE-04 範囲出力付きデバッグ

```cpp
#include "base/debug.hpp"
```

- `template <typename T> void debug_print(std::ostream& os, const T& x)`
- `template <typename C> void debug_range(const C& v, long long l, long long r, std::ostream& os = std::cerr)`

<a id="ref-base-types-hpp"></a>

### base/types.hpp

型引数の既定（guide/types.md）

```cpp
#include "base/types.hpp"
```

- 別名　`using default_value_t = long long`
- 別名　`template <typename U> using default_sum_t = typename types_detail::default_sum<std::remove_cv_t<U>>::type`
- 別名　`template <typename... Ts> using default_coord_t = default_sum_t<std::common_type_t<Ts...>>`

## 入出力

<a id="ref-io-fast-io-hpp"></a>

### io/fast_io.hpp

IO-01 高速入力 / IO-02 バッファ出力

```cpp
#include "io/fast_io.hpp"
```

- **FastInput**　`struct FastInput`
  - `static std::size_t BUF = 1<<16`
  - `std::FILE* fp`
  - `char buf[BUF]`
  - `std::size_t pos = 0, len = 0`
  - `bool ended = false`
  - `explicit FastInput(std::FILE* f = stdin)`
  - `int peek()`
  - `int get()`
  - `int skip()`
  - `bool eof() const`
  - `std::string word()`
  - `template <typename T> T read()`
  - `template <typename... T> void operator()(T&... xs)`
- **FastOutput**　`struct FastOutput`
  - `static std::size_t BUF = 1<<16`
  - `std::FILE* fp`
  - `char buf[BUF]`
  - `std::size_t len = 0`
  - `int precision = 15`
  - `explicit FastOutput(std::FILE* f = stdout)`
  - `~FastOutput()`
  - `FastOutput(const FastOutput&) = delete`
  - `void flush()`
  - `void put(char c)`
  - `void write_bytes(const char* s, std::size_t n)`
  - `template <typename T> void write(const T& x)`
  - `template <typename... T> void operator()(const T&... xs)`
  - 演算子　`=`

<a id="ref-io-io-hpp"></a>

### io/io.hpp

IO-03 128 bit 整数の入出力 / IO-05 配列・行列の入出力 / IO-06 複数列の読み分け

```cpp
#include "io/io.hpp"
```

- `std::string to_string(unsigned __int128 x)`
- `std::string to_string(__int128 x)`
- `unsigned __int128 parse_u128(const std::string& s)`
- `__int128 parse_i128(const std::string& s)`
- `template <typename T = long long> T read(std::istream& is = std::cin)`
- `template <typename T = long long> std::vector<T> read_vec(std::size_t n, std::istream& is = std::cin)`
- `template <typename T = long long> std::vector<std::vector<T>> read_mat(std::size_t h, std::size_t w, std::istream& is = std::cin)`
- `template <typename T> void print_vec(const std::vector<T>& v, const std::string& sep = "", std::ostream& os = std::cout)`
- `template <typename T> void print_mat(const std::vector<std::vector<T>>& m, const std::string& sep = "", std::ostream& os = std::cout)`
- `template <typename... Ts> std::tuple<std::vector<Ts>...> read_columns(std::size_t n, std::istream& is = std::cin)`
- `template <typename T> void decrement(std::vector<T>& v, T k = 1)`
- `const char* yesno(bool b)`
- `void yes_no(bool b, std::ostream& os = std::cout)`
- `template <typename... Ts> void print(const Ts&... xs)`
- `template <typename... Ts> void ask(const Ts&... xs)`
- `std::string fixed(long double x, int digits)`

## 配列

<a id="ref-array-array-hpp"></a>

### array/array.hpp

ARR-01 座標圧縮と逆変換 / ARR-02 sort・unique / ARR-03 argsort / ARR-05 逆順列 / ARR-08 転倒数

```cpp
#include "array/array.hpp"
```

- `template <typename T> void sort_unique(std::vector<T>& v)`
- **Compress**　`template <typename T = long long> struct Compress`
  - `std::vector<T> xs`
  - `Compress() = default`
  - `explicit Compress(std::vector<T> v)`
  - `int size() const`
  - `int lower(const T& x) const`
  - `int index(const T& x) const`
  - `const T& operator[](int i) const`
  - `std::vector<int> compress(const std::vector<T>& w) const`
- `template <typename T, typename Comp = std::less<T>> std::vector<int> argsort(const std::vector<T>& v, Comp comp = Comp())`
- `std::vector<int> inverse_permutation(const std::vector<int>& p)`
- `template <typename T> long long inversion_count(const std::vector<T>& v)`
- `template <typename C> std::vector<std::pair<typename C::value_type, long long>> run_length(const C& v)`
- `template <typename C = void, typename T> auto run_length_decode(const std::vector<std::pair<T, long long>>& r)`
- `template <typename T> HashMap<T, long long> frequency(const std::vector<T>& v)`
- `template <typename T> std::vector<long long> frequency_dense(const std::vector<T>& v, std::size_t U)`
- `template <typename T> T mex(const std::vector<T>& v)`
- `template <typename T> std::vector<T> permute(const std::vector<T>& a, const std::vector<int>& p)`
- `std::vector<int> compose(const std::vector<int>& p, const std::vector<int>& q)`
- `std::vector<std::vector<int>> cycles(const std::vector<int>& p)`
- `std::vector<int> permutation_power(const std::vector<int>& p, long long k)`
- `template <typename T> std::vector<T> adjacent_diff(const std::vector<T>& a)`
- `template <typename T> std::vector<std::pair<T, T>> merge_intervals(std::vector<std::pair<T, T>> iv)`
- `template <typename T, typename Op> std::vector<T> exclusive_products(const std::vector<T>& a, Op op, const T& e)`
- `template <typename T, typename Comp = std::less<T>> std::vector<int> stable_rank(const std::vector<T>& a, Comp comp = Comp())`

<a id="ref-array-prefix-sum-hpp"></a>

### array/prefix_sum.hpp

SUM-01 一次元累積和 / SUM-02 二次元累積和 / SUM-04 一次元いもす / SUM-05 二次元いもす

```cpp
#include "array/prefix_sum.hpp"
```

- **PrefixSum**　`template <typename T = long long> struct PrefixSum`
  - `std::vector<T> data`
  - `PrefixSum()`
  - `template <typename U> explicit PrefixSum(const std::vector<U>& v)`
  - `int size() const`
  - `T sum(int l, int r) const`
- **PrefixSum2D**　`template <typename T = long long> struct PrefixSum2D`
  - `int h = 0, w = 0`
  - `std::vector<std::vector<T>> data`
  - `template <typename U> explicit PrefixSum2D(const std::vector<std::vector<U>>& m)`
  - `T sum(int r0, int c0, int r1, int c1) const`
- **Imos**　`template <typename T = long long> struct Imos`
  - `std::vector<T> diff`
  - `bool built = false`
  - `explicit Imos(int n = 0)`
  - `int size() const`
  - `void add(int l, int r, T x)`
  - `std::vector<T> build()`
- **Imos2D**　`template <typename T = long long> struct Imos2D`
  - `int h, w`
  - `std::vector<std::vector<T>> diff`
  - `bool built = false`
  - `Imos2D(int h_, int w_)`
  - `void add(int r0, int c0, int r1, int c1, T x)`
  - `std::vector<std::vector<T>> build()`
- **PrefixSum3D**　`template <typename T = long long> struct PrefixSum3D`
  - `int X = 0, Y = 0, Z = 0`
  - `std::vector<T> data`
  - `std::size_t id(int x, int y, int z) const`
  - `template <typename U> explicit PrefixSum3D(const std::vector<std::vector<std::vector<U>>>& a)`
  - `T sum(int x0, int y0, int z0, int x1, int y1, int z1) const`
- **DiagonalSum**　`template <typename T = long long> struct DiagonalSum`
  - `int h = 0, w = 0`
  - `std::vector<std::vector<T>> dn, an`
  - `template <typename U> explicit DiagonalSum(const std::vector<std::vector<U>>& m)`
  - `T down(int r, int c, int k) const`
  - `T anti(int r, int c, int k) const`
- **CircularSum**　`template <typename T = long long> struct CircularSum`
  - `PrefixSum<T> ps`
  - `template <typename U> explicit CircularSum(const std::vector<U>& v)`
  - `T sum(int start, long long len) const`
- **ArithmeticImos**　`template <typename T = long long> struct ArithmeticImos`
  - `std::vector<T> d1, d2`
  - `bool built = false`
  - `explicit ArithmeticImos(int n = 0)`
  - `int size() const`
  - `void add(int l, int r, T a, T d)`
  - `std::vector<T> build()`
- **RectangleAdd**　`template <typename X = long long, typename T = long long> struct RectangleAdd`
  - **Rect**　`struct Rect`
    - `X x0, y0, x1, y1`
    - `T w`
  - `std::vector<Rect> rects`
  - `void add(X x0, X y0, X x1, X y1, T w)`
  - **Result**　`struct Result`
    - `std::vector<X> xs, ys`
    - `std::vector<std::vector<T>> cell`
  - `Result build() const`

## ビット演算

<a id="ref-bit-enumerate-hpp"></a>

### bit/enumerate.hpp

BIT-01〜12 ビットと列挙

```cpp
#include "bit/enumerate.hpp"
```

- `template <typename F> void for_each_bit(std::uint64_t mask, F f)`
- `template <typename F> void for_each_submask(std::uint64_t mask, F f)`
- `template <typename F> void for_each_k_subset(int n, int k, F f)`
- `template <typename F> void for_each_supermask(std::uint64_t mask, int n, F f)`
- `std::vector<std::uint64_t> gray_code(int n)`
- `template <typename F> void for_each_product(const std::vector<int>& sizes, F f)`
- `template <typename F> void for_each_combination(int n, int k, F f)`
- `template <typename F> void for_each_multicombination(int n, int k, F f)`
- `template <typename F> void for_each_partition(int n, F f)`
- `template <typename F> void for_each_set_partition(int n, F f)`
- `template <typename F> void for_each_perfect_matching(int n, F f)`
- `std::uint64_t permutation_rank(const std::vector<int>& p)`
- `std::vector<int> permutation_unrank(int n, std::uint64_t r)`

## データ構造

<a id="ref-data-structure-collections-hpp"></a>

### data_structure/collections.hpp

QUEUE-04 SWAG deque / QUEUE-05 削除可能ヒープ / QUEUE-06 meld 可能ヒープ / QUEUE-07 両端優先度付きキュー

```cpp
#include "data_structure/collections.hpp"
```

- **SWAGDeque**　`template <typename T, typename Op> struct SWAGDeque`
  - `std::vector<T> f, b, fa, ba`
  - `Op op`
  - `T e`
  - `SWAGDeque(Op op_, T e_)`
  - `std::size_t size() const`
  - `bool empty() const`
  - `void push_front(const T& x)`
  - `void push_back(const T& x)`
  - `void rebuild(std::vector<T> all, std::size_t k)`
  - `std::vector<T> sequence() const`
  - `const T& front() const`
  - `const T& back() const`
  - `void pop_front()`
  - `void pop_back()`
  - `T fold() const`
- **ErasableHeap**　`template <typename T, typename Cmp = std::less<T>> struct ErasableHeap`
  - `std::priority_queue<T, std::vector<T>, Cmp> q, del`
  - `std::size_t n = 0`
  - `void normalize()`
  - `void push(const T& x)`
  - `void erase(const T& x)`
  - `const T& top()`
  - `void pop()`
  - `std::size_t size() const`
  - `bool empty() const`
- **LeftistHeap**　`template <typename T, typename Cmp = std::less<T>> struct LeftistHeap`
  - **Node**　`struct Node`
    - `T val`
    - `int l, r, rank`
  - `std::vector<Node> t`
  - `Cmp cmp`
  - `int make(const T& x)`
  - `int rk(int x) const`
  - `int meld(int a, int b)`
  - `const T& top(int a) const`
  - `int pop(int a)`
  - `int push(int a, const T& x)`
- **DoubleEndedPQ**　`template <typename T = long long> struct DoubleEndedPQ`
  - `std::multiset<T> s`
  - `void push(const T& x)`
  - `const T& min() const`
  - `const T& max() const`
  - `void pop_min()`
  - `void pop_max()`
  - `std::size_t size() const`
  - `bool empty() const`
- **MedianKeeper**　`template <typename T = long long> struct MedianKeeper`
  - `std::multiset<T> lo, hi`
  - `void balance()`
  - `void insert(const T& x)`
  - `void erase(const T& x)`
  - `std::size_t size() const`
  - `const T& median() const`
  - `T abs_sum() const`
- **TopKSum**　`template <typename T = long long> struct TopKSum`
  - `std::size_t k`
  - `std::multiset<T> top, rest`
  - `explicit TopKSum(std::size_t k_)`
  - `void balance()`
  - `void insert(const T& x)`
  - `void erase(const T& x)`
  - `T sum() const`
  - `std::size_t size() const`
- **IntervalSet**　`template <typename T = long long> struct IntervalSet`
  - `std::map<T, T> m`
  - `void insert(T l, T r)`
  - `void erase(T l, T r)`
  - `std::optional<std::pair<T, T>> find(T x) const`
  - `bool contains(T x) const`
  - `T covered() const`
  - `T next_free(T x) const`
  - `std::vector<std::pair<T, T>> intervals() const`
- **IntervalMap**　`template <typename T = long long, typename V = long long> struct IntervalMap`
  - `std::map<T, V> m`
  - `T lo, hi`
  - `IntervalMap(T lo_, T hi_, V init)`
  - `typename std::map<T, V>::iterator split(T x)`
  - `template <typename F> void assign(T l, T r, V v, F f)`
  - `void assign(T l, T r, V v)`
  - `const V& get(T x) const`
  - `std::vector<std::tuple<T, T, V>> segments(T l, T r) const`
- **DynamicMex**　`struct DynamicMex`
  - `int n`
  - `std::vector<int> cnt`
  - `std::set<int> missing`
  - `std::map<long long, int> outside`
  - `explicit DynamicMex(int n_)`
  - `void insert(long long x)`
  - `void erase(long long x)`
  - `int mex() const`
- **OrderedMultiset**　`template <typename T = long long> struct OrderedMultiset`
  - **Node**　`struct Node`
    - `T key`
    - `std::uint64_t pri`
    - `int l, r, sz`
  - `std::vector<Node> t`
  - `std::vector<int> free_ids`
  - `int root = -1`
  - `int sz(int x) const`
  - `void upd(int x)`
  - `std::pair<int, int> split(int x, const T& k, bool strict)`
  - `int merge(int a, int b)`
  - `int size() const`
  - `void insert(const T& k)`
  - `bool erase(const T& k)`
  - `int count_less(const T& k) const`
  - `int count_less_equal(const T& k) const`
  - `int count(const T& k) const`
  - `const T& kth(int k) const`
- **IntegerSet**　`struct IntegerSet`
  - `int n, cnt = 0`
  - `std::vector<std::vector<std::uint64_t>> b`
  - `explicit IntegerSet(int n_)`
  - `bool contains(int x) const`
  - `bool insert(int x)`
  - `bool erase(int x)`
  - `int size() const`
  - `int next(int x) const`
  - `int prev(int x) const`

<a id="ref-data-structure-fenwick-hpp"></a>

### data_structure/fenwick.hpp

SEG-01 Fenwick Tree / SEG-02 Fenwick Tree 上の二分探索 / SEG-03 区間加算・区間和 BIT

```cpp
#include "data_structure/fenwick.hpp"
```

- **Fenwick**　`template <typename T = long long> struct Fenwick`
  - `int n = 0`
  - `std::vector<T> t`
  - `explicit Fenwick(int n_ = 0)`
  - `template <typename U> explicit Fenwick(const std::vector<U>& v)`
  - `int size() const`
  - `void add(int i, T x)`
  - `T sum(int r) const`
  - `T sum(int l, int r) const`
  - `int lower_bound(T k) const`
- **RangeAddFenwick**　`template <typename T = long long> struct RangeAddFenwick`
  - `Fenwick<T> b0, b1`
  - `explicit RangeAddFenwick(int n = 0)`
  - `int size() const`
  - `void add(int l, int r, T x)`
  - `T sum(int r) const`
  - `T sum(int l, int r) const`
  - `T get(int i) const`

<a id="ref-data-structure-hash-table-hpp"></a>

### data_structure/hash_table.hpp

SEQ-11 HashSet / SEQ-09 HashMap（整数キー）

```cpp
#include "data_structure/hash_table.hpp"
```

- **HashSet**　`template <typename K = long long> struct HashSet`
  - `using const_iterator = typename Table::template Iter<const K&, const Table>`
  - `using iterator = const_iterator`
  - `HashSet() = default`
  - `explicit HashSet(std::size_t n)`
  - `void reserve(std::size_t n)`
  - `std::size_t size() const`
  - `bool empty() const`
  - `bool contains(K k) const`
  - `std::size_t count(K k) const`
  - `bool insert(K k)`
  - `bool erase(K k)`
  - `void clear()`
  - `const_iterator begin() const`
  - `const_iterator end() const`
- **HashMap**　`template <typename K = long long, typename V = long long> struct HashMap`
  - `using iterator = typename Table::template Iter<Slot&, Table>`
  - `using const_iterator = typename Table::template Iter<const Slot&, const Table>`
  - `HashMap() = default`
  - `explicit HashMap(std::size_t n)`
  - `void reserve(std::size_t n)`
  - `std::size_t size() const`
  - `bool empty() const`
  - `bool contains(K k) const`
  - `std::size_t count(K k) const`
  - `V* find(K k)`
  - `const V* find(K k) const`
  - `V& operator[](K k)`
  - `bool insert(K k, V v)`
  - `bool erase(K k)`
  - `void clear()`
  - `iterator begin()`
  - `iterator end()`
  - `const_iterator begin() const`
  - `const_iterator end() const`

<a id="ref-data-structure-multi-hpp"></a>

### data_structure/multi.hpp

MULTI-01 二次元 BIT / MULTI-02 疎な二次元 BIT / MULTI-03 二次元 Segment Tree / MULTI-04 二次元 Sparse Table

```cpp
#include "data_structure/multi.hpp"
```

- **Fenwick2D**　`template <typename T = long long> struct Fenwick2D`
  - `int h = 0, w = 0`
  - `std::vector<T> t`
  - `Fenwick2D(int h_, int w_)`
  - `void add(int x, int y, T v)`
  - `T sum(int x, int y) const`
  - `T sum(int x1, int y1, int x2, int y2) const`
- **SparseFenwick2D**　`template <typename T = long long, typename C = long long> struct SparseFenwick2D`
  - `std::vector<C> xs`
  - `std::vector<std::vector<C>> ys`
  - `std::vector<std::vector<T>> t`
  - `explicit SparseFenwick2D(std::vector<std::pair<C, C>> points)`
  - `void add(C x, C y, T v)`
  - `T prefix(C x, C y1, C y2) const`
  - `T sum(C x1, C y1, C x2, C y2) const`
- **SegTree2D**　`template <typename S, typename Op> struct SegTree2D`
  - `int h = 0, w = 0, hs = 1, ws = 1`
  - `Op op`
  - `S e`
  - `std::vector<S> d`
  - `SegTree2D(int h_, int w_, Op op_, S e_)`
  - `SegTree2D(const std::vector<std::vector<S>>& g, Op op_, S e_)`
  - `S& at(int i, int j)`
  - `const S& at(int i, int j) const`
  - `void set(int x, int y, S v)`
  - `S get(int x, int y) const`
  - `S row_prod(int i, int y1, int y2) const`
  - `S prod(int x1, int y1, int x2, int y2) const`
- **SparseTable2D**　`template <typename S, typename Op> struct SparseTable2D`
  - `int h = 0, w = 0, lh = 1, lw = 1`
  - `Op op`
  - `std::vector<S> t`
  - `std::vector<int> lg`
  - `std::size_t idx(int a, int b, int i, int j) const`
  - `SparseTable2D(const std::vector<std::vector<S>>& g, Op op_)`
  - `S prod(int x1, int y1, int x2, int y2) const`
- **RangeTree**　`template <typename C = long long> struct RangeTree`
  - `int n = 0, sz = 1`
  - `std::vector<std::pair<C, C>> pts`
  - `std::vector<int> ord`
  - `std::vector<C> xs`
  - `std::vector<std::vector<std::pair<C, int>>> nd`
  - `explicit RangeTree(const std::vector<std::pair<C, C>>& p)`
  - `template <typename F> void visit(C x1, C y1, C x2, C y2, F f) const`
  - `int count(C x1, C y1, C x2, C y2) const`
  - `std::vector<int> enumerate(C x1, C y1, C x2, C y2) const`
- **KDTree**　`template <typename C = long long, int D = 2> struct KDTree`
  - `using P = std::array<C, D>`
  - **Node**　`struct Node`
    - `int id, axis, l, r`
    - `P lo, hi`
  - `std::vector<P> pts`
  - `std::vector<Node> nodes`
  - `int root = -1`
  - `explicit KDTree(const std::vector<P>& p)`
  - `int build(std::vector<int>& ids, int l, int r)`
  - `static C dist2(const P& a, const P& b)`
  - `static C box_dist2(const Node& nd, const P& q)`
  - `std::pair<int, C> nearest(const P& q) const`
  - `void search(int v, const P& q, std::pair<int, C>& best) const`
- `template <typename W, typename C> std::vector<W> rectangle_sum(const std::vector<std::tuple<C, C, W>>& points, const std::vector<std::array<C, 4>>& rects)`
- `template <typename A = long long, typename C> A union_area(const std::vector<std::array<C, 4>>& rects)`

<a id="ref-data-structure-queue-hpp"></a>

### data_structure/queue.hpp

QUEUE-01 単調スタック / QUEUE-02 スライド最小・最大 / QUEUE-03 SWAG キュー

```cpp
#include "data_structure/queue.hpp"
```

- `template <typename T, typename Comp> std::vector<int> nearest(const std::vector<T>& a, Comp comp, bool right)`
- `template <typename T> std::vector<int> next_greater(const std::vector<T>& a)`
- `template <typename T> std::vector<int> next_smaller(const std::vector<T>& a)`
- `template <typename T> std::vector<int> prev_greater(const std::vector<T>& a)`
- `template <typename T> std::vector<int> prev_smaller(const std::vector<T>& a)`
- `template <typename T, typename Comp> std::vector<T> sliding_best(const std::vector<T>& a, int k, Comp better)`
- `template <typename T> std::vector<T> sliding_min(const std::vector<T>& a, int k)`
- `template <typename T> std::vector<T> sliding_max(const std::vector<T>& a, int k)`
- **SWAG**　`template <typename T, typename Op> struct SWAG`
  - `Op op`
  - `T e`
  - `std::vector<T> front_vals, front_fold`
  - `std::vector<T> back_vals`
  - `T back_fold`
  - `SWAG(Op op_, T e_)`
  - `std::size_t size() const`
  - `bool empty() const`
  - `void push(const T& x)`
  - `void pop()`
  - `T fold() const`

<a id="ref-data-structure-segtree-hpp"></a>

### data_structure/segtree.hpp

SEG-04 Segment Tree / SEG-05 区間加算・最小値 / SEG-06 区間更新・区間和 / SEG-07 区間 affine 変換・区間和

```cpp
#include "data_structure/segtree.hpp"
```

- **SegTree**　`template <typename S, typename Op> struct SegTree`
  - `int n = 0, size = 1, log = 0`
  - `std::vector<S> d`
  - `Op op`
  - `S e`
  - `SegTree(int n_, Op op_, S e_)`
  - `SegTree(const std::vector<S>& v, Op op_, S e_)`
  - `void update(int k)`
  - `void set(int p, S x)`
  - `S get(int p) const`
  - `S prod(int l, int r) const`
  - `S all_prod() const`
  - `template <typename F> int max_right(int l, F pred) const`
  - `template <typename F> int min_left(int r, F pred) const`
- **LazySegTree**　`template <typename S, typename F, typename Op, typename Mapping, typename Composition> struct LazySegTree`
  - `int n = 0, size = 1, log = 0`
  - `std::vector<S> d`
  - `std::vector<F> lz`
  - `Op op`
  - `S e`
  - `Mapping mapping`
  - `Composition composition`
  - `F id`
  - `LazySegTree(int n_, Op op_, S e_, Mapping m_, Composition c_, F id_)`
  - `LazySegTree(const std::vector<S>& v, Op op_, S e_, Mapping m_, Composition c_, F id_)`
  - `void update(int k)`
  - `void all_apply(int k, const F& f)`
  - `void push(int k)`
  - `void set(int p, S x)`
  - `S get(int p)`
  - `S prod(int l, int r)`
  - `S all_prod() const`
  - `void apply(int p, const F& f)`
  - `void apply(int l, int r, const F& f)`
- **RangeAddMin**　`template <typename T = long long> struct RangeAddMin`
  - `explicit RangeAddMin(const std::vector<T>& v, T inf)`
  - `RangeAddMin(int n, T inf)`
  - `void add(int l, int r, T x)`
  - `T min(int l, int r)`
  - `void set(int i, T x)`
  - `T get(int i)`
- **RangeAssignSum**　`template <typename T = long long> struct RangeAssignSum`
  - `explicit RangeAssignSum(const std::vector<T>& v)`
  - `, detail::AssignMap<T>(), detail::AssignComp<T>(), F`
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAssignSum(const std::vector<U>& v)`
  - `, detail::AssignMap<T>(), detail::AssignComp<T>(), F`
  - `explicit RangeAssignSum(int n)`
  - `void assign(int l, int r, T x)`
  - `T sum(int l, int r)`
  - `T get(int i)`
- **RangeAffineSum**　`template <typename T = long long> struct RangeAffineSum`
  - `explicit RangeAffineSum(const std::vector<T>& v)`
  - `, detail::AffineMap<T>(), detail::AffineComp<T>(), F`
  - `template <typename U, std::enable_if_t<!std::is_same_v<U, T>, int>= 0> explicit RangeAffineSum(const std::vector<U>& v)`
  - `, detail::AffineMap<T>(), detail::AffineComp<T>(), F`
  - `explicit RangeAffineSum(int n)`
  - `void affine(int l, int r, T a, T b)`
  - `T sum(int l, int r)`
  - `T get(int i)`
- **DualSegTree**　`template <typename F, typename Composition> struct DualSegTree`
  - `int n = 0, size = 1, log = 0`
  - `std::vector<F> lz`
  - `Composition composition`
  - `F id`
  - `DualSegTree(int n_, Composition c_, F id_)`
  - `void push(int k)`
  - `void apply(int l, int r, const F& f)`
  - `F get(int p) const`
- **SparseTable**　`template <typename T, typename Op> struct SparseTable`
  - `std::vector<std::vector<T>> t`
  - `std::vector<int> lg`
  - `Op op`
  - `SparseTable(const std::vector<T>& v, Op op_)`
  - `T prod(int l, int r) const`

<a id="ref-data-structure-segtree-extra-hpp"></a>

### data_structure/segtree_extra.hpp

SEG-08 区間反転・転倒数 / SEG-09 区間 gcd / SEG-11 動的 Segment Tree / SEG-12 永続 Segment Tree

```cpp
#include "data_structure/segtree_extra.hpp"
```

- **FlipInversion**　`struct FlipInversion`
  - `static std::vector<detail::FlipNode> init(const std::vector<int>& a)`
  - `explicit FlipInversion(const std::vector<int>& a)`
  - `void flip(int l, int r)`
  - `long long inversions(int l, int r)`
  - `long long ones(int l, int r)`
- **RangeGcd**　`template <typename T = long long> struct RangeGcd`
  - `explicit RangeGcd(const std::vector<T>& v)`
  - `, T(0))`
  - `void set(int i, T x)`
  - `T gcd(int l, int r) const`
- **DynamicSegTree**　`template <typename S, typename Op> struct DynamicSegTree`
  - **Node**　`struct Node`
    - `S val`
    - `int l = -1, r = -1`
  - `long long lo, hi`
  - `Op op`
  - `S e`
  - `std::vector<Node> t`
  - `DynamicSegTree(long long lo_, long long hi_, Op op_, S e_)`
  - `void set(long long i, S x)`
  - `S get(long long i) const`
  - `S prod(long long l, long long r) const`
  - `S rec(int v, long long nl, long long nr, long long l, long long r) const`
- **PersistentSegTree**　`template <typename S, typename Op> struct PersistentSegTree`
  - **Node**　`struct Node`
    - `S val`
    - `int l, r`
  - `int n`
  - `Op op`
  - `S e`
  - `std::vector<Node> t`
  - `std::vector<int> roots`
  - `PersistentSegTree(const std::vector<S>& v, Op op_, S e_)`
  - `int build(const std::vector<S>& v, int l, int r)`
  - `int versions() const`
  - `int set_rec(int v, int l, int r, int i, const S& x)`
  - `int set(int ver, int i, const S& x)`
  - `S prod_rec(int v, int nl, int nr, int l, int r) const`
  - `S prod(int ver, int l, int r) const`
  - `S get(int ver, int i) const`
- **SegTreeBeats**　`struct SegTreeBeats`
  - `static long long INF = std::numeric_limits<long long>::max()/ 4`
  - **Node**　`struct Node`
    - `long long sum = 0, mx = -INF, mx2 = -INF, mn = INF, mn2 = INF, lz = 0`
    - `int mxc = 0, mnc = 0, len = 0`
  - `int n, sz = 1`
  - `std::vector<Node> t`
  - `explicit SegTreeBeats(const std::vector<long long>& v)`
  - `Node& at(int k)`
  - `void pull(int k)`
  - `void apply_chmin(int k, long long x)`
  - `void apply_chmax(int k, long long x)`
  - `void apply_add(int k, long long x)`
  - `void push(int k)`
  - `template <int TYPE> void update(int k, int nl, int nr, int l, int r, long long x)`
  - `void chmin(int l, int r, long long x)`
  - `void chmax(int l, int r, long long x)`
  - `void add(int l, int r, long long x)`
  - `template <typename F> void query(int k, int nl, int nr, int l, int r, F& f)`
  - `long long sum(int l, int r)`
  - `long long max(int l, int r)`
  - `long long min(int l, int r)`
- **DisjointSparseTable**　`template <typename S, typename Op> struct DisjointSparseTable`
  - `std::vector<std::vector<S>> t`
  - `Op op`
  - `std::size_t n`
  - `DisjointSparseTable(const std::vector<S>& v, Op op_)`
  - `S prod(int l, int r) const`
- **LinearRmq**　`template <typename T, typename Cmp = std::less<T>> struct LinearRmq`
  - `std::vector<T> a`
  - `std::vector<std::uint64_t> mask`
  - `std::vector<std::vector<int>> sp`
  - `Cmp cmp`
  - `int better(int i, int j) const`
  - `explicit LinearRmq(const std::vector<T>& v, Cmp cmp_ = Cmp`
  - `): a(v), mask(v.size()), cmp(cmp_)`
  - `int in_block(int l, int r) const`
  - `int argmin(int l, int r) const`

<a id="ref-data-structure-sequence-hpp"></a>

### data_structure/sequence.hpp

SEQ-01 暗黙 Treap / SEQ-02 反転・遅延伝播付き列 / SEQ-03 Splay Tree / SEQ-04 永続配列 / SEQ-05 永続スタック

```cpp
#include "data_structure/sequence.hpp"
```

- **ImplicitTreap**　`template <typename S, typename F, typename Op, typename Mapping, typename Composition> struct ImplicitTreap`
  - **Node**　`struct Node`
    - `S val, sum, rsum`
    - `F lz`
    - `std::uint64_t pri`
    - `int l = -1, r = -1, sz = 1`
    - `bool rev = false, has_lz = false`
  - `std::vector<Node> t`
  - `int root = -1`
  - `Op op`
  - `S e`
  - `Mapping mapping`
  - `Composition composition`
  - `F id`
  - `ImplicitTreap(Op op_, S e_, Mapping m_, Composition c_, F id_)`
  - `Node& at(int x)`
  - `int sz(int x) const`
  - `S sum(int x) const`
  - `S rsum(int x) const`
  - `int make(const S& x)`
  - `void update(int x)`
  - `void all_apply(int x, const F& f)`
  - `void toggle(int x)`
  - `void push(int x)`
  - `std::pair<int, int> split(int x, int k)`
  - `int merge(int a, int b)`
  - `int size() const`
  - `void insert(int i, const S& x)`
  - `void erase(int i)`
  - `template <typename G> void with_range(int l, int r, G g)`
  - `S prod(int l, int r)`
  - `void apply(int l, int r, const F& f)`
  - `void reverse(int l, int r)`
  - `S get(int i)`
  - `void set(int i, const S& x)`
  - `std::vector<S> to_vector()`
- `template <typename S, typename F, typename Op, typename Mapping, typename Composition> ImplicitTreap<S, F, Op, Mapping, Composition> make_treap(const std::vector<S>& v, Op op, S e, Mapping m, Composition c, F id)`
- **SplayMap**　`template <typename K = long long, typename V = long long> struct SplayMap`
  - **Node**　`struct Node`
    - `K key`
    - `V val`
    - `int l = -1, r = -1, p = -1`
  - `std::vector<Node> t`
  - `std::vector<int> free_ids`
  - `int root = -1, cnt = 0`
  - `Node& at(int x)`
  - `void rotate(int x)`
  - `void splay(int x)`
  - `int lower(const K& k)`
  - `std::size_t size() const`
  - `V* find(const K& k)`
  - `const K* lower_bound(const K& k)`
  - `void set(const K& k, const V& v)`
  - `bool erase(const K& k)`
- **PersistentArray**　`template <typename T = long long> struct PersistentArray`
  - **Node**　`struct Node`
    - `T val`
    - `int l, r`
  - `int n`
  - `std::vector<Node> t`
  - `std::vector<int> roots`
  - `explicit PersistentArray(const std::vector<T>& v)`
  - `int build(const std::vector<T>& v, int l, int r)`
  - `int versions() const`
  - `const T& get(int ver, int i) const`
  - `int set(int ver, int i, const T& v)`
- **PersistentStack**　`template <typename T = long long> struct PersistentStack`
  - **Node**　`struct Node`
    - `T val`
    - `int next, size`
  - `std::vector<Node> t`
  - `int push(int ver, const T& x)`
  - `int pop(int ver)`
  - `bool empty(int ver) const`
  - `int size(int ver) const`
  - `const T& top(int ver) const`
- **PersistentQueue**　`template <typename T = long long> struct PersistentQueue`
  - `std::vector<T> val`
  - `std::vector<int> depth`
  - `std::vector<std::vector<int>> up`
  - `int ancestor(int v, int k) const`
  - `int push(int vr, const T& x)`
  - `int pop(int vr)`
  - `int size(int vr) const`
  - `bool empty(int vr) const`
  - `const T& front(int vr) const`
- **DynamicBitset**　`struct DynamicBitset`
  - `std::size_t n = 0`
  - `std::vector<std::uint64_t> w`
  - `explicit DynamicBitset(std::size_t n_ = 0)`
  - `void trim()`
  - `std::size_t size() const`
  - `void resize(std::size_t m)`
  - `bool test(std::size_t i) const`
  - `void set(std::size_t i, bool v = true)`
  - `void reset(std::size_t i)`
  - `void flip(std::size_t i)`
  - `std::size_t count() const`
  - `bool any() const`
  - `std::size_t find_from(std::size_t i) const`
  - `std::size_t find_first() const`
  - `std::size_t find_next(std::size_t i) const`
  - 演算子　`&=` `|=` `^=` `~` `<<=` `>>=` `&` `|` `^` `<<` `>>` `==`
- **BinaryTrie**　`template <int B = 30> struct BinaryTrie`
  - **Node**　`struct Node`
    - `int cnt = 0`
  - `std::uint64_t lazy = 0`
  - `int size() const`
  - `void xor_all(std::uint64_t v)`
  - `void insert(std::uint64_t x, int k = 1)`
  - `int count(std::uint64_t x) const`
  - `void erase(std::uint64_t x, int k = 1)`
  - `int cnt(int v) const`
  - `std::uint64_t extreme(std::uint64_t v, int want) const`
  - `std::uint64_t min_xor(std::uint64_t v) const`
  - `std::uint64_t max_xor(std::uint64_t v) const`
  - `std::uint64_t kth(int k) const`
  - `int count_less(std::uint64_t y) const`
- **InsertionOrderedSet**　`template <typename K = long long> struct InsertionOrderedSet`
  - **Node**　`struct Node`
    - `K key`
    - `int prev, next`
  - `std::vector<Node> t`
  - `std::vector<int> free_ids`
  - `HashMap<K, int> where`
  - `int head = -1, tail = -1`
  - `std::size_t size() const`
  - `bool contains(K k) const`
  - `bool insert(K k)`
  - `bool erase(K k)`
  - `template <typename F> void for_each(F f) const`
  - `std::vector<K> to_vector() const`

<a id="ref-data-structure-wavelet-hpp"></a>

### data_structure/wavelet.hpp

MULTI-07 静的区間頻度 / MULTI-08 区間の異なる値の個数 / MULTI-09 簡潔ビットベクトル / MULTI-10 Wavelet Matrix

```cpp
#include "data_structure/wavelet.hpp"
```

- **RangeFrequency**　`template <typename T = long long> struct RangeFrequency`
  - `std::vector<std::pair<T, int>> a`
  - `explicit RangeFrequency(const std::vector<T>& v)`
  - `int count(int l, int r, const T& x) const`
- `template <typename T> std::vector<int> distinct_count(const std::vector<T>& v, const std::vector<std::pair<int, int>>& queries)`
- **BitVector**　`struct BitVector`
  - `int n = 0`
  - `std::vector<std::uint64_t> b`
  - `std::vector<int> r`
  - `explicit BitVector(int n_ = 0)`
  - `void set(int i)`
  - `void build()`
  - `bool access(int i) const`
  - `int rank1(int k) const`
  - `int rank0(int k) const`
  - `int ones() const`
  - `template <bool One> int select(int k) const`
  - `int select1(int k) const`
  - `int select0(int k) const`
- **WaveletMatrix**　`template <typename T = long long> struct WaveletMatrix`
  - `int n = 0, lg = 0`
  - `std::vector<T> vals`
  - `std::vector<BitVector> bv`
  - `std::vector<int> zeros`
  - `explicit WaveletMatrix(const std::vector<T>& v)`
  - `int id(const T& x) const`
  - `T access(int i) const`
  - `T kth_smallest(int l, int r, int k) const`
  - `T kth_largest(int l, int r, int k) const`
  - `int count_less_id(int l, int r, int c) const`
  - `int range_freq(int l, int r, const T& lo, const T& hi) const`
  - `std::optional<T> prev_value(int l, int r, const T& hi) const`
  - `std::optional<T> next_value(int l, int r, const T& lo) const`
- **WeightedWaveletMatrix**　`template <typename T = long long, typename W = long long> struct WeightedWaveletMatrix`
  - `int n = 0, lg = 0`
  - `std::vector<T> vals`
  - `std::vector<BitVector> bv`
  - `std::vector<int> zeros`
  - `std::vector<std::vector<W>> ps`
  - `template <typename U> WeightedWaveletMatrix(const std::vector<T>& v, const std::vector<U>& w)`
  - `int id(const T& x) const`
  - `const std::vector<W>& level(int h) const`
  - `std::pair<int, W> less_id(int l, int r, int c) const`
  - `W sum(int l, int r, const T& lo, const T& hi) const`
  - `int count(int l, int r, const T& lo, const T& hi) const`
  - `W kth_smallest_sum(int l, int r, int k) const`
- **DynamicWaveletMatrix**　`template <int B> struct DynamicWaveletMatrix`
  - `using U = std::uint64_t`
  - `std::vector<int> zeros = std::vector<int>(static_cast<std::size_t>(B), 0)`
  - `int n = 0`
  - `int size() const`
  - `wavelet_detail::DynamicBits& at(int h)`
  - `const wavelet_detail::DynamicBits& at(int h) const`
  - `int& zero(int h)`
  - `int zero(int h) const`
  - `void insert(int i, U x)`
  - `void erase(int i)`
  - `U access(int i) const`
  - `void set(int i, U x)`
  - `U kth_smallest(int l, int r, int k) const`
  - `int count_less(int l, int r, U c) const`
  - `int range_freq(int l, int r, U lo, U hi) const`
  - `int rank(int r, U x) const`

## 数学

<a id="ref-math-bigint-hpp"></a>

### math/bigint.hpp

INT-14 BigInt（符号付き多倍長整数）

```cpp
#include "math/bigint.hpp"
```

- **BigInt**　`struct BigInt`
  - `using u32 = std::uint32_t`
  - `using u64 = std::uint64_t`
  - `using i64 = std::int64_t`
  - `static u32 BASE = 1000000000u`
  - `static int DIGITS = 9`
  - `static std::size_t KARATSUBA_THRESHOLD = AMENTORIMARU_BIGINT_KARATSUBA`
  - `BigInt() = default`
  - `BigInt(long long v)`
  - `BigInt(int v)`
  - `explicit BigInt(const std::string& s)`
  - `explicit BigInt(const char* s)`
  - `bool is_zero() const`
  - `int sign() const`
  - `BigInt abs() const`
  - `std::string to_string() const`
  - 非メンバ　`int compare(const BigInt& a, const BigInt& b)`
  - 演算子　`<<` `>>` `==` `!=` `<` `>` `<=` `>=` `+` `-` `*` `/` `%` `+=` `-=` `*=` `/=` `%=`

<a id="ref-math-combinatorics-hpp"></a>

### math/combinatorics.hpp

MOD-03 逆元の一括計算 / MOD-04 階乗・逆階乗・二項係数 / MOD-05 順列数・重複組合せ・多項係数

```cpp
#include "math/combinatorics.hpp"
```

- `template <typename mint> std::vector<mint> batch_inverse(const std::vector<mint>& a)`
- **Factorials**　`template <typename mint = modint998244353> struct Factorials`
  - `std::vector<mint> f, fi`
  - `explicit Factorials(int N)`
  - `int max_n() const`
  - `mint fact(int n) const`
  - `mint inv_fact(int n) const`
  - `mint inv(int n) const`
  - `mint C(int n, int k) const`
  - `mint P(int n, int k) const`
  - `mint H(int n, int k) const`
  - `mint multinomial(const std::vector<int>& cnt) const`
- `template <typename mint = modint998244353> mint binom_large_n(long long n, long long k)`
- **Lucas**　`struct Lucas`
  - `int p`
  - `std::vector<std::vector<int>> c`
  - `explicit Lucas(int p_)`
  - `int operator()(long long n, long long k) const`
- `long long binom_table_mod(int n, int k, long long m = 998244353)`
- `template <typename mint = modint998244353> std::vector<mint> catalan(int n)`
- `template <typename mint = modint998244353> std::vector<mint> derangements(int n)`
- `template <typename mint = modint998244353> std::vector<std::vector<mint>> stirling1(int n, int k)`
- `template <typename mint = modint998244353> std::vector<std::vector<mint>> stirling2(int n, int k)`
- `template <typename mint = modint998244353> std::vector<mint> bell(int n)`
- `template <typename mint = modint998244353> std::vector<mint> partitions(int n)`
- `template <typename mint = modint998244353> mint power_sum(long long N, int k)`
- `template <typename T = long long, typename F> T inclusion_exclusion(int k, F f)`
- `template <typename T> T burnside(const std::vector<T>& fixed)`

<a id="ref-math-convolution-hpp"></a>

### math/convolution.hpp

CONV-01 NTT 畳み込み / CONV-02 整数畳み込み / CONV-03 任意 mod 畳み込み / CONV-04 実数 FFT

```cpp
#include "math/convolution.hpp"
```

- `std::vector<long long> convolution_ll(const std::vector<long long>& a, const std::vector<long long>& b)`
- 列挙　`enum class ConvRoute { empty, zero, naive, single, crt, unsupported }`
- `ConvRoute convolution_mod_route(std::size_t n, std::size_t m, long long mod)`
- `std::vector<long long> convolution_mod(const std::vector<long long>& a, const std::vector<long long>& b, long long m = 998244353)`
- `void fft(std::vector<std::complex<double>>& a, bool inverse)`
- `std::vector<double> convolution_double(const std::vector<double>& a, const std::vector<double>& b)`
- `template <typename T> std::vector<T> cyclic_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- **OnlineConvolution**　`template <typename mint = modint998244353> struct OnlineConvolution`
  - `std::vector<mint> a, b, c`
  - `mint push(mint x, mint y)`

<a id="ref-math-fps-hpp"></a>

### math/fps.hpp

FPS-01 多項式の四則演算と剰余 / FPS-02 微分・積分 / FPS-03 逆数 / FPS-04 log・exp / FPS-05 整数乗

```cpp
#include "math/fps.hpp"
```

- `template <typename T> std::vector<T> fps_inv(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> fps_log(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> fps_exp(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> poly_add(std::vector<T> a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> poly_sub(std::vector<T> a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> poly_mul(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::pair<std::vector<T>, std::vector<T>> poly_divmod(std::vector<T> a, std::vector<T> b)`
- `template <typename T> std::vector<T> poly_div(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> poly_mod(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> fps_derivative(const std::vector<T>& f)`
- `template <typename T> std::vector<T> fps_integral(const std::vector<T>& f)`
- `template <typename T> std::vector<T> fps_inv(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> fps_log(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> fps_exp(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> fps_pow(const std::vector<T>& f, std::uint64_t k, std::size_t n)`
- `template <typename T> std::vector<T> fps_sqrt(const std::vector<T>& f, std::size_t n, T s0)`
- `template <typename T> std::vector<T> fps_compose(const std::vector<T>& f, const std::vector<T>& g, std::size_t n)`
- `template <typename T> std::vector<T> fps_compositional_inverse(const std::vector<T>& f, std::size_t n)`
- `template <typename T> std::vector<T> taylor_shift(const std::vector<T>& f, T c)`
- `template <typename T> std::vector<T> multipoint_eval(const std::vector<T>& f, const std::vector<T>& xs)`
- `template <typename T> std::vector<T> interpolate(const std::vector<T>& xs, const std::vector<T>& ys)`
- `template <typename T> T lagrange_equally_spaced(const std::vector<T>& ys, T x)`
- `template <typename T> std::vector<std::vector<T>> finite_differences(const std::vector<T>& ys)`
- `template <typename T> T kitamasa(const std::vector<T>& c, const std::vector<T>& a, std::uint64_t n)`
- `template <typename T> T bostan_mori(std::vector<T> P, std::vector<T> Q, std::uint64_t n)`
- `template <typename T> std::vector<T> berlekamp_massey(const std::vector<T>& s)`

<a id="ref-math-fraction-hpp"></a>

### math/fraction.hpp

INT-13 有理数（分数）Fraction<T>

```cpp
#include "math/fraction.hpp"
```

- **Fraction**　`template <typename T = long long> struct Fraction`
  - `using value_type = T`
  - `T num = 0, den = 1`
  - `Fraction() = default`
  - `Fraction(T n)`
  - `Fraction(T n, T d)`
  - `void normalize()`
  - `static Fraction make(W n, W d)`
  - `static Fraction raw(T n, T d)`
  - `Fraction inv() const`
  - `int sign() const`
  - `T floor() const`
  - `T ceil() const`
  - `T round_half_up() const`
  - `template <typename F> F to() const`
  - `explicit operator double() const`
  - `explicit operator long double() const`
  - 非メンバ　`Fraction abs(const Fraction& a)`
  - 非メンバ　`Fraction pow(Fraction a, long long e)`
  - 非メンバ　`Fraction mediant(const Fraction& a, const Fraction& b)`
  - 非メンバ　`int compare(const Fraction& a, const Fraction& b)`
  - 非メンバ　`std::string to_string(const Fraction& a, bool omit_one = false)`
  - 演算子　`+` `-` `*` `/` `+=` `-=` `*=` `/=` `++` `--` `後置++` `後置--` `==` `!=` `<` `>` `<=` `>=` `<<` `>>`

<a id="ref-math-game-hpp"></a>

### math/game.hpp

GAME-01 Grundy 数 / GAME-02 有向グラフ上の勝敗と引き分け / GAME-03 Nim / GAME-04 Misère Nim

```cpp
#include "math/game.hpp"
```

- `std::vector<int> grundy(const std::vector<std::vector<int>>& moves)`
- `std::vector<int> solve_game(const std::vector<std::vector<int>>& moves)`
- `template <typename T> bool nim_first_wins(const std::vector<T>& piles)`
- `template <typename T> bool misere_nim_first_wins(const std::vector<T>& piles)`
- `template <typename T> T grundy_sum(const std::vector<T>& gs)`
- `std::pair<std::uint64_t, std::uint64_t> fibonacci(std::uint64_t k, std::uint64_t m = 998244353)`
- `template <typename T> T geometric_sum_with_one(T a, T r, std::uint64_t k, T one)`
- `template <typename T> T geometric_sum(T a, T r, std::uint64_t k)`
- `template <typename A, typename R, typename K, typename M, std::enable_if_t<std::is_integral_v<A>&& std::is_integral_v<R>&& std::is_integral_v<K>&& std::is_integral_v<M>, int>= 0> std::uint64_t geometric_sum(A a_, R r_, K k_, M m_)`
- **LinearFractional**　`template <typename T = long long> struct LinearFractional`
  - `T a, b, c, d`
  - `LinearFractional compose(const LinearFractional& g) const`
- `template <typename T> LinearFractional<T> compose_all(const std::vector<LinearFractional<T>>& fs)`
- `std::vector<long long> continued_fraction(long long p, long long q)`
- `std::vector<std::pair<long long, long long>> convergents(const std::vector<long long>& cf)`

<a id="ref-math-gf2-hpp"></a>

### math/gf2.hpp

MAT-08 GF(2) 行列 / MAT-09 xor 線形基底

```cpp
#include "math/gf2.hpp"
```

- **BitMatrix**　`struct BitMatrix`
  - `std::size_t n = 0, m = 0, w = 0`
  - `std::vector<std::vector<std::uint64_t>> a`
  - `BitMatrix(std::size_t n_, std::size_t m_)`
  - `bool get(std::size_t i, std::size_t j) const`
  - `void set(std::size_t i, std::size_t j, bool v)`
  - `void flip(std::size_t i, std::size_t j)`
  - `static std::vector<std::size_t> eliminate(std::vector<std::vector<std::uint64_t>>& rows, std::size_t cols)`
  - `std::size_t rank() const`
  - `std::optional<std::pair<std::vector<int>, std::vector<std::vector<int>>>> solve(const std::vector<int>& b) const`
- **XorBasis**　`template <int B = 64> struct XorBasis`
  - `using U = std::uint64_t`
  - `int r = 0`
  - `bool reduced = true`
  - `bool insert(U x)`
  - `bool contains(U x) const`
  - `U max_xor(U x = 0) const`
  - `U min_xor(U x) const`
  - `int size() const`
  - `U count() const`
  - `void reduce()`
  - `std::optional<U> kth(U k)`

<a id="ref-math-integer-hpp"></a>

### math/integer.hpp

INT-01 符号付き floor_div・ceil_div / INT-02 非負剰余 / INT-03 飽和加算・乗算 / INT-04 整数平方根

```cpp
#include "math/integer.hpp"
```

名前空間 `amentorimaru`

- `template <typename T> T floor_div(T a, T b)`
- `template <typename T> T ceil_div(T a, T b)`
- `template <typename T> T safe_mod(T a, T m)`
- 別名　`using u64 = unsigned long long`
- `u64 sat_add(u64 a, u64 b, u64 cap)`
- `u64 sat_mul(u64 a, u64 b, u64 cap)`
- `u64 iroot(u64 x, int k)`
- `u64 isqrt(u64 x)`
- `u64 pow_capped(u64 a, u64 k, u64 cap)`
- `std::tuple<long long, long long, long long> ext_gcd(long long a, long long b)`
- **Diophantine**　`struct Diophantine`
  - `long long x0, y0, dx, dy`
- `std::optional<Diophantine> linear_diophantine(long long a, long long b, long long c)`
- `std::optional<std::pair<long long, long long>> crt(const std::vector<long long>& r, const std::vector<long long>& m)`
- `long long floor_sum(long long n, long long m, long long a, long long b)`
- **QuotientRange**　`struct QuotientRange`
  - `long long l, r, q`
- `std::vector<QuotientRange> quotient_ranges(long long n)`
- `std::vector<int> to_base(u64 x, int base)`
- `u64 from_base(const std::vector<int>& d, int base)`
- 別名　`using Rational = Fraction<long long>`

名前空間 `amentorimaru::stern_brocot`

- 別名　`using Path = std::vector<std::pair<char, long long>>`
- `Path encode(long long p, long long q)`
- `std::pair<long long, long long> decode(const Path& path)`
- `std::optional<std::pair<long long, long long>> ancestor(long long k, long long p, long long q)`
- `std::pair<long long, long long> lca(long long a, long long b, long long c, long long d)`
- `std::tuple<long long, long long, long long, long long> range(long long p, long long q)`

<a id="ref-math-matrix-hpp"></a>

### math/matrix.hpp

MAT-01 固定長行列と 2×2・3×3 行列式 / MAT-02 動的行列と積 / MAT-03 行列累乗 / MAT-04 行列式 / MAT-05 逆行列

```cpp
#include "math/matrix.hpp"
```

- **FixedMatrix**　`template <typename T, std::size_t N> struct FixedMatrix`
  - `std::array<T, N>& operator[](std::size_t i)`
  - `const std::array<T, N>& operator[](std::size_t i) const`
  - `static FixedMatrix identity()`
  - `FixedMatrix pow(std::uint64_t k) const`
  - 演算子　`*`
- 別名　`template <std::size_t N, typename T = long long> using StaticMatrix = FixedMatrix<T, N>`
- `template <typename T> T det2(const T& a, const T& b, const T& c, const T& d)`
- `template <typename T> T det3(const FixedMatrix<T, 3>& m)`
- **Matrix**　`template <typename T = long long> struct Matrix`
  - `std::size_t n = 0, m = 0`
  - `std::vector<std::vector<T>> a`
  - `Matrix() = default`
  - `Matrix(std::size_t n_, std::size_t m_, T init = T())`
  - `explicit Matrix(const std::vector<std::vector<T>>& v)`
  - `std::size_t rows() const`
  - `std::size_t cols() const`
  - `std::vector<T>& operator[](std::size_t i)`
  - `const std::vector<T>& operator[](std::size_t i) const`
  - `static Matrix identity(std::size_t n)`
  - `std::vector<T> mul_vec(const std::vector<T>& v) const`
  - `Matrix pow(std::uint64_t k) const`
  - 演算子　`+` `-` `*`
- 別名　`template <std::uint32_t M = 998244353> using ModMatrix = Matrix<StaticModInt<M>>`
- `template <typename T> std::vector<std::size_t> gaussian_elimination(Matrix<T>& a)`
- `template <typename T> T determinant(Matrix<T> a)`
- `template <typename T> std::optional<Matrix<T>> inverse(const Matrix<T>& a)`
- `template <typename T> std::optional<std::pair<std::vector<T>, std::vector<std::vector<T>>>> solve_linear(const Matrix<T>& a, const std::vector<T>& b)`
- `template <typename T> std::size_t matrix_rank(Matrix<T> a)`
- `template <typename T> std::vector<std::vector<T>> kernel_basis(const Matrix<T>& a)`
- `template <typename T> std::vector<T> characteristic_polynomial(Matrix<T> a)`
- **SparseMatrix**　`template <typename T = long long> struct SparseMatrix`
  - `std::size_t n, m`
  - `std::vector<std::pair<std::size_t, std::pair<std::size_t, T>>> raw`
  - `std::vector<std::size_t> start`
  - `std::vector<std::pair<std::size_t, T>> ent`
  - `bool built = false`
  - `SparseMatrix(std::size_t n_, std::size_t m_)`
  - `void add(std::size_t i, std::size_t j, T v)`
  - `void build()`
  - `std::vector<T> mul(const std::vector<T>& v)`
- `template <typename T, typename Add, typename Mul> std::vector<std::vector<T>> semiring_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b, Add add, Mul mul, T zero)`
- `template <typename T> std::vector<std::vector<T>> min_plus_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b)`
- **Affine2D**　`template <typename T = long long> struct Affine2D`
  - `T a = T(1), b = T(), c = T(), d = T(), e = T(1), f = T()`
  - `static Affine2D translate(T dx, T dy)`
  - `static Affine2D scale(T sx, T sy)`
  - `static Affine2D rotate(T theta)`
  - `static Affine2D rotate90()`
  - `static Affine2D reflect_x()`
  - `Affine2D then(const Affine2D& g) const`
  - `std::pair<T, T> apply(T x, T y) const`

<a id="ref-math-modint-hpp"></a>

### math/modint.hpp

MOD-01 固定 modint / MOD-02 任意 modint

```cpp
#include "math/modint.hpp"
```

- **ModIntBase**　`template <typename Derived> struct ModIntBase`
  - `using u32 = std::uint32_t`
  - `using u64 = std::uint64_t`
  - `u32 v = 0`
  - `static Derived raw(u32 x)`
  - `u32 val() const`
  - `Derived& self()`
  - `const Derived& self() const`
  - `Derived pow(u64 k) const`
  - `Derived inv() const`
  - 演算子　`+=` `-=` `*=` `/=` `-` `+` `++` `--` `*` `/` `==` `!=` `<<` `>>`
- **StaticModInt**　`template <std::uint32_t M = 998244353> struct StaticModInt : ModIntBase<StaticModInt<M>>`
  - `static std::uint32_t mod()`
  - `StaticModInt() = default`
  - `StaticModInt(long long x)`
- **DynamicModInt**　`template <int ID> struct DynamicModInt : ModIntBase<DynamicModInt<ID>>`
  - `static std::uint32_t& mod_ref()`
  - `static std::uint32_t mod()`
  - `static void set_mod(long long m)`
  - `DynamicModInt() = default`
  - `DynamicModInt(long long x)`
- 別名　`using modint998244353 = StaticModInt<998244353>`
- 別名　`using modint1000000007 = StaticModInt<1000000007>`
- 別名　`using modint754974721 = StaticModInt<754974721>`
- 別名　`using modint167772161 = StaticModInt<167772161>`
- 別名　`using modint469762049 = StaticModInt<469762049>`
- 別名　`using modint924844033 = StaticModInt<924844033>`
- 別名　`using modint1012924417 = StaticModInt<1012924417>`
- 別名　`using modint1004535809 = StaticModInt<1004535809>`
- 別名　`using modint880803841 = StaticModInt<880803841>`
- 別名　`using modint943718401 = StaticModInt<943718401>`
- 別名　`using modint120586241 = StaticModInt<120586241>`
- 別名　`using modint1224736769 = StaticModInt<1224736769>`
- 別名　`using modint2013265921 = StaticModInt<2013265921>`
- 別名　`using modint1000000009 = StaticModInt<1000000009>`
- 別名　`using modint = DynamicModInt<-1>`

<a id="ref-math-ntt-hpp"></a>

### math/ntt.hpp

CONV-01 NTT 畳み込み（単一法）。3 素数の復元（convolution_ll・convolution_mod）や実数 FFT は convolution.hpp。

```cpp
#include "math/ntt.hpp"
```

- `bool ntt_result_length_ok(std::size_t n, std::size_t m)`
- `std::size_t ntt_length(std::size_t n, std::size_t m)`
- `template <typename mint> bool ntt_supports_mint(std::size_t L)`
- `template <typename mint> void ntt(std::vector<mint>& a, bool inverse)`
- `bool ntt_use_avx2(bool on)`
- `template <typename mint> std::vector<mint> convolution(std::vector<mint> a, std::vector<mint> b)`
- `template <std::uint32_t P = 998244353> bool convolution_ntt_supported(std::size_t n, std::size_t m)`
- `template <std::uint32_t P = 998244353> std::vector<long long> convolution_ntt(const std::vector<long long>& a, const std::vector<long long>& b)`

<a id="ref-math-ntt-avx2-hpp"></a>

### math/ntt_avx2.hpp

CONV-01 の内部処理：法 998244353 専用の AVX2 変換（ntt.hpp から include。単独では使わない）。

```cpp
#include "math/ntt_avx2.hpp"
```

名前空間 `amentorimaru::ntt_avx2`

- 別名　`using W = __m256i`
- 別名　`using U = std::uint32_t`
- 定数　`U P = 998244353`
- 定数　`U R1 = static_cast<U>((std::uint64_t(1)<<32)% P)`
- `U neg_inv_free()`
- 定数　`U PINV = neg_inv_free()`
- `U mulmod(U a, U b)`
- `U powmod(U a, std::uint64_t e)`
- `template <typename E> AM_AVX2 W load(const E* x)`
- `template <typename E> AM_AVX2 void put(E* x, W y)`
- `AM_AVX2 W all(U x)`
- `AM_AVX2 W high(W x)`
- `AM_AVX2 W plus(W x, W y)`
- `AM_AVX2 W minus(W x, W y)`
- `AM_AVX2 W add(W x, W y)`
- `AM_AVX2 W sub(W x, W y)`
- `AM_AVX2 W reduce(W a, W b)`
- `AM_AVX2 W mont(W x, W y)`
- `template <bool inv> AM_AVX2 void butterfly(W& x, W& y, W w)`
- `template <bool inv> AM_AVX2 const U* table(std::size_t n)`
- `template <bool inv, int h> AM_AVX2 void micro(W& u, W& v, const U* w)`
- `template <bool inv, typename E> AM_AVX2 void leaves(E* a, std::size_t n, const U* w)`
- `template <bool inv, typename E> AM_AVX2 void run(E* a, std::size_t n)`
- `template <typename E> AM_AVX2 void pointwise(E* a, const E* b, std::size_t n)`
- `bool cpu_has_avx2()`
- 定数　`bool compiled = true`
- 定数　`bool compiled = false`
- `bool cpu_has_avx2()`

<a id="ref-math-ntt-primes-hpp"></a>

### math/ntt_primes.hpp

CONV-01 NTT 用の法と原始根の定数表（C++17 の inline constexpr）。表の値は guide/ntt.md

```cpp
#include "math/ntt_primes.hpp"
```

- **NttPrimeInfo**　`struct NttPrimeInfo`
  - `std::uint32_t p, g`
  - `int k`
  - `std::uint32_t root`
- 定数　`int ntt_registered_count = 12`
- `int ntt_table_index(std::uint32_t P)`
- `int ntt_max_log(std::uint32_t P)`
- `bool ntt_supports(std::uint32_t P, std::size_t L)`
- **ntt_traits**　`template <std::uint32_t P> struct ntt_traits`
  - `static int index = ntt_table_index(P)`
  - `static bool known = index>= 0`
  - `static bool supports_length(std::size_t L)`

<a id="ref-math-numeric-hpp"></a>

### math/numeric.hpp

NUM-01 誤差付き比較 / NUM-02 Kahan 加算 / NUM-03 Simpson 積分 / NUM-04 Newton 法 / NUM-05 オンライン平均と分散

```cpp
#include "math/numeric.hpp"
```

- `bool approx_equal(double a, double b, double abs_eps = 1e-9, double rel_eps = 1e-9)`
- `int sign(double x, double eps = 1e-9)`
- **KahanSum**　`struct KahanSum`
  - `double sum = 0, comp = 0`
  - `void add(double x)`
  - `double value() const`
- `double kahan_sum(const std::vector<double>& v)`
- `template <typename F> double simpson(F f, double a, double b, int n)`
- `template <typename F, typename D> std::optional<double> newton(F f, D df, double x0, int iter = 100, double tol = 1e-12)`
- **RunningStats**　`struct RunningStats`
  - `long long n = 0`
  - `double mu = 0, m2 = 0`
  - `void add(double x)`
  - `long long count() const`
  - `double mean() const`
  - `double variance() const`
  - `double sample_variance() const`
- `std::pair<double, double> linear_regression(const std::vector<double>& xs, const std::vector<double>& ys)`
- `std::vector<double> least_squares(std::vector<std::vector<double>> A, std::vector<double> y)`
- `std::vector<double> convolve_distribution(const std::vector<double>& p, const std::vector<double>& q)`

<a id="ref-math-prime-hpp"></a>

### math/prime.hpp

PRIME-01 素数列挙 / PRIME-02 最小素因数表 / PRIME-03 区間篩 / PRIME-04 試し割り / PRIME-05 約数列挙

```cpp
#include "math/prime.hpp"
```

- `std::vector<int> primes_up_to(int n)`
- **LinearSieve**　`struct LinearSieve`
  - `int n`
  - `std::vector<int> spf, primes, phi, mu`
  - `explicit LinearSieve(int n_)`
  - `std::vector<std::pair<int, int>> factorize(int x) const`
- `std::vector<long long> segment_sieve(long long L, long long R)`
- `std::vector<std::pair<u64, int>> factorize(u64 x)`
- `std::vector<u64> divisors(u64 x)`
- `std::pair<std::vector<int>, std::vector<long long>> divisor_tables(int n)`
- **PrimeCounter**　`struct PrimeCounter`
  - `std::vector<int> pi`
  - `explicit PrimeCounter(int n)`
  - `int operator()(int x) const`
- `long long prime_pi(long long n)`
- `template <typename T = long long, typename F> T multiplicative_sum(int n, F f)`
- `long long coprime_count(u64 x, long long N)`

<a id="ref-math-set-function-hpp"></a>

### math/set_function.hpp

CONV-07 部分集合・上位集合ゼータ変換と逆変換 / CONV-08 AND・OR 畳み込み / CONV-09 XOR 畳み込み

```cpp
#include "math/set_function.hpp"
```

- `template <typename T> std::vector<T> subset_zeta(std::vector<T> a)`
- `template <typename T> std::vector<T> subset_mobius(std::vector<T> a)`
- `template <typename T> std::vector<T> superset_zeta(std::vector<T> a)`
- `template <typename T> std::vector<T> superset_mobius(std::vector<T> a)`
- `template <typename T> std::vector<T> or_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> and_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> walsh_hadamard(std::vector<T> a, bool inverse)`
- `template <typename T> std::vector<T> xor_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> subset_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> divisor_zeta(std::vector<T> a)`
- `template <typename T> std::vector<T> divisor_mobius(std::vector<T> a)`
- `template <typename T> std::vector<T> multiple_zeta(std::vector<T> a)`
- `template <typename T> std::vector<T> multiple_mobius(std::vector<T> a)`
- `template <typename T> std::vector<T> gcd_convolution(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T> std::vector<T> lcm_convolution(const std::vector<T>& a, const std::vector<T>& b)`

## グラフ

<a id="ref-graph-connectivity-hpp"></a>

### graph/connectivity.hpp

CONN-01 強連結成分分解と縮約 DAG / CONN-02 Lowlink・橋・関節点 / CONN-03 二辺連結成分分解

```cpp
#include "graph/connectivity.hpp"
```

- **SccResult**　`template <typename T = long long> struct SccResult`
  - `int count = 0`
  - `std::vector<int> id`
  - `std::vector<std::vector<int>> groups`
  - `Graph<T> dag`
- `template <typename T> SccResult<T> scc(const Graph<T>& g)`
- **LowLink**　`struct LowLink`
  - `std::vector<int> ord, low, bridges, articulation`
  - `std::vector<int> parent_edge`
  - `std::vector<int> order`
- `template <typename T> LowLink lowlink(const Graph<T>& g)`
- **TwoEdgeCC**　`struct TwoEdgeCC`
  - `int count = 0`
  - `std::vector<int> id`
  - `std::vector<std::vector<int>> groups`
  - `Graph<int> tree`
- `template <typename T> TwoEdgeCC two_edge_connected_components(const Graph<T>& g)`
- **BiconnectedComponents**　`struct BiconnectedComponents`
  - `std::vector<std::vector<int>> blocks, block_vertices`
  - `Graph<int> block_cut_tree`
- `template <typename T> BiconnectedComponents biconnected_components(const Graph<T>& g)`
- `template <typename T> std::vector<int> dominator_tree(const Graph<T>& g, int root)`
- **TwoSat**　`struct TwoSat`
  - `int n`
  - `Graph<int> g`
  - `std::vector<bool> ans`
  - `explicit TwoSat(int n_)`
  - `int lit(int i, bool f) const`
  - `void add_clause(int i, bool f, int j, bool h)`
  - `void add_unit(int i, bool f)`
  - `bool satisfiable()`
  - `const std::vector<bool>& answer() const`
- **FunctionalGraph**　`struct FunctionalGraph`
  - `std::vector<int> to, cycle_id, entry, depth, pos`
  - `std::vector<std::vector<int>> cycles`
  - `std::vector<int> tin, tout`
  - `std::vector<std::vector<int>> up`
  - `explicit FunctionalGraph(const std::vector<int>& to_)`
  - `int size() const`
  - `long long distance(int u, int v) const`
  - `int jump(int v, long long k)`
- **Namori**　`struct Namori`
  - `std::vector<int> cycle, cycle_edges, root, parent`
  - `std::vector<char> on_cycle`
- `template <typename T> Namori namori(const Graph<T>& g)`
- **Cactus**　`struct Cactus`
  - `std::vector<int> bridges`
  - `std::vector<std::vector<int>> cycles, cycle_vertices`
- `template <typename T> Cactus cactus(const Graph<T>& g)`

<a id="ref-graph-dsu-hpp"></a>

### graph/dsu.hpp

UF-01 DSU と成分数

```cpp
#include "graph/dsu.hpp"
```

- **DSU**　`struct DSU`
  - `explicit DSU(int n = 0)`
  - `int merge(int a, int b)`
  - `bool same(int a, int b)`
  - `int leader(int v)`
  - `int size(int v)`
  - `int count() const`
  - `std::vector<std::vector<int>> groups()`

<a id="ref-graph-dsu-extra-hpp"></a>

### graph/dsu_extra.hpp

UF-04 部分永続 DSU / UF-05 永続 DSU / UF-06 区間並列 Union-Find / UF-07 Union-Find 木

```cpp
#include "graph/dsu_extra.hpp"
```

- **PartiallyPersistentDSU**　`struct PartiallyPersistentDSU`
  - `int t = 0`
  - `std::vector<int> par, link_time`
  - `std::vector<std::vector<std::pair<int, int>>> sizes`
  - `explicit PartiallyPersistentDSU(int n)`
  - `int now() const`
  - `int leader(int v, int time) const`
  - `int leader(int v) const`
  - `bool same(int a, int b, int time) const`
  - `int size(int v, int time) const`
  - `int merge(int a, int b)`
- **PersistentDSU**　`struct PersistentDSU`
  - **Node**　`struct Node`
    - `int l, r, val`
  - `int n, sz = 1`
  - `std::vector<Node> pool`
  - `std::vector<int> roots`
  - `explicit PersistentDSU(int n_)`
  - `int build(int l, int r)`
  - `int get(int root, int i) const`
  - `int set(int root, int i, int v)`
  - `int versions() const`
  - `int leader(int ver, int v) const`
  - `bool same(int ver, int a, int b) const`
  - `int size(int ver, int v) const`
  - `int merge(int ver, int a, int b)`
- **RangeParallelDSU**　`struct RangeParallelDSU`
  - `int n`
  - `std::vector<DSU> lv`
  - `explicit RangeParallelDSU(int n_)`
  - `template <typename F> void merge_level(int k, int a, int b, F& f)`
  - `template <typename F> void merge(int a, int b, int len, F f)`
  - `void merge(int a, int b, int len)`
  - `int leader(int v)`
  - `bool same(int a, int b)`
  - `int size(int v)`
  - `int count() const`
- **UnionFindTree**　`struct UnionFindTree`
  - `int n`
  - `std::vector<int> parent, time, depth`
  - `std::vector<std::vector<int>> up`
  - `UnionFindTree(int n_, const std::vector<std::pair<int, int>>& edges)`
  - `int first_time(int u, int v) const`
- `template <typename F> void offline_dynamic_connectivity(int n, const std::vector<std::tuple<int, int, int>>& ops, F on_query)`

<a id="ref-graph-flow-hpp"></a>

### graph/flow.hpp

FLOW-01 最大流と最小カット / FLOW-02 最小費用流と slope / FLOW-03 上下限制約付きフロー

```cpp
#include "graph/flow.hpp"
```

- **MaxFlow**　`template <typename Cap = long long> struct MaxFlow`
  - **E**　`struct E`
    - `int to, rev`
    - `Cap cap`
  - **EdgeInfo**　`struct EdgeInfo`
    - `int from, to`
    - `Cap cap, flow`
  - `int n`
  - `std::vector<std::vector<E>> g`
  - `std::vector<std::pair<int, int>> pos`
  - `std::vector<int> level, iter`
  - `explicit MaxFlow(int n_ = 0)`
  - `int add_edge(int from, int to, Cap cap)`
  - `EdgeInfo get_edge(int i) const`
  - `std::vector<EdgeInfo> edges() const`
  - `void change_edge(int i, Cap cap, Cap flow)`
  - `bool bfs(int s, int t)`
  - `Cap dfs(int v, int s, Cap up)`
  - `Cap flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`
  - `std::vector<bool> min_cut(int s) const`
- **MinCostFlow**　`template <typename Cap = long long, typename Cost = long long> struct MinCostFlow`
  - **E**　`struct E`
    - `int to, rev`
    - `Cap cap`
    - `Cost cost`
  - **EdgeInfo**　`struct EdgeInfo`
    - `int from, to`
    - `Cap cap, flow`
    - `Cost cost`
  - `int n`
  - `std::vector<std::vector<E>> g`
  - `std::vector<std::pair<int, int>> pos`
  - `bool negative = false`
  - `explicit MinCostFlow(int n_ = 0)`
  - `int add_edge(int from, int to, Cap cap, Cost cost)`
  - `EdgeInfo get_edge(int i) const`
  - `std::vector<EdgeInfo> edges() const`
  - `std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`
  - `std::pair<Cap, Cost> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max())`
  - `std::optional<Cost> exact(int s, int t, Cap f)`
- **BoundedFlow**　`template <typename Cap = long long> struct BoundedFlow`
  - `int n`
  - `std::vector<std::tuple<int, int, Cap, Cap>> es`
  - `std::vector<Cap> flows`
  - `explicit BoundedFlow(int n_)`
  - `int add_edge(int u, int v, Cap lo, Cap hi)`
  - `Cap flow_of(int i) const`
  - `std::optional<Cap> run(int s, int t)`
  - `bool circulation()`
  - `std::optional<Cap> max_flow(int s, int t)`
- **ProjectSelection**　`struct ProjectSelection`
  - `int n`
  - `long long base = 0`
  - `std::vector<std::tuple<int, int, long long>> es`
  - `explicit ProjectSelection(int n_)`
  - `void add_linear(int i, long long a)`
  - `void add_unary(int i, long long c0, long long c1)`
  - `void add_if(int i, int a, int j, int b, long long c)`
  - `void add_pair(int i, int j, long long c00, long long c01, long long c10, long long c11)`
  - `std::pair<long long, std::vector<int>> solve() const`
- `template <typename T> std::pair<T, std::vector<int>> stoer_wagner(std::vector<std::vector<T>> w)`
- **GomoryHuTree**　`template <typename Cap = long long> struct GomoryHuTree`
  - `int n`
  - `std::vector<int> parent`
  - `std::vector<Cap> weight`
  - `GomoryHuTree(int n_, const std::vector<std::tuple<int, int, Cap>>& edges)`
  - `Cap min_cut(int u, int v) const`

<a id="ref-graph-graph-hpp"></a>

### graph/graph.hpp

GRAPH-01 辺番号付き隣接リスト / GRAPH-03 逆グラフ / GRAPH-04 反復 DFS と行き帰り順

```cpp
#include "graph/graph.hpp"
```

- **Edge**　`template <typename T = long long> struct Edge`
  - `int from, to`
  - `T cost`
  - `int id`
- **Graph**　`template <typename T = long long> struct Graph`
  - `using cost_type = T`
  - `std::vector<std::vector<Edge<T>>> adj`
  - `std::vector<Edge<T>> edges`
  - `explicit Graph(int n = 0)`
  - `int size() const`
  - `int edge_count() const`
  - `const std::vector<Edge<T>>& operator[](int v) const`
  - `int add_edge(int u, int v, T cost = 1)`
  - `int add_undirected_edge(int u, int v, T cost = 1)`
  - `void read(int m, bool directed, bool weighted, bool one_indexed = true, std::istream& is = std::cin)`
- `template <typename T> Graph<T> reversed(const Graph<T>& g)`
- **DfsOrder**　`struct DfsOrder`
  - `std::vector<int> pre, post, parent`
- `template <typename T> DfsOrder dfs_order(const Graph<T>& g, int root = -1)`
- **Components**　`struct Components`
  - `int count = 0`
  - `std::vector<int> id`
- `template <typename T> Components connected_components(const Graph<T>& g)`
- **Bipartite**　`struct Bipartite`
  - `bool ok = true`
  - `std::vector<int> color`
  - `std::vector<int> odd_cycle`
- `template <typename T> Bipartite bipartite(const Graph<T>& g)`
- `template <typename T> std::optional<std::vector<int>> topological_sort(const Graph<T>& g, bool lexicographic = false)`

<a id="ref-graph-graph-extra-hpp"></a>

### graph/graph_extra.hpp

GRAPH-02 CSR / GRAPH-09 有向閉路復元 / GRAPH-10 無向閉路復元 / GRAPH-11 Euler 路

```cpp
#include "graph/graph_extra.hpp"
```

- **CSR**　`template <typename E> struct CSR`
  - `std::vector<int> start`
  - `std::vector<E> elist`
  - **Range**　`struct Range`
    - `const E* b`
    - `const E* e`
    - `const E* begin() const`
    - `const E* end() const`
    - `std::size_t size() const`
  - `CSR(int n, const std::vector<std::pair<int, E>>& edges)`
  - `int size() const`
  - `Range operator[](int v) const`
- `template <typename T> std::optional<std::vector<int>> directed_cycle(const Graph<T>& g)`
- `template <typename T> std::optional<std::vector<int>> undirected_cycle(const Graph<T>& g)`
- `template <typename T> std::optional<Path> euler_path(const Graph<T>& g, bool directed, int start = -1)`
- `template <typename T> std::vector<bool> dag_reachability(const Graph<T>& g, const std::vector<std::pair<int, int>>& queries)`
- **RangeEdgeGraph**　`template <typename T = long long> struct RangeEdgeGraph`
  - `int n, sz`
  - `Graph<T> g`
  - `explicit RangeEdgeGraph(int n_)`
  - `int node_out(int k) const`
  - `int node_in(int k) const`
  - `int add_edge(int u, int v, T c)`
  - `void add_range_edge(int l1, int r1, int l2, int r2, T c)`
- **ComplementComponents**　`struct ComplementComponents`
  - `int count = 0`
  - `std::vector<int> id`
- `template <typename T> ComplementComponents complement_components(const Graph<T>& g)`

<a id="ref-graph-graph-search-hpp"></a>

### graph/graph_search.hpp

MST-08 最小頂点被覆の小サイズ探索 / MST-09 最大独立集合 / MST-10 最大クリーク / MST-11 極大クリーク列挙

```cpp
#include "graph/graph_search.hpp"
```

- `template <typename T> std::optional<std::vector<int>> vertex_cover_at_most(const Graph<T>& g, int k)`
- `template <typename T> std::vector<int> maximum_independent_set(const Graph<T>& g)`
- `template <typename T> std::vector<int> maximum_clique(const Graph<T>& g)`
- `template <typename T, typename F> void maximal_cliques(const Graph<T>& g, F f)`
- `template <typename T> int chromatic_number(const Graph<T>& g)`
- `template <typename T, typename F> void for_each_triangle(const Graph<T>& g, F f)`
- `template <typename T> std::optional<std::array<int, 4>> four_cycle(const Graph<T>& g)`

<a id="ref-graph-matching-hpp"></a>

### graph/matching.hpp

FLOW-08 二部最大マッチング / FLOW-09 二部グラフの最小頂点被覆 / FLOW-10 一般グラフ最大マッチング

```cpp
#include "graph/matching.hpp"
```

- **BipartiteMatching**　`struct BipartiteMatching`
  - `int L, R`
  - `std::vector<std::vector<int>> g`
  - `std::vector<int> match_l, match_r, dist`
  - `BipartiteMatching(int l, int r)`
  - `void add_edge(int l, int r)`
  - `bool bfs()`
  - `bool dfs(int l, std::vector<std::size_t>& it)`
  - `int solve()`
  - `std::vector<std::pair<int, int>> pairs() const`
  - `std::pair<std::vector<int>, std::vector<int>> min_vertex_cover() const`
- `std::vector<int> general_matching(int n, const std::vector<std::pair<int, int>>& edges)`
- **WeightedMatching**　`struct WeightedMatching`
  - **E**　`struct E`
    - `int u, v`
    - `long long w`
  - `int n, nx = 0`
  - `std::vector<std::vector<E>> g`
  - `std::vector<long long> lab`
  - `std::vector<int> match, slack, st, pa, S, vis`
  - `std::vector<std::vector<int>> flower_from, flower`
  - `std::deque<int> q`
  - `int vis_t = 0`
  - `explicit WeightedMatching(int n_)`
  - `void add_edge(int u, int v, long long w)`
  - `E& ge(int u, int v)`
  - `long long dist(const E& e) const`
  - `int& at(std::vector<int>& a, int i)`
  - `void update_slack(int u, int x)`
  - `void set_slack(int x)`
  - `void q_push(int x)`
  - `void set_st(int x, int b)`
  - `int get_pr(int b, int xr)`
  - `void set_match(int u, int v)`
  - `void augment(int u, int v)`
  - `int get_lca(int u, int v)`
  - `void add_blossom(int u, int lca, int v)`
  - `void expand_blossom(int b)`
  - `bool on_found_edge(const E& e)`
  - `bool matching()`
  - `std::pair<long long, std::vector<int>> solve()`
- `template <typename T> std::pair<T, std::vector<int>> hungarian(const std::vector<std::vector<T>>& a)`
- `std::vector<int> stable_matching(const std::vector<std::vector<int>>& pa, const std::vector<std::vector<int>>& pb)`
- `template <typename T> std::vector<std::vector<int>> dag_path_cover(const Graph<T>& g)`
- `std::vector<int> bipartite_edge_coloring(int L, int R, const std::vector<std::pair<int, int>>& edges)`

<a id="ref-graph-mst-hpp"></a>

### graph/mst.hpp

MST-01 Kruskal 法

```cpp
#include "graph/mst.hpp"
```

- **SpanningForest**　`template <typename T = long long> struct SpanningForest`
  - `T cost = 0`
  - `std::vector<int> edges`
- `template <typename T> SpanningForest<T> kruskal(int n, const std::vector<Edge<T>>& edges)`

<a id="ref-graph-mst-extra-hpp"></a>

### graph/mst_extra.hpp

MST-02 Prim 法 / MST-03 Borůvka 法 / MST-04 Manhattan MST / MST-05 有向最小全域木

```cpp
#include "graph/mst_extra.hpp"
```

- **PrimResult**　`template <typename T = long long> struct PrimResult`
  - `std::vector<int> parent`
- `template <typename T> PrimResult<T> prim(const std::vector<std::vector<T>>& w)`
- `template <typename T> SpanningForest<T> boruvka(int n, const std::vector<Edge<T>>& edges)`
- `template <typename T> std::pair<T, std::vector<std::pair<int, int>>> manhattan_mst(const std::vector<T>& xs, const std::vector<T>& ys)`
- **DirectedMst**　`template <typename T = long long> struct DirectedMst`
  - `std::vector<int> parent, parent_edge`
- `template <typename T> std::optional<DirectedMst<T>> directed_mst(int n, const std::vector<Edge<T>>& edges, int root)`
- `long long count_spanning_trees(int n, const std::vector<std::pair<int, int>>& edges, long long mod = 998244353)`
- `long long count_arborescences(int n, const std::vector<std::pair<int, int>>& edges, int root, long long mod = 998244353)`
- `template <typename T> T steiner_tree(const Graph<T>& g, const std::vector<int>& terminals)`

<a id="ref-graph-rollback-dsu-hpp"></a>

### graph/rollback_dsu.hpp

UF-03 復元可能 DSU（経路圧縮なし、サイズ併合）

```cpp
#include "graph/rollback_dsu.hpp"
```

- **RollbackDSU**　`struct RollbackDSU`
  - `explicit RollbackDSU(int n = 0)`
  - `int leader(int v) const`
  - `bool same(int a, int b) const`
  - `int size(int v) const`
  - `int count() const`
  - `bool merge(int a, int b)`
  - `void undo()`
  - `int snapshot() const`
  - `void rollback(int t)`

<a id="ref-graph-shortest-path-hpp"></a>

### graph/shortest_path.hpp

PATH-01 BFS / PATH-02 多始点 BFS / PATH-03 0-1 BFS / PATH-04 Dijkstra / PATH-05 経路と辺列の復元

```cpp
#include "graph/shortest_path.hpp"
```

- **Path**　`struct Path`
  - `std::vector<int> vertices, edges`
- **ShortestPath**　`template <typename T = long long> struct ShortestPath`
  - `std::vector<T> dist`
  - `std::vector<int> prev_vertex, prev_edge`
  - `explicit ShortestPath(int n = 0)`
  - `bool reachable(int v) const`
  - `std::optional<Path> path(int t) const`
- `template <typename T, typename S> ShortestPath<T> bfs(const Graph<T>& g, const S& sources)`
- `template <typename T, typename S> ShortestPath<T> zero_one_bfs(const Graph<T>& g, const S& sources)`
- `template <typename T, typename S> ShortestPath<T> dijkstra(const Graph<T>& g, const S& sources)`
- **BellmanFord**　`template <typename T = long long> struct BellmanFord`
  - `enum State { UNREACHABLE, FINITE, NEG_INF }`
  - `std::vector<T> dist`
  - `std::vector<int> state`
- `template <typename T> BellmanFord<T> bellman_ford(const Graph<T>& g, int s)`
- `template <typename T> bool floyd_warshall(std::vector<std::vector<T>>& d)`

<a id="ref-graph-shortest-path-extra-hpp"></a>

### graph/shortest_path_extra.hpp

PATH-08 DAG 最短路・最長路 / PATH-09 Dial 法 / PATH-10 Radix Heap / PATH-11 Johnson 法

```cpp
#include "graph/shortest_path_extra.hpp"
```

- **DagPath**　`template <typename T = long long> struct DagPath`
  - `std::vector<T> dist`
  - `std::vector<char> reached`
  - `std::vector<int> prev_edge`
- `template <typename T, typename S> DagPath<T> dag_path(const Graph<T>& g, const S& sources, bool longest = false)`
- `template <typename T, typename S> ShortestPath<T> dial(const Graph<T>& g, const S& sources, int max_cost)`
- **RadixHeap**　`template <typename V> struct RadixHeap`
  - `std::array<std::vector<std::pair<std::uint64_t, V>>, 65> b`
  - `std::uint64_t last = 0`
  - `std::size_t sz = 0`
  - `static int bucket(std::uint64_t x)`
  - `std::size_t size() const`
  - `bool empty() const`
  - `void push(std::uint64_t key, V val)`
  - `void pull()`
  - `std::uint64_t top_key()`
  - `std::pair<std::uint64_t, V> pop()`
- `template <typename T> std::optional<std::vector<std::vector<T>>> johnson(const Graph<T>& g)`
- `template <typename T = long long, typename Goal, typename Nb, typename H> T astar(int n, int s, Goal is_goal, Nb neighbors, H h)`
- `template <typename T, typename H> T astar(const Graph<T>& g, int s, int t, H h)`
- `template <typename T> std::vector<T> k_shortest_walks(const Graph<T>& g, int s, int t, int k)`
- `template <typename T> std::optional<T> shortest_cycle(const Graph<T>& g)`
- `template <typename T> std::optional<T> shortest_cycle_undirected(const Graph<T>& g)`

<a id="ref-graph-weighted-dsu-hpp"></a>

### graph/weighted_dsu.hpp

UF-02 重み付き DSU（ポテンシャル付き Union-Find）

```cpp
#include "graph/weighted_dsu.hpp"
```

- **WeightedDSU**　`template <typename T = long long> struct WeightedDSU`
  - `explicit WeightedDSU(int n = 0)`
  - `int leader(int v)`
  - `T weight(int v)`
  - `bool same(int a, int b)`
  - `int size(int v)`
  - `int count() const`
  - `std::optional<T> diff(int a, int b)`
  - `bool merge(int a, int b, T w)`

## 木

<a id="ref-tree-euler-tour-tree-hpp"></a>

### tree/euler_tour_tree.hpp

ADV-07 Euler Tour Tree

```cpp
#include "tree/euler_tour_tree.hpp"
```

- **EulerTourTree**　`template <typename T = long long> struct EulerTourTree`
  - **Node**　`struct Node`
    - `int l = -1, r = -1, p = -1, sz = 1, cnt = 0`
    - `std::uint64_t pri = 0`
  - `int n`
  - `std::vector<Node> t`
  - `std::vector<int> free_ids`
  - `HashMap<std::uint64_t, int> arc`
  - `explicit EulerTourTree(int n_)`
  - `explicit EulerTourTree(const std::vector<T>& v)`
  - `Node& at(int x)`
  - `int sz(int x)`
  - `void update(int x)`
  - `int merge(int a, int b)`
  - `std::pair<int, int> split(int x, int k)`
  - `int root_of(int x)`
  - `int index(int x)`
  - `int reroot(int v)`
  - `int new_node()`
  - `std::uint64_t key(int u, int v) const`
  - `bool connected(int u, int v)`
  - `void link(int u, int v)`
  - `void cut(int u, int v)`
  - `int component_size(int v)`
  - `T component_sum(int v)`
  - `T get(int v)`
  - `void set(int v, T x)`
  - `void add(int v, T x)`
  - `T subtree_sum(int v, int p)`

<a id="ref-tree-hld-hpp"></a>

### tree/hld.hpp

ADV-01 Heavy-Light Decomposition / ADV-02 向き付きパス集約 / ADV-03 補助木（Virtual Tree）

```cpp
#include "tree/hld.hpp"
```

- **HLD**　`struct HLD`
  - **Segment**　`struct Segment`
    - `int l, r`
    - `bool reversed`
  - `int n = 0`
  - `std::vector<int> parent, depth, size, heavy, head, in, out, order`
  - `template <typename T> explicit HLD(const Graph<T>& g, int root = 0)`
  - `int lca(int u, int v) const`
  - `int distance(int u, int v) const`
  - `int la(int v, int k) const`
  - `int jump(int u, int v, int k) const`
  - `std::pair<int, int> subtree(int v) const`
  - `std::vector<Segment> path(int u, int v, bool edge = false) const`
- `template <typename S, typename Op, typename Fwd, typename Rev> S path_fold(const HLD& h, int u, int v, S e, Op op, Fwd fwd, Rev rev, bool edge = false)`
- **VirtualTree**　`struct VirtualTree`
  - `std::vector<int> vertices, parent, weight`
- `VirtualTree virtual_tree(const HLD& h, std::vector<int> vs)`

<a id="ref-tree-link-cut-tree-hpp"></a>

### tree/link_cut_tree.hpp

ADV-06 Link-Cut Tree

```cpp
#include "tree/link_cut_tree.hpp"
```

- **LinkCutTree**　`template <typename S, typename Op> struct LinkCutTree`
  - **Node**　`struct Node`
    - `int l = -1, r = -1, p = -1`
    - `bool rev = false`
    - `S val, sum, rsum`
  - `std::vector<Node> t`
  - `Op op`
  - `S e`
  - `LinkCutTree(int n, Op op_, S e_)`
  - `LinkCutTree(const std::vector<S>& v, Op op_, S e_)`
  - `Node& at(int x)`
  - `bool is_root(int x)`
  - `void update(int x)`
  - `void toggle(int x)`
  - `void push(int x)`
  - `void rotate(int x)`
  - `void splay(int x)`
  - `int expose(int x)`
  - `int size() const`
  - `void evert(int v)`
  - `int root(int v)`
  - `bool connected(int u, int v)`
  - `void link(int u, int v)`
  - `void cut(int u, int v)`
  - `int parent(int v)`
  - `int lca(int u, int v)`
  - `S prod(int u, int v)`
  - `void set(int v, S x)`
  - `S get(int v) const`

<a id="ref-tree-static-top-tree-hpp"></a>

### tree/static_top_tree.hpp

ADV-08 Static Top Tree

```cpp
#include "tree/static_top_tree.hpp"
```

- **StaticTopTree**　`template <typename Path, typename Point, typename Vertex, typename AddVertex, typename Compress, typename Rake, typename AddEdge> struct StaticTopTree`
  - `enum Type { VERTEX, ADD_VERTEX, COMPRESS, RAKE, ADD_EDGE }`
  - **Node**　`struct Node`
    - `Type type`
    - `int l, r, p, v`
  - `HLD h`
  - `Vertex vertex`
  - `AddVertex add_vertex`
  - `Compress compress`
  - `Rake rake`
  - `AddEdge add_edge`
  - `std::vector<Node> nodes`
  - `std::vector<Path> path`
  - `std::vector<Point> point`
  - `std::vector<int> leaf`
  - `std::vector<std::vector<int>> light`
  - `int root_node = -1`
  - `template <typename T> StaticTopTree(const Graph<T>& g, int root, Vertex vertex_, AddVertex add_vertex_, Compress compress_, Rake rake_, AddEdge add_edge_)`
  - `int make(Type type, int l, int r, int v)`
  - `int merge(const std::vector<int>& ids, const std::vector<int>& w, std::size_t lo, std::size_t hi, Type type)`
  - `int build_path(int top)`
  - `void calc(int id)`
  - `void update(int v)`
  - `const Path& all() const`
- `template <typename Path, typename Point, typename T, typename Vertex, typename AddVertex, typename Compress, typename Rake, typename AddEdge> StaticTopTree<Path, Point, Vertex, AddVertex, Compress, Rake, AddEdge> make_static_top_tree(const Graph<T>& g, int root, Vertex vertex, AddVertex add_vertex, Compress compress, Rake rake, AddEdge add_edge)`

<a id="ref-tree-tree-hpp"></a>

### tree/tree.hpp

TREE-01 根付き木と部分木サイズ / TREE-02 木の直径と中心 / TREE-03 Euler Tour / TREE-04 ダブリング LCA

```cpp
#include "tree/tree.hpp"
```

- **RootedTree**　`template <typename T = long long> struct RootedTree`
  - `int n = 0, root = 0, LOG = 1`
  - `std::vector<int> parent, parent_edge, depth, size, order, in, out`
  - `std::vector<T> dist`
  - `std::vector<std::vector<int>> children`
  - `std::vector<std::vector<int>> up`
  - `explicit RootedTree(const Graph<T>& g, int root_ = 0)`
  - `int kth_ancestor(int v, int k) const`
  - `int lca(int u, int v) const`
  - `int length(int u, int v) const`
  - `T distance(int u, int v) const`
  - `int jump(int u, int v, int k) const`
  - `std::vector<int> path(int u, int v) const`
- **Diameter**　`template <typename T = long long> struct Diameter`
  - `T length = 0`
  - `std::vector<int> path`
  - `std::vector<int> centers`
- `template <typename T> Diameter<T> diameter(const Graph<T>& g)`

<a id="ref-tree-tree-advanced-hpp"></a>

### tree/tree_advanced.hpp

ADV-04 重心分解 / ADV-05 DSU on Tree / ADV-09 木上の距離別ペア数 / ADV-10 Prüfer 列の変換と復元

```cpp
#include "tree/tree_advanced.hpp"
```

- **CentroidDecomposition**　`struct CentroidDecomposition`
  - `int root = -1`
  - `std::vector<int> parent, level, order`
- `template <typename T> CentroidDecomposition centroid_decomposition(const Graph<T>& g)`
- `template <typename Add, typename Remove, typename Query> void dsu_on_tree(const HLD& h, Add add, Remove remove, Query query)`
- `template <typename T> std::vector<long long> tree_distance_counts(const Graph<T>& g)`
- `template <typename T> std::vector<int> prufer_code(const Graph<T>& g)`
- `std::vector<std::pair<int, int>> prufer_decode(const std::vector<int>& code)`

<a id="ref-tree-tree-extra-hpp"></a>

### tree/tree_extra.hpp

TREE-05 RMQ による LCA / TREE-10 部分木・パスの差分加算 / TREE-11 全方位木 DP / TREE-12 重心

```cpp
#include "tree/tree_extra.hpp"
```

- **LcaRmq**　`template <typename T = long long> struct LcaRmq`
  - **Op**　`struct Op`
    - `std::pair<int, int> operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const`
  - `const RootedTree<T>* t`
  - `SparseTable<std::pair<int, int>, Op> st`
  - `static std::vector<std::pair<int, int>> make(const RootedTree<T>& tr)`
  - `explicit LcaRmq(const RootedTree<T>& tr)`
  - `int lca(int u, int v) const`
- **TreeImos**　`template <typename T, typename X = long long> struct TreeImos`
  - `const RootedTree<T>* t`
  - `std::vector<X> sub, up, edge_up`
  - `explicit TreeImos(const RootedTree<T>& tr)`
  - `), up(static_cast<std::size_t>(tr.n), X`
  - `), edge_up(static_cast<std::size_t>(tr.n), X`
  - `void subtree_add(int v, X x)`
  - `void path_add(int u, int v, X x)`
  - `void path_edge_add(int u, int v, X x)`
  - `std::vector<X> vertex_values() const`
  - `std::vector<X> edge_values() const`
- `template <typename T, typename S, typename Merge, typename PutEdge, typename PutVertex> std::vector<S> rerooting(const Graph<T>& g, S e, Merge merge, PutEdge put_edge, PutVertex put_vertex)`
- `template <typename T> std::vector<int> centroids(const Graph<T>& g)`
- **TreeIsomorphism**　`struct TreeIsomorphism`
  - `std::map<std::vector<int>, int> dict`
  - `int count() const`
  - `template <typename T> std::vector<int> ids(const RootedTree<T>& t)`
- `template <typename T> bool tree_isomorphic(const Graph<T>& a, const Graph<T>& b)`
- **CartesianTree**　`struct CartesianTree`
  - `int root = -1`
  - `std::vector<int> parent, left, right`
- `template <typename V, typename Cmp = std::less<V>> CartesianTree cartesian_tree(const std::vector<V>& a, Cmp cmp = Cmp`

## グリッド

<a id="ref-grid-grid-hpp"></a>

### grid/grid.hpp

GRID-01 座標型と方向ベクトル / GRID-02 4・8 近傍列挙 / GRID-03 番兵付きグリッド / GRID-08 グリッド BFS

```cpp
#include "grid/grid.hpp"
```

- **Point**　`struct Point`
  - `int r = 0, c = 0`
  - 演算子　`+` `-` `+=` `==` `!=` `<`
- `int dir_index(char ch)`
- `bool in_grid(Point p, int h, int w)`
- `template <typename F> void for_each_neighbor(Point p, int h, int w, F f, bool eight = false)`
- `std::vector<Point> neighbors(Point p, int h, int w, bool eight = false)`
- `std::vector<std::string> add_border(const std::vector<std::string>& g, char wall)`
- `template <typename T> std::vector<std::vector<T>> add_border(const std::vector<std::vector<T>>& g, const T& wall)`
- `template <typename F> std::vector<std::vector<int>> grid_bfs(int h, int w, F passable, const std::vector<Point>& starts)`
- `std::vector<std::vector<int>> grid_bfs(const std::vector<std::string>& g, const std::vector<Point>& starts, char wall = '')`
- `template <typename Row> std::vector<Row> transpose(const std::vector<Row>& g)`
- `template <typename Row> std::vector<Row> flip_lr(std::vector<Row> g)`
- `template <typename Row> std::vector<Row> flip_ud(std::vector<Row> g)`
- `template <typename Row> std::vector<Row> rotate_cw(const std::vector<Row>& g)`
- `template <typename Row> std::vector<Row> rotate_ccw(const std::vector<Row>& g)`
- `template <typename Row> std::vector<Row> subgrid(const std::vector<Row>& g, int r0, int c0, int r1, int c1)`
- `std::vector<Point> normalize(std::vector<Point> pts)`
- **Labels**　`struct Labels`
  - `int count = 0`
  - `std::vector<std::vector<int>> label`
- `template <typename F> Labels label_components(int h, int w, F passable, bool eight = false)`
- **CompressedPoints**　`struct CompressedPoints`
  - `std::vector<int> rows, cols, r, c`
  - `explicit CompressedPoints(const std::vector<Point>& pts)`
- **Dice**　`template <typename T = int> struct Dice`
  - `T top, bottom, front, back, right, left`
  - `void roll(int k)`
  - `void turn_cw()`
  - 演算子　`==`

## DP

<a id="ref-dp-dp-hpp"></a>

### dp/dp.hpp

DP-01 LIS と復元 / DP-02 最長共通部分列と復元 / DP-03 編集距離 / DP-04 部分和 bitset

```cpp
#include "dp/dp.hpp"
```

- `template <typename T> std::vector<int> lis(const std::vector<T>& a, bool strict = true)`
- `template <typename C> C lcs(const C& a, const C& b)`
- `template <typename C> int edit_distance(const C& a, const C& b)`
- `template <typename T> std::vector<char> subset_sums(const std::vector<T>& a, int S)`
- `template <typename W, typename V> V knapsack_by_weight(const std::vector<W>& w, const std::vector<V>& v, W cap)`
- `template <typename W, typename V> V knapsack_by_value(const std::vector<W>& w, const std::vector<V>& v, W cap)`
- `template <typename T> T tsp(const std::vector<std::vector<T>>& dist)`
- `template <typename Count = long long, typename Next, typename Accept> Count digit_dp(const std::string& upper, int states, int init, Next next, Accept accept, int base = 10)`
- `template <typename T> long long largest_rectangle(const std::vector<T>& h)`
- `template <typename F> long long largest_rectangle(int H, int W, F ok)`

<a id="ref-dp-dp-extra-hpp"></a>

### dp/dp_extra.hpp

DP-07 個数制限付きナップサック / DP-10 区間 DP / DP-11 連結性を管理する輪郭 DP / DP-12 最大部分配列和

```cpp
#include "dp/dp_extra.hpp"
```

- `template <typename T> T bounded_knapsack(const std::vector<int>& w, const std::vector<T>& v, const std::vector<long long>& c, int W)`
- `template <typename T0 = void, typename F> auto interval_dp(int n, F cost)`
- `std::vector<char> normalize_labels(const std::vector<char>& s)`
- `template <typename Count = long long, typename Ok> Count count_connected_subsets(int H, int W, Ok ok)`
- `template <typename T> std::tuple<T, int, int> max_subarray(const std::vector<T>& a)`
- `template <typename T> T optimal_bst(const std::vector<T>& p)`

<a id="ref-dp-optimization-hpp"></a>

### dp/optimization.hpp

OPT-01 単調 Convex Hull Trick / OPT-02 動的 Convex Hull Trick / OPT-03 Li Chao Tree / OPT-04 線分追加 Li Chao Tree

```cpp
#include "dp/optimization.hpp"
```

- **MonotoneCHT**　`template <typename T = long long> struct MonotoneCHT`
  - `std::deque<std::pair<T, T>> ls`
  - `static bool bad(const std::pair<T, T>& l1, const std::pair<T, T>& l2, const std::pair<T, T>& l3)`
  - `void add(T a, T b)`
  - `static T eval(const std::pair<T, T>& l, T x)`
  - `T query(T x) const`
  - `T query_monotone(T x)`
  - `bool empty() const`
- **DynamicCHT**　`template <typename T = long long> struct DynamicCHT`
  - **Line**　`struct Line`
    - `mutable T k, m, p`
    - 演算子　`<`
  - `std::multiset<Line, std::less<>> s`
  - `static T INF = std::numeric_limits<T>::max()`
  - `bool isect(typename std::multiset<Line, std::less<>>::iterator x, typename std::multiset<Line, std::less<>>::iterator y)`
  - `void add(T a, T b)`
  - `T query(T x) const`
  - `bool empty() const`
- **LiChaoTree**　`template <typename T = long long> struct LiChaoTree`
  - **Node**　`struct Node`
    - `T a, b`
    - `int l = -1, r = -1`
    - `bool has = false`
  - `long long lo, hi`
  - `std::vector<Node> t`
  - `LiChaoTree(long long lo_, long long hi_)`
  - `static T eval(T a, T b, long long x)`
  - `int child(int v, bool right)`
  - `void insert(int v, long long l, long long r, T a, T b)`
  - `void add_line(T a, T b)`
  - `void add_segment(long long l, long long r, T a, T b)`
  - `T query(long long x) const`
- **SlopeTrick**　`template <typename T = long long> struct SlopeTrick`
  - `static T INF = std::numeric_limits<T>::max()/ 4`
  - `T min_f = T(), add_l = T(), add_r = T()`
  - `std::priority_queue<T> L`
  - `std::priority_queue<T, std::vector<T>, std::greater<T>> R`
  - `T top_l() const`
  - `T top_r() const`
  - `void push_l(T a)`
  - `void push_r(T a)`
  - `T pop_l()`
  - `T pop_r()`
  - `T min() const`
  - `std::pair<T, T> argmin() const`
  - `void add_const(T c)`
  - `void add_x_minus_a(T a)`
  - `void add_a_minus_x(T a)`
  - `void add_abs(T a)`
  - `void prefix_min()`
  - `void suffix_min()`
  - `void sliding_min(T a, T b)`
  - `void shift(T a)`
  - `T get(T x) const`
- `template <typename T, typename F> std::vector<T> divide_and_conquer_dp(const std::vector<T>& prev, F cost)`
- `template <typename T0 = void, typename F> auto knuth_dp(int n, F cost)`
- `template <typename F> std::vector<int> monotone_minima(int n, int m, F f)`
- `template <typename F> std::vector<int> smawk(int n, int m, F f)`
- `template <typename T, typename S> T aliens(long long k, S solve, T lo, T hi)`
- `template <typename T> std::vector<T> min_plus_convex(const std::vector<T>& a, const std::vector<T>& b)`
- `template <typename T0 = void, typename F> auto larsch(int n, F f)`

## 探索

<a id="ref-search-binary-search-hpp"></a>

### search/binary_search.hpp

SEARCH-01 整数二分探索 / SEARCH-02 実数二分探索

```cpp
#include "search/binary_search.hpp"
```

- `template <typename T, typename F> T bin_search(T ok, T ng, F pred)`
- `template <typename F> double bin_search_real(double ok, double ng, F pred, int iter = 100)`

<a id="ref-search-search-hpp"></a>

### search/search.hpp

SEARCH-03 指数探索 / SEARCH-04 整数凸関数の最小化 / SEARCH-05 黄金分割探索

```cpp
#include "search/search.hpp"
```

- `template <typename T, typename F> std::pair<T, T> exponential_search(T lo, F pred)`
- `template <typename T, typename F> auto convex_min(T l, T r, F f)`
- `template <typename F> double golden_section_min(double l, double r, F f, int iter = 100)`
- `template <typename T> int lower_index(const std::vector<T>& v, const T& x)`
- `template <typename T> int upper_index(const std::vector<T>& v, const T& x)`
- `template <typename CanPush, typename Push, typename Pop> std::vector<int> two_pointers(int n, CanPush can_push, Push push, Pop pop)`
- `std::optional<std::uint64_t> subset_sum(const std::vector<long long>& a, long long target)`
- `template <typename T, typename F> std::pair<long long, long long> floyd_cycle(const T& x0, F f)`
- **Doubling**　`template <typename T, typename Op> struct Doubling`
  - `int n = 0, LOG = 1`
  - `std::vector<std::vector<int>> nxt`
  - `std::vector<std::vector<T>> agg`
  - `Op op`
  - `T e`
  - `Doubling(const std::vector<int>& next, const std::vector<T>& weight, Op op_, T e_, long long K)`
  - `std::pair<int, T> query(int v, long long k) const`

## 文字列

<a id="ref-string-aho-corasick-hpp"></a>

### string/aho_corasick.hpp

INDEX-02 Aho-Corasick

```cpp
#include "string/aho_corasick.hpp"
```

- **AhoCorasick**　`struct AhoCorasick`
  - `int sigma`
  - `char base`
  - `std::vector<std::vector<int>> go`
  - `std::vector<int> fail, out_link`
  - `std::vector<std::vector<int>> ends`
  - `std::vector<int> len`
  - `std::vector<int> order`
  - `AhoCorasick(const std::vector<std::string>& words, int sigma_ = 26, char base_ = '')`
  - `int add_node()`
  - `int next(int state, char ch) const`
  - `const std::vector<int>& terminal(int state) const`
  - `std::vector<std::pair<int, int>> match(const std::string& text) const`
  - `std::vector<long long> count(const std::string& text) const`

<a id="ref-string-rolling-hash-hpp"></a>

### string/rolling_hash.hpp

STR-12 Rolling Hash / STR-13 二次元 Rolling Hash

```cpp
#include "string/rolling_hash.hpp"
```

- **RollingHash**　`struct RollingHash`
  - `std::uint64_t base`
  - `std::vector<std::uint64_t> h, pw`
  - `template <typename S> explicit RollingHash(const S& s, std::uint64_t base_ = 0)`
  - `static std::uint64_t default_base()`
  - `int size() const`
  - `std::uint64_t get(int l, int r) const`
  - `bool same(int l1, int r1, int l2, int r2) const`
  - `int lcp(int i, int j) const`
- **RollingHash2D**　`struct RollingHash2D`
  - `int H = 0, W = 0`
  - `std::uint64_t br, bc`
  - `std::vector<std::vector<std::uint64_t>> h`
  - `std::vector<std::uint64_t> pr, pc`
  - `template <typename G> explicit RollingHash2D(const G& g, std::uint64_t br_ = 0, std::uint64_t bc_ = 0)`
  - `static std::uint64_t row_base()`
  - `static std::uint64_t col_base()`
  - `std::uint64_t get(int r0, int c0, int r1, int c1) const`

<a id="ref-string-string-hpp"></a>

### string/string.hpp

STR-01 文字種と数字変換 / STR-02 分割と結合 / STR-03 文字列の置換 / STR-04 括弧の対応関係

```cpp
#include "string/string.hpp"
```

- `bool is_digit(char c)`
- `bool is_lower(char c)`
- `bool is_upper(char c)`
- `bool is_alpha(char c)`
- `int char_value(char c)`
- `char value_char(int v, bool upper = false)`
- `std::vector<std::string> split(const std::string& s, char delim)`
- `std::string join(const std::vector<std::string>& words, const std::string& sep)`
- `std::string replace_all(const std::string& s, const std::string& from, const std::string& to)`
- `std::optional<std::vector<int>> match_brackets(const std::string& s, const std::string& pairs = "")`
- **ExprTree**　`struct ExprTree`
  - **Node**　`struct Node`
    - `char op`
    - `long long value`
    - `int left, right`
  - `std::vector<Node> nodes`
  - `int root = -1`
- `std::optional<ExprTree> parse_expression(const std::string& s)`
- `std::optional<long long> evaluate(const ExprTree& t)`

<a id="ref-string-string-algo-hpp"></a>

### string/string_algo.hpp

STR-06 Z-algorithm / STR-07 KMP と失敗関数 / STR-08 Manacher / STR-09 最小周期

```cpp
#include "string/string_algo.hpp"
```

- `template <typename S> std::vector<int> z_algorithm(const S& s)`
- `template <typename S> std::vector<int> prefix_function(const S& s)`
- `template <typename S> std::vector<int> kmp_search(const S& text, const S& pat)`
- `template <typename S> std::pair<std::vector<int>, std::vector<int>> manacher(const S& s)`
- `template <typename S> int minimum_period(const S& s)`
- `template <typename S> int min_rotation(const S& s)`
- **SubsequenceAutomaton**　`struct SubsequenceAutomaton`
  - `int n, sigma`
  - `char base`
  - `std::vector<std::vector<int>> next`
  - `explicit SubsequenceAutomaton(const std::string& s, int sigma_ = 26, char base_ = '')`
  - `bool contains(const std::string& t) const`

<a id="ref-string-string-index-hpp"></a>

### string/string_index.hpp

INDEX-05 部分文字列の辞書順比較 / INDEX-06 異なる部分文字列の個数 / INDEX-07 Suffix Automaton

```cpp
#include "string/string_index.hpp"
```

- **SubstringCompare**　`struct SubstringCompare`
  - `SuffixLCP q`
  - `template <typename S> explicit SubstringCompare(const S& s)`
  - `int compare(int l1, int r1, int l2, int r2) const`
- `template <typename S> long long count_distinct_substrings(const S& s)`
- **SuffixAutomaton**　`struct SuffixAutomaton`
  - `int sigma, base`
  - `std::vector<int> len, link, nxt`
  - `int last = 0`
  - `SuffixAutomaton(const std::string& s, int sigma_ = 26, int base_ = '')`
  - `int new_node(int l, int lk)`
  - `int& go(int v, int c)`
  - `int go(int v, int c) const`
  - `void extend(int c)`
  - `bool contains(const std::string& t) const`
  - `long long distinct_substrings() const`
  - `std::pair<int, int> longest_common_substring(const std::string& t) const`
- **SuffixTree**　`template <typename S> struct SuffixTree`
  - **Node**　`struct Node`
    - `int depth, l, r, parent`
    - `std::vector<int> children`
  - `S s`
  - `std::vector<int> sa, lcp`
  - `std::vector<Node> nodes`
  - `explicit SuffixTree(const S& s_)`
  - `auto char_at(int v, int d) const`
  - `std::pair<int, int> find(const S& t) const`
  - `std::vector<int> occurrences(const S& t) const`
- **PalindromicTree**　`struct PalindromicTree`
  - **Node**　`struct Node`
    - `int len, link`
    - `std::map<int, int> next`
    - `long long count = 0`
  - `std::vector<Node> nodes`
  - `std::vector<int> s`
  - `int last = 1`
  - `PalindromicTree()`
  - `int find(int v) const`
  - `bool add(int c)`
  - `int distinct() const`
  - `std::vector<long long> total_counts() const`
- `template <typename S> std::vector<std::tuple<int, int, int>> runs(const S& s)`
- `template <typename S> std::vector<int> lyndon_factorization(const S& s)`
- `std::vector<int> wildcard_match(const std::string& text, const std::string& pat, char wc = '')`
- `std::vector<int> wildcard_match_fft(const std::string& text, const std::string& pat, char wc = '')`

<a id="ref-string-suffix-array-hpp"></a>

### string/suffix_array.hpp

INDEX-03 Suffix Array / INDEX-04 LCP 配列と任意の接尾辞間 LCP

```cpp
#include "string/suffix_array.hpp"
```

- `template <typename S> std::vector<int> suffix_array(const S& s)`
- `template <typename S> std::vector<int> lcp_array(const S& s, const std::vector<int>& sa)`
- **SuffixLCP**　`struct SuffixLCP`
  - **Min**　`struct Min`
    - `int operator()(int a, int b) const`
  - `int n`
  - `std::vector<int> sa, rank, lcp`
  - `SparseTable<int, Min> st`
  - `template <typename S> explicit SuffixLCP(const S& s)`
  - `int lcp_of(int i, int j) const`

<a id="ref-string-trie-hpp"></a>

### string/trie.hpp

INDEX-01 Trie

```cpp
#include "string/trie.hpp"
```

- **Trie**　`struct Trie`
  - **Node**　`struct Node`
    - `std::vector<int> next`
    - `int pass = 0, end = 0`
  - `int sigma`
  - `char base`
  - `std::vector<Node> nodes`
  - `explicit Trie(int sigma_ = 26, char base_ = '')`
  - `int new_node()`
  - `int code(char ch) const`
  - `void insert(const std::string& w)`
  - `int find(const std::string& p) const`
  - `int count(const std::string& w) const`
  - `int count_prefix(const std::string& p) const`
  - `bool erase(const std::string& w)`

## 幾何

<a id="ref-geometry-circle-hpp"></a>

### geometry/circle.hpp

CIRCLE-01 円の位置関係 / CIRCLE-02 円と直線・円同士の交点 / CIRCLE-03 接線と共通接線 / CIRCLE-04 外心・内心・垂心

```cpp
#include "geometry/circle.hpp"
```

- **Circle**　`struct Circle`
  - `PointD c`
  - `double r`
- `int circle_relation(const Circle& a, const Circle& b)`
- `std::vector<PointD> circle_line_intersection(const Circle& c, const PointD& a, const PointD& b)`
- `std::optional<std::vector<PointD>> circle_circle_intersection(const Circle& a, const Circle& b)`
- `std::vector<PointD> tangent_points(const Circle& c, const PointD& p)`
- `std::optional<std::vector<std::pair<PointD, PointD>>> common_tangents(const Circle& a, const Circle& b)`
- `PointD circumcenter(const PointD& a, const PointD& b, const PointD& c)`
- `Circle circumcircle(const PointD& a, const PointD& b, const PointD& c)`
- `PointD incenter(const PointD& a, const PointD& b, const PointD& c)`
- `Circle incircle(const PointD& a, const PointD& b, const PointD& c)`
- `PointD orthocenter(const PointD& a, const PointD& b, const PointD& c)`
- `Circle min_enclosing_circle(std::vector<PointD> ps)`
- `double circle_intersection_area(const Circle& a, const Circle& b)`
- `template <typename T> std::vector<PointD> convex_cut(const std::vector<Point2<T>>& poly, const Point2<T>& a, const Point2<T>& b)`
- `std::vector<PointD> half_plane_intersection(std::vector<PointD> box, const std::vector<std::pair<PointD, PointD>>& hs)`
- `template <typename T> std::vector<Point2<T>> minkowski_sum(std::vector<Point2<T>> P, std::vector<Point2<T>> Q)`
- `std::vector<std::array<int, 3>> delaunay(const std::vector<Point2<long long>>& ps)`
- `std::vector<std::vector<PointD>> voronoi(const std::vector<Point2<long long>>& ps, const PointD& lo, const PointD& hi)`
- `template <typename T> Point2<T> to_chebyshev(const Point2<T>& p)`
- **Point3**　`template <typename T = long long> struct Point3`
  - `T x = T(), y = T(), z = T()`
  - 演算子　`+` `-` `*` `==`
- `template <typename T> T dot3(const Point3<T>& a, const Point3<T>& b)`
- `template <typename T> Point3<T> cross3(const Point3<T>& a, const Point3<T>& b)`
- `template <typename T> double norm3(const Point3<T>& a)`
- `template <typename T> std::vector<std::array<int, 3>> convex_hull3d(const std::vector<Point3<T>>& ps)`

<a id="ref-geometry-geometry-hpp"></a>

### geometry/geometry.hpp

GEO-01 整数点と実数点 / GEO-02 内積・外積・向き判定 / GEO-03 偏角ソート / GEO-04 回転・射影・反射

```cpp
#include "geometry/geometry.hpp"
```

- 定数　`double geo_eps = 1e-9`
- `template <typename T> int sgn(T x)`
- **Point2**　`template <typename T = long long> struct Point2`
  - `T x = T(), y = T()`
  - 演算子　`+` `-` `*` `/` `+=` `-=` `==` `!=` `<`
- 別名　`using PointD = Point2<double>`
- `template <typename T> T dot(const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> T cross(const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> T norm2(const Point2<T>& a)`
- `template <typename T> double abs(const Point2<T>& a)`
- `template <typename T> PointD to_double(const Point2<T>& p)`
- `template <typename T> int orientation(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c)`
- `template <typename T> int ccw(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c)`
- `template <typename T> std::vector<int> arg_sort(const std::vector<Point2<T>>& ps)`
- `template <typename T> PointD rotate(const Point2<T>& p, double theta)`
- `template <typename T> PointD projection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> PointD reflection(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> bool lines_parallel(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`
- `template <typename T> bool segments_intersect(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d, bool inclusive = true)`
- `template <typename T> std::optional<PointD> line_intersection(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`
- **SegmentIntersection**　`struct SegmentIntersection`
  - `int kind = 0`
  - `PointD p, q`
- `template <typename T> SegmentIntersection segment_intersection(Point2<T> a, Point2<T> b, Point2<T> c, Point2<T> d)`
- `template <typename T> double dist_point_line(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> double dist_point_segment(const Point2<T>& p, const Point2<T>& a, const Point2<T>& b)`
- `template <typename T> double dist_segment_segment(const Point2<T>& a, const Point2<T>& b, const Point2<T>& c, const Point2<T>& d)`
- `template <typename T> T polygon_area2(const std::vector<Point2<T>>& poly)`
- `template <typename T> double polygon_area(const std::vector<Point2<T>>& poly)`
- `template <typename T> int point_in_polygon(const std::vector<Point2<T>>& poly, const Point2<T>& p)`
- `template <typename T> std::vector<Point2<T>> convex_hull(std::vector<Point2<T>> ps, bool keep_collinear = false)`
- `template <typename T> int point_in_convex(const std::vector<Point2<T>>& h, const Point2<T>& p)`
- `template <typename T> std::tuple<T, int, int> convex_diameter(const std::vector<Point2<T>>& h0)`
- `template <typename T> std::tuple<T, int, int> closest_pair(const std::vector<Point2<T>>& ps)`
- `std::pair<long long, long long> lattice_points(const std::vector<Point2<long long>>& poly)`

## ヒューリスティック

<a id="ref-heuristic-ahc-hpp"></a>

### heuristic/ahc.hpp

AHC-01 Zobrist hash / AHC-02 世代番号付き配列 / AHC-03 O(1) 挿入削除・ランダム取得集合

```cpp
#include "heuristic/ahc.hpp"
```

- `std::size_t random_index(std::size_t n)`
- **Zobrist**　`struct Zobrist`
  - `std::size_t k`
  - `std::vector<std::uint64_t> table`
  - `Zobrist(std::size_t n, std::size_t k_)`
  - `std::uint64_t operator()(std::size_t pos, std::size_t val) const`
  - `template <typename T> std::uint64_t hash(const std::vector<T>& a) const`
  - `std::uint64_t update(std::uint64_t h, std::size_t pos, std::size_t old_val, std::size_t new_val) const`
- **VersionedArray**　`template <typename T = long long> struct VersionedArray`
  - `std::vector<T> val`
  - `std::vector<std::uint32_t> ver`
  - `std::uint32_t now = 1`
  - `T init`
  - `explicit VersionedArray(std::size_t n, T init_ = T`
  - `): val(n), ver(n, 0), init(init_)`
  - `std::size_t size() const`
  - `T get(std::size_t i) const`
  - `void set(std::size_t i, T v)`
  - `void clear()`
- **IndexSet**　`struct IndexSet`
  - `std::vector<int> items, pos`
  - `explicit IndexSet(int u)`
  - `int size() const`
  - `bool empty() const`
  - `bool contains(int x) const`
  - `int operator[](int i) const`
  - `bool insert(int x)`
  - `bool erase(int x)`
  - `int random() const`
  - `void clear()`
- **TopK**　`template <typename T, typename Compare = std::less<T>> struct TopK`
  - **Rev**　`struct Rev`
    - `Compare cmp`
    - `bool operator()(const T& a, const T& b) const`
  - `std::size_t k`
  - `std::priority_queue<T, std::vector<T>, Rev> heap`
  - `explicit TopK(std::size_t k_)`
  - `std::size_t size() const`
  - `const T& min() const`
  - `bool push(T x)`
  - `std::vector<T> sorted() const`
- **MemoryPool**　`template <typename T> struct MemoryPool`
  - `std::vector<T> data`
  - `std::vector<int> free_ids`
  - `explicit MemoryPool(int cap)`
  - `int alloc()`
  - `void release(int id)`
  - `int available() const`
  - `T& operator[](int id)`
  - `const T& operator[](int id) const`
- **BitPack**　`struct BitPack`
  - `std::vector<int> width, offset`
  - `explicit BitPack(const std::vector<int>& widths)`
  - `std::uint64_t mask(std::size_t i) const`
  - `std::uint64_t get(std::uint64_t code, std::size_t i) const`
  - `std::uint64_t set(std::uint64_t code, std::size_t i, std::uint64_t v) const`
  - `template <typename T> std::uint64_t pack(const std::vector<T>& values) const`
  - `std::vector<std::uint64_t> unpack(std::uint64_t code) const`
- `template <typename S, typename Done, typename Step, typename Eval> auto rollout(S state, Done done, Step step, Eval eval, long long max_steps = std::numeric_limits<long long>::max())-> decltype(eval(state))`
- **Mcts**　`template <typename State, typename Move> struct Mcts`
  - **Node**　`struct Node`
    - `int parent`
    - `Move move`
    - `std::vector<int> children`
    - `std::vector<Move> untried`
    - `double total = 0`
    - `long long visits = 0`
  - `std::vector<Node> nodes`
  - `template <typename Playout> Move search(const State& root, long long iterations, Playout playout, double c = 1.41421356237309505)`
- `template <typename T, typename Fit, typename Cross, typename Mut, typename Stop> T genetic_algorithm(std::vector<T> pop, Fit fitness, Cross crossover, Mut mutate, Stop stop, std::size_t elite = 1, std::size_t tournament = 2)`
- **ParticleFilter**　`template <typename P> struct ParticleFilter`
  - `std::vector<P> particles`
  - `std::vector<double> weights`
  - `explicit ParticleFilter(std::vector<P> init)`
  - `template <typename F> void predict(F f)`
  - `template <typename L> void update(L likelihood)`
  - `double effective_size() const`
  - `void resample()`
- `template <typename S, typename Op, typename Apply> S replay(S state, const std::vector<Op>& ops, Apply apply, std::size_t upto = static_cast<std::size_t>(-1))`
- `template <typename S, typename Op, typename Apply, typename Visit> S replay_each(S state, const std::vector<Op>& ops, Apply apply, Visit visit)`

<a id="ref-heuristic-annealing-hpp"></a>

### heuristic/annealing.hpp

SA-03 焼きなまし法（最大化）

```cpp
#include "heuristic/annealing.hpp"
```

- `template <typename F, typename S, typename R> R BasicAnnealing(F f, int time_limit, double start_temp, double end_temp, S calc_score, R first)`

<a id="ref-heuristic-beam-tools-hpp"></a>

### heuristic/beam_tools.hpp

BEAM-03 履歴全体の訪問管理 / BEAM-04 親ポインタからの操作列復元 / BEAM-05 差分更新型ビームサーチ

```cpp
#include "heuristic/beam_tools.hpp"
```

- **VisitedTable**　`template <typename T = long long> struct VisitedTable`
  - `HashMap<std::uint64_t, T> best`
  - `std::size_t size() const`
  - `bool visit(std::uint64_t key, T score)`
  - `void clear()`
- **OpHistory**　`template <typename Op> struct OpHistory`
  - `std::vector<int> parent`
  - `std::vector<Op> op`
  - `int add(int par, Op o)`
  - `std::vector<Op> path(int id) const`
- **DiffBeamSearch**　`template <typename State, typename Op, typename Score = long long> struct DiffBeamSearch`
  - **Node**　`struct Node`
    - `int parent`
    - `Op op`
    - `Score score`
    - `std::vector<int> children`
  - **Cand**　`struct Cand`
    - `int parent`
    - `Op op`
    - `Score score`
    - `std::uint64_t hash`
  - `std::vector<Node> nodes`
  - `std::vector<int> alive`
  - `std::vector<Cand> cand`
  - `int gen = 0, leaf_depth = 0`
  - `void dfs(State& state, int v, int d)`
  - `std::vector<Op> run(State& state, int width, int depth, bool dedupe = true)`
- `template <typename T, typename Key> std::vector<T> diverse_select(std::vector<T> cand, Key key, std::size_t per_key, std::size_t width, bool fill = true)`
- `int estimate_width(double remaining_ms, int remaining_depth, double cost_per_width, int min_w, int max_w)`
- **BeamWidthController**　`struct BeamWidthController`
  - `int min_w, max_w`
  - `double cost = 0`
  - `double alpha = 0.5`
  - `bool measured = false`
  - `BeamWidthController(int min_w_, int max_w_)`
  - `void record(int width, double ms)`
  - `int next(double remaining_ms, int remaining_depth) const`
- `template <typename T> std::vector<T> multi_stage_select(std::vector<T> cand, const std::vector<std::pair<std::function<double(const T&)>, std::size_t>>& stages)`
- `template <typename B, typename Stop> B chokudai_search(B init, int max_depth, int width, Stop stop)`

<a id="ref-heuristic-beamsearch-hpp"></a>

### heuristic/beamsearch.hpp

BEAM-01 基本ビームサーチ / BEAM-02 世代内ハッシュ重複排除

```cpp
#include "heuristic/beamsearch.hpp"
```

- **Beam**　`struct Beam`
  - `double score`
  - `long long hash() const`
  - 演算子　`<` `>`
- **BeamSearch**　`template <typename B> struct BeamSearch`
  - **Greater**　`struct Greater`
    - `bool operator()(const B& lhs, const B& rhs) const`
  - `std::priority_queue<B, std::vector<B>, Greater> que`
  - `int beam_size = 0`
  - `bool run()`
- **HashedBeamSearch**　`template <typename B> struct HashedBeamSearch`
  - `std::multiset<B> beam_set`
  - `int beam_size = 0`
  - `bool run()`

<a id="ref-heuristic-local-search-hpp"></a>

### heuristic/local_search.hpp

SA-01 山登り法 / SA-02 多点スタート / SA-04 温度スケジュール / SA-05 初期温度の推定

```cpp
#include "heuristic/local_search.hpp"
```

- `template <typename S, typename N, typename F, typename Stop> S hill_climbing(S init, N neighbor, F score, Stop stop)`
- `template <typename G, typename Search, typename F> auto multi_start(int trials, G gen, Search search, F score)-> decltype(search(gen(0)))`
- `double linear_temperature(double t0, double t1, double p)`
- `double exponential_temperature(double t0, double t1, double p)`
- `double estimate_temperature(const std::vector<double>& worse, double accept_rate)`
- **WeightedChoice**　`struct WeightedChoice`
  - `std::vector<double> w`
  - `double total = 0`
  - `WeightedChoice() = default`
  - `template <typename T> explicit WeightedChoice(const std::vector<T>& weights)`
  - `void set(std::size_t i, double x)`
  - `int operator()() const`
- **DiffAnnealer**　`struct DiffAnnealer`
  - `long long time_limit = 0`
  - `long long max_iter = 0`
  - `int check_interval = 64`
  - **Result**　`struct Result`
    - `double score, best_score`
    - `long long iterations, accepted`
  - `template <typename Try, typename Undo, typename Temp, typename OnBest> Result run(double score, Try try_move, Undo undo, Temp temp, OnBest on_best) const`
  - `template <typename Try, typename Undo, typename Temp> Result run(double score, Try try_move, Undo undo, Temp temp) const`
- **BestKeeper**　`template <typename S, typename T = double> struct BestKeeper`
  - `bool found = false`
  - `bool has() const`
  - `bool update(const S& state, const T& score)`
- **AcceptanceStats**　`struct AcceptanceStats`
  - `long long trials = 0, accepted = 0`
  - `void add(bool ok)`
  - `double rate() const`
  - `void reset()`
- **TabuList**　`struct TabuList`
  - `std::vector<long long> until`
  - `long long tenure`
  - `TabuList(int n, long long tenure_)`
  - `void add(int op, long long iter)`
  - `bool allowed(int op, long long iter) const`
- `template <typename S, typename D, typename R, typename F, typename Stop> S large_neighborhood_search(S init, D destroy, R repair, F score, Stop stop)`

## 乱数

<a id="ref-random-random-hpp"></a>

### random/random.hpp

RNG-02〜07 乱数

```cpp
#include "random/random.hpp"
```

名前空間 `amentorimaru::random`

- 別名　`using i64 = long long`
- 別名　`using u64 = unsigned long long`
- `u64& state()`
- `u64 rng()`
- `u64 get_state()`
- `void set_state(u64 x)`
- `i64 rng(i64 l, i64 r)`
- `i64 randint(i64 l, i64 r)`
- `std::vector<i64> randset(i64 l, i64 r, i64 n)`
- `double rnd()`
- `double rnd(double l, double r)`
- `template <typename T> void randshf(std::vector<T>& v)`
- `std::vector<int> random_permutation(int n)`
- **WeightedSampler**　`struct WeightedSampler`
  - `std::vector<double> prefix`
  - `template <typename T> explicit WeightedSampler(const std::vector<T>& w)`
  - `int operator()() const`
- `double normal(double mean = 0.0, double sd = 1.0)`

<a id="ref-random-seed-hpp"></a>

### random/seed.hpp

RNG-01 固定 seed・可変 seed の切替

```cpp
#include "random/seed.hpp"
```

名前空間 `amentorimaru::internal`

- `unsigned long long non_deterministic_seed()`
- `unsigned long long deterministic_seed()`
- `unsigned long long seed()`

## その他

<a id="ref-other-offline-hpp"></a>

### other/offline.hpp

OFF-01 平方分割 / OFF-02 Mo 法 / OFF-03 更新付き Mo 法 / OFF-04 rollback Mo 法 / OFF-05 木上の Mo 法

```cpp
#include "other/offline.hpp"
```

- `std::uint64_t hilbert_order(std::uint64_t x, std::uint64_t y, int b)`
- **SqrtDecomposition**　`template <typename S, typename Op> struct SqrtDecomposition`
  - `int n = 0, bs = 1`
  - `std::vector<S> a, blk`
  - `Op op`
  - `S e`
  - `SqrtDecomposition(const std::vector<S>& v, Op op_, S e_)`
  - `void rebuild(int b)`
  - `void set(int i, S x)`
  - `S get(int i) const`
  - `S prod(int l, int r) const`
- **Mo**　`struct Mo`
  - `int n = 0`
  - `std::vector<std::pair<int, int>> qs`
  - `bool hilbert = false`
  - `explicit Mo(int n_, bool hilbert_ = false)`
  - `void add(int l, int r)`
  - `std::vector<int> order() const`
  - `template <typename AL, typename AR, typename EL, typename ER, typename O> void run(AL add_left, AR add_right, EL erase_left, ER erase_right, O out) const`
  - `template <typename A, typename E, typename O> void run(A add_, E erase_, O out) const`
- **MoWithUpdates**　`struct MoWithUpdates`
  - `int n = 0, updates = 0`
  - `std::vector<std::tuple<int, int, int>> qs`
  - `explicit MoWithUpdates(int n_)`
  - `void add_query(int l, int r, int t)`
  - `template <typename A, typename E, typename U, typename O> void run(A add_, E erase_, U update, O out) const`
- **RollbackMo**　`struct RollbackMo`
  - `int n = 0`
  - `std::vector<std::pair<int, int>> qs`
  - `explicit RollbackMo(int n_)`
  - `void add(int l, int r)`
  - `template <typename AL, typename AR, typename SN, typename RB, typename O> void run(AL add_left, AR add_right, SN snapshot, RB rollback, O out) const`
- **TreeMo**　`struct TreeMo`
  - `int n = 0`
  - `std::vector<int> in, out, euler, depth, par`
  - `std::vector<std::vector<int>> up`
  - `std::vector<std::pair<int, int>> qs`
  - `template <typename T> explicit TreeMo(const Graph<T>& g, int root = 0)`
  - `int lca(int u, int v) const`
  - `void add(int u, int v)`
  - `template <typename Tg, typename O> void run(Tg toggle, O out_) const`
- `template <typename I, typename Ap, typename Ch> std::vector<int> parallel_binary_search(int q, int t, I init, Ap apply, Ch check)`
- `template <typename F> void cdq(int n, F solve)`
- `template <typename T> std::vector<int> dominance_count_3d(const std::vector<std::array<T, 3>>& pts)`
- **TimelineSegTree**　`template <typename Op> struct TimelineSegTree`
  - `int t = 0, sz = 1`
  - `std::vector<std::vector<Op>> nd`
  - `explicit TimelineSegTree(int t_)`
  - `void add(int l, int r, const Op& op)`
  - `template <typename A, typename U, typename L> void run(A apply, U undo, L leaf) const`
- `template <typename T, typename St, typename En, typename Bt> void plane_sweep(const std::vector<std::pair<T, T>>& intervals, St on_start, En on_end, Bt between)`
- `template <typename T> std::pair<int, T> max_overlap(const std::vector<std::pair<T, T>>& intervals)`

<a id="ref-other-timer-hpp"></a>

### other/timer.hpp

TIME-01 単調時計のタイマー / TIME-02 残り時間と進捗率 / TIME-03 区間別の時間配分

```cpp
#include "other/timer.hpp"
```

名前空間 `amentorimaru::other`

- **Timer**　`struct Timer`
  - `std::chrono::steady_clock::time_point start`
  - `Timer()`
  - `void reset()`
  - `long long elapsed() const`
  - `long long operator()() const`
  - `double elapsed_sec() const`
  - `long long remaining(long long limit) const`
  - `double progress(long long limit) const`
- `std::vector<long long> deadlines(long long total, const std::vector<double>& weights)`
- **ThrottledClock**　`struct ThrottledClock`
  - `Timer timer`
  - `unsigned interval, counter = 0`
  - `long long last = 0`
  - `explicit ThrottledClock(unsigned interval_ = 256)`
  - `long long operator()()`
- **StopCondition**　`struct StopCondition`
  - `Timer timer`
  - `long long time_limit, max_iter`
  - `explicit StopCondition(long long time_limit_, long long max_iter_ = 0)`
  - `bool operator()(long long iter) const`
- **Profiler**　`template <std::size_t N = 16> struct Profiler`
  - `using clock = std::chrono::steady_clock`
  - `void start(std::size_t id)`
  - `void stop(std::size_t id)`
  - `void report(std::ostream& os) const`

## テスト補助

<a id="ref-testing-testing-hpp"></a>

### testing/testing.hpp

TEST-01 小規模全探索との比較 / TEST-02 失敗 seed の再現 / TEST-03 反例の縮小 / TEST-04 ランダム木

```cpp
#include "testing/testing.hpp"
```

名前空間 `amentorimaru::testing`

- 別名　`using Rng = std::mt19937_64`
- `int uniform_int(Rng& rng, int lo, int hi)`
- `template <typename Gen> auto gen_with_seed(Gen gen, std::uint64_t seed)`
- `template <typename Gen, typename Naive, typename Fast> auto find_counterexample(Gen gen, Naive naive, Fast fast, int trials, std::uint64_t first_seed = 0)-> std::optional<std::pair<std::uint64_t, decltype(gen(std::declval<Rng&>()))>>`
- `template <typename T, typename Fails> std::vector<T> shrink(std::vector<T> input, Fails fails)`
- `std::vector<std::pair<int, int>> random_tree(int n, Rng& rng)`
- `std::vector<std::pair<int, int>> random_connected_graph(int n, long long m, Rng& rng)`
- `std::vector<std::pair<int, int>> random_dag(int n, long long m, Rng& rng)`
- `std::string random_string(int n, const std::string& alphabet, Rng& rng)`
- `bool approx_equal(double a, double b, double abs_eps, double rel_eps)`
- `template <typename F> double benchmark_ms(F f, int t = 7)`
