# 基盤（`base/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## base/base.hpp

BASE-01 整数型と INF 定数 / BASE-02 chmin・chmax / BASE-03 多次元 vector 生成 / BASE-05 再帰ラムダ

```cpp
#include "base/base.hpp"
```

- 別名　`using ll = long long`<br>long long の短縮名
- 別名　`using ull = unsigned long long`<br>unsigned long long の短縮名
- 別名　`using i128 = __int128`<br>__int128 の短縮名
- 別名　`using u128 = unsigned __int128`<br>unsigned __int128 の短縮名
- `template <typename T = long long> T infinity()`<br>番兵用の大きな値を返す（整数は max/2 で INF + INF があふれない、浮動小数点は +∞）。O(1)
- 変数　`int INF32 = infinity<int>()`<br>int の番兵（1073741823）
- 変数　`long long INF64 = infinity<long long>()`<br>long long の番兵（4611686018427387903）
- `template <typename T, typename U> bool chmin(T& a, const U& b)`<br>b < a なら a = b として true を返す。O(1)
- `template <typename T, typename U> bool chmax(T& a, const U& b)`<br>a < b なら a = b として true を返す。O(1)
- `template <typename T, typename... Args> auto make_vec(std::size_t n, Args... rest)`<br>make_vec<T>(d1, ..., dk, init) で d1×…×dk の入れ子 vector を init で埋めて作る。O(要素数)
- `template <typename F> RecLambda<std::decay_t<F>> rec_lambda(F&& f)`<br>f(self, args...) の形のラムダを再帰呼び出しできる関数にする。O(1)
- `template <typename C> int isize(const C& c)`<br>c.size() を int で返す。O(1)
- `template <typename C> Enumerate<C> enumerate(C&& c)`<br>for (auto [i, x] : enumerate(v)) で添字と要素の参照を順に得る。O(1)
- **StaticVector**　`template <typename T, std::size_t N> struct StaticVector`<br>容量 N の固定長配列上の vector（push_back・pop_back・[]・size・clear・begin/end）。各 O(1)
- **FlatIndex**　`template <std::size_t K> struct FlatIndex`<br>K 次元の添字と行優先の通し番号を相互変換する
  - `explicit FlatIndex(const std::array<std::size_t, K>& d)`<br>各次元の大きさ d を指定して作る。O(K)
  - `std::size_t size() const`<br>総要素数を返す。O(K)
  - `template <typename... I> std::size_t operator()(I... idx) const`<br>添字 (i1, ..., iK) の通し番号を返す。O(K)
  - `std::array<std::size_t, K> unflatten(std::size_t id) const`<br>通し番号 id を添字の組に戻す。O(K)

## base/debug.hpp

BASE-04 範囲出力付きデバッグ

```cpp
#include "base/debug.hpp"
```

- `template <typename T> void debug_print(std::ostream& os, const T& x)`<br>整数・文字列・pair・tuple・コンテナ（入れ子可）を {a, b, ...} 形式で os に書く。O(要素数)
- `template <typename C> void debug_range(const C& v, long long l, long long r, std::ostream& os = std::cerr)`<br>v[l..r) を添字付きで書く（l, r は範囲内に切り詰める）。O(r − l)
- マクロ　`AM_DEBUG(...)`<br>LOCAL 定義時だけ「x = 値」を標準エラーに書く（未定義なら何もしない）

## base/types.hpp

型引数の既定

```cpp
#include "base/types.hpp"
```

- 別名　`using default_value_t = long long`<br>型を省略したときの値の型（long long）
- 別名　`template <typename U> using default_sum_t = typename types_detail::default_sum<std::remove_cv_t<U>>::type`<br>U の列を集計するときの既定の型（整数は 64 bit に広げる、それ以外は U のまま）
- 別名　`template <typename... Ts> using default_coord_t = default_sum_t<std::common_type_t<Ts...>>`<br>座標などの集成体を初期値から推論するときの型（共通型に default_sum_t をかける）
