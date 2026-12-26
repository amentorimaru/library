# 配列（`array/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## array/array.hpp

ARR-01 座標圧縮と逆変換 / ARR-02 sort・unique / ARR-03 argsort / ARR-05 逆順列 / ARR-08 転倒数

```cpp
#include "array/array.hpp"
```

- `template <typename T> void sort_unique(std::vector<T>& v)`<br>v を昇順に並べて重複を除く。O(n log n)
- **Compress**　`template <typename T = long long> struct Compress`<br>座標圧縮（異なる値を昇順に持ち、値と順位を相互変換する）
  - `explicit Compress(std::vector<T> v)`<br>列 v から作る。O(n log n)
  - `int size() const`<br>値の種類数を返す。O(1)
  - `int lower(const T& x) const`<br>x 未満の値の種類数を返す。O(log n)
  - `int index(const T& x) const`<br>x（v に含まれること）の順位を返す。O(log n)
  - `const T& operator[](int i) const`<br>順位 i の元の値を返す。O(1)
  - `std::vector<int> compress(const std::vector<T>& w) const`<br>w の各要素を順位に置き換えた列を返す。O(|w| log n)
- `template <typename T, typename Comp = std::less<T>> std::vector<int> argsort(const std::vector<T>& v, Comp comp = Comp())`<br>comp で安定に並べたときの添字列を返す。O(n log n)
- `std::vector<int> inverse_permutation(const std::vector<int>& p)`<br>逆順列 q（q[p[i]] = i）を返す。O(n)
- `template <typename T> long long inversion_count(const std::vector<T>& v)`<br>転倒数（i < j かつ v[i] > v[j] の組数）を返す。O(n log n)
- `template <typename C> std::vector<std::pair<typename C::value_type, long long>> run_length(const C& v)`<br>連続する同じ値を (値, 長さ) にまとめる。O(n)
- `template <typename C = void, typename T> auto run_length_decode(const std::vector<std::pair<T, long long>>& r)`<br>run_length の結果を元の列に戻す（C = std::string で文字列）。O(出力長)
- `template <typename T> HashMap<T, long long> frequency(const std::vector<T>& v)`<br>値ごとの個数を HashMap で返す。期待 O(n)
- `template <typename T> std::vector<long long> frequency_dense(const std::vector<T>& v, std::size_t U)`<br>値が [0, U) のときの個数表を返す。O(n + U)
- `template <typename T> T mex(const std::vector<T>& v)`<br>含まれない最小の非負整数を返す（負は無視）。O(n)
- `template <typename T> std::vector<T> permute(const std::vector<T>& a, const std::vector<int>& p)`<br>b[i] = a[p[i]] の列を返す。O(|p|)
- `std::vector<int> compose(const std::vector<int>& p, const std::vector<int>& q)`<br>順列の合成 r[i] = p[q[i]] を返す。O(n)
- `std::vector<std::vector<int>> cycles(const std::vector<int>& p)`<br>順列をサイクル分解する。O(n)
- `std::vector<int> permutation_power(const std::vector<int>& p, long long k)`<br>順列 p を k 回合成した順列を返す。O(n)
- `template <typename T> std::vector<T> adjacent_diff(const std::vector<T>& a)`<br>隣接差分 d[i] = a[i+1] − a[i] を返す。O(n)
- `template <typename T> std::vector<std::pair<T, T>> merge_intervals(std::vector<std::pair<T, T>> iv)`<br>半開区間の和集合を、離れた区間の昇順で返す。O(n log n)
- `template <typename T, typename Op> std::vector<T> exclusive_products(const std::vector<T>& a, Op op, const T& e)`<br>各 i について a[i] 以外の総積（順序を保つ）を返す。O(n)
- `template <typename T, typename Comp = std::less<T>> std::vector<int> stable_rank(const std::vector<T>& a, Comp comp = Comp())`<br>同点を添字順にした 0 始まりの順位を返す。O(n log n)

## array/prefix_sum.hpp

SUM-01 一次元累積和 / SUM-02 二次元累積和 / SUM-04 一次元いもす / SUM-05 二次元いもす

```cpp
#include "array/prefix_sum.hpp"
```

- **PrefixSum**　`template <typename T = long long> struct PrefixSum`<br>一次元累積和
  - `template <typename U> explicit PrefixSum(const std::vector<U>& v)`<br>列 v から作る。O(n)
  - `T sum(int l, int r) const`<br>v[l] + … + v[r−1] を返す。O(1)
- **PrefixSum2D**　`template <typename T = long long> struct PrefixSum2D`<br>二次元累積和
  - `template <typename U> explicit PrefixSum2D(const std::vector<std::vector<U>>& m)`<br>行列 m から作る。O(HW)
  - `T sum(int r0, int c0, int r1, int c1) const`<br>[r0, r1) × [c0, c1) の和を返す。O(1)
- **Imos**　`template <typename T = long long> struct Imos`<br>一次元いもす法（区間加算をまとめて反映）
  - `explicit Imos(int n = 0)`<br>長さ n で作る。O(n)
  - `void add(int l, int r, T x)`<br>[l, r) に x を加える。O(1)
  - `std::vector<T> build()`<br>各位置の値を返す（以後 add しない）。O(n)
- **Imos2D**　`template <typename T = long long> struct Imos2D`<br>二次元いもす法
  - `Imos2D(int h_, int w_)`<br>h × w で作る。O(HW)
  - `void add(int r0, int c0, int r1, int c1, T x)`<br>[r0, r1) × [c0, c1) に x を加える。O(1)
  - `std::vector<std::vector<T>> build()`<br>各マスの値を返す。O(HW)
- **PrefixSum3D**　`template <typename T = long long> struct PrefixSum3D`<br>三次元累積和
  - `template <typename U> explicit PrefixSum3D(const std::vector<std::vector<std::vector<U>>>& a)`<br>三次元配列 a から作る。O(XYZ)
  - `T sum(int x0, int y0, int z0, int x1, int y1, int z1) const`<br>直方体 [x0, x1) × [y0, y1) × [z0, z1) の和を返す。O(1)
- **DiagonalSum**　`template <typename T = long long> struct DiagonalSum`<br>斜め方向の累積和
  - `template <typename U> explicit DiagonalSum(const std::vector<std::vector<U>>& m)`<br>行列 m から作る。O(HW)
  - `T down(int r, int c, int k) const`<br>(r, c) から右下へ k 個の和を返す。O(1)
  - `T anti(int r, int c, int k) const`<br>(r, c) から左下へ k 個の和を返す。O(1)
- **CircularSum**　`template <typename T = long long> struct CircularSum`<br>円環上の区間和
  - `template <typename U> explicit CircularSum(const std::vector<U>& v)`<br>列 v から作る。O(n)
  - `T sum(int start, long long len) const`<br>start から円環で len 個の和を返す（何周してもよい）。O(1)
- **ArithmeticImos**　`template <typename T = long long> struct ArithmeticImos`<br>等差数列の区間加算をまとめて反映する
  - `explicit ArithmeticImos(int n = 0)`<br>長さ n で作る。O(n)
  - `void add(int l, int r, T a, T d)`<br>i ∈ [l, r) に a + d(i − l) を加える。O(1)
  - `std::vector<T> build()`<br>各位置の値を返す。O(n)
- **RectangleAdd**　`template <typename X = long long, typename T = long long> struct RectangleAdd`<br>座標圧縮付きの長方形加算
  - `void add(X x0, X y0, X x1, X y1, T w)`<br>[x0, x1) × [y0, y1) に w を加える。O(1)
  - **Result**　`struct Result`<br>build の結果（圧縮座標 xs・ys と各セルの値 cell）
  - `Result build() const`<br>圧縮して各セルの値を求める。O(q log q + 圧縮後の面積)
