# 数学（`math/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## math/bigint.hpp

INT-14 BigInt（符号付き多倍長整数）

```cpp
#include "math/bigint.hpp"
```

- **BigInt**　`struct BigInt`<br>符号付き多倍長整数（10^9 進）
  - `template <typename I, std::enable_if_t<bigint_detail::int_v<I>, int>= 0> BigInt(I v)`<br>整数型（128 bit まで、bool は除く）から作る（暗黙変換。long long を経由しない）。O(1)
  - `explicit BigInt(const std::string& s)`<br>十進文字列（符号可、先頭ゼロ可）から作る。O(桁数)
  - `explicit BigInt(const char* s)`<br>十進文字列から作る。O(桁数)
  - `bool is_zero() const`<br>0 か。O(1)
  - `int sign() const`<br>符号 −1 / 0 / 1 を返す。O(1)
  - `BigInt abs() const`<br>絶対値を返す。O(n)
  - `std::string to_string() const`<br>十進文字列を返す。O(n)
  - 非メンバ　`int compare(const BigInt& a, const BigInt& b)`<br>a と b を比べて −1 / 0 / 1 を返す。O(n)
  - 非メンバ　`BigInt operator+(const BigInt& a, const BigInt& b)`<br>四則 + − * / %（商は 0 方向へ丸め、余りは被除数の符号）。加減 O(n + m)、乗算 O(nm)（大きいと Karatsuba O(n^1.59)）、除算 O(m(n − m + 1))
  - 非メンバ　`std::pair<BigInt, BigInt> divmod(const BigInt& a, const BigInt& b)`<br>商と余り {a / b, a % b}（0 方向へ丸め、余りは被除数の符号）を 1 回の除算で返す。O(m(n − m + 1))

## math/combinatorics.hpp

MOD-03 逆元の一括計算 / MOD-04 階乗・逆階乗・二項係数 / MOD-05 順列数・重複組合せ・多項係数

```cpp
#include "math/combinatorics.hpp"
```

- `template <typename mint> std::vector<mint> batch_inverse(const std::vector<mint>& a)`<br>各要素の逆元をまとめて返す（すべて可逆）。O(n + log mod)
- **Factorials**　`template <typename mint = modint998244353> struct Factorials`<br>階乗・逆階乗の表と二項係数（N < 法、法は素数）
  - `explicit Factorials(int N)`<br>0..N の表を作る。O(N + log p)
  - `int max_n() const`<br>表の上限 N を返す。O(1)
  - `mint fact(int n) const`<br>n! を返す。O(1)
  - `mint inv_fact(int n) const`<br>1 / n! を返す。O(1)
  - `mint inv(int n) const`<br>1 / n（n >= 1）を返す。O(1)
  - `mint C(int n, int k) const`<br>二項係数 C(n, k)（範囲外は 0）を返す。O(1)
  - `mint P(int n, int k) const`<br>順列の数 P(n, k) を返す。O(1)
  - `mint H(int n, int k) const`<br>重複組合せ H(n, k) = C(n + k − 1, k) を返す。O(1)
  - `mint multinomial(const std::vector<int>& cnt) const`<br>多項係数 (Σcnt)! / Π cnt! を返す。O(|cnt|)
- `template <typename mint = modint998244353> mint binom_large_n(long long n, long long k)`<br>n が大きく k が小さい C(n, k) を返す。O(k + log p)
- **Lucas**　`struct Lucas`<br>小さい素数 p を法とする二項係数（Lucas の定理）
  - `explicit Lucas(int p_)`<br>素数 p の表を作る。O(p²)
  - `int operator()(long long n, long long k) const`<br>C(n, k) mod p を返す。O(log_p n)
- `long long binom_table_mod(int n, int k, long long m = 998244353)`<br>任意の法 m（合成数可）で C(n, k) を返す。O(n(k + 1))
- `template <typename mint = modint998244353> std::vector<mint> catalan(int n)`<br>Catalan 数 C_0..C_n を返す（法は任意）。O(n²)
- `template <typename mint = modint998244353> std::vector<mint> derangements(int n)`<br>完全順列の数 D_0..D_n を返す（法は任意）。O(n)
- `template <typename mint = modint998244353> std::vector<std::vector<mint>> stirling1(int n, int k)`<br>符号なし第一種 Stirling 数の表 [0..n][0..k] を返す。O(n(k + 1))
- `template <typename mint = modint998244353> std::vector<std::vector<mint>> stirling2(int n, int k)`<br>第二種 Stirling 数の表 [0..n][0..k] を返す。O(n(k + 1))
- `template <typename mint = modint998244353> std::vector<mint> bell(int n)`<br>Bell 数 B_0..B_n を返す（法は任意）。O(n²)
- `template <typename mint = modint998244353> std::vector<mint> partitions(int n)`<br>分割数 p(0)..p(n) を返す（法は任意）。O(n²)
- `template <typename mint = modint998244353> mint power_sum(long long N, int k)`<br>1^k + … + N^k を返す（法は素数）。O(k log k)（法が小さいと O(p log k)）
- `template <typename T = long long, typename F> T inclusion_exclusion(int k, F f)`<br>f(mask)（mask の条件をすべて満たす個数）から、少なくとも 1 つ満たす個数を包除原理で返す。O(2^k 回の評価)
- `template <typename T> T burnside(const std::vector<T>& fixed)`<br>各群元で固定される数の平均（Burnside の補題で同値類の数）を返す。O(|G|)

## math/convolution.hpp

CONV-01 NTT 畳み込み / CONV-02 整数畳み込み / CONV-03 任意 mod 畳み込み / CONV-04 実数 FFT

```cpp
#include "math/convolution.hpp"
```

- `std::vector<long long> convolution_ll(const std::vector<long long>& a, const std::vector<long long>& b)`<br>long long 列の積を正確に返す（3 素数 NTT と CRT、各係数が long long に収まること）。O(L log L)
- 列挙　`enum class ConvRoute { empty, zero, naive, single, crt, unsupported }`<br>convolution_mod が選ぶ計算方法
- `ConvRoute convolution_mod_route(std::size_t n, std::size_t m, long long mod)`<br>長さ n, m と法 mod で convolution_mod が使う方法を返す。O(1)
- `std::vector<long long> convolution_mod(const std::vector<long long>& a, const std::vector<long long>& b, long long m = 998244353)`<br>任意の法 m（1 <= m < 2^31）で列の積を返す（入力は負でも可）。O(L log L)
- `void fft(std::vector<std::complex<double>>& a, bool inverse)`<br>複素数列（長さ 2 冪）を FFT する（inverse なら逆変換で 1/n 倍）。O(n log n)
- `std::vector<double> convolution_double(const std::vector<double>& a, const std::vector<double>& b)`<br>実数列の積を FFT で返す（誤差あり）。O(L log L)
- `template <typename T> std::vector<T> cyclic_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>長さ n の巡回畳み込みを返す（mint は NTT、long long は convolution_ll）。O(n log n)
- **OnlineConvolution**　`template <typename mint = modint998244353> struct OnlineConvolution`<br>係数が 1 つずつ届く 2 列の積を順に求める（オンライン畳み込み）
  - `mint push(mint x, mint y)`<br>a_i, b_i を加え、積の i 次の係数を返す。合計 O(n log² n)

## math/euclid.hpp

INT-16〜24 gcd・lcm・商余り・列の gcd・逆元・一次合同式・個数・不定方程式・剰余べき（負数・型推論・BigInt 対応）

```cpp
#include "math/euclid.hpp"
```

名前空間 `amentorimaru::euclid`

- **ExtGcd**　`template <typename T> struct ExtGcd`<br>ext_gcd の結果 {g, x, y}（ax + by = g、g ≥ 0）
- **QuotRem**　`template <typename T> struct QuotRem`<br>divmod の結果 {q, r}（a = bq + r）
- **Congruence**　`template <typename T> struct Congruence`<br>合同式の全解 x = x0 + k·period（0 ≤ x0 < period）
- **LinearSolution**　`template <typename T> struct LinearSolution`<br>ax + by = c の一般解 x = x0 + t·dx、y = y0 − t·dy
- `template <typename R = void, typename A, typename B> auto gcd(const A& a, const B& b)`<br>最大公約数（非負、gcd(0, 0) = 0）を返す。O(log U)
- `template <typename R = void, typename A, typename B> bool coprime(const A& a, const B& b)`<br>gcd(a, b) = 1 か。O(log U)
- `template <typename R = void, typename A, typename B> auto lcm(const A& a, const B& b)`<br>最小公倍数（非負、片方が 0 なら 0）を返す。結果が型に収まること（assert）。O(log U)
- `template <typename R = void, typename A, typename B> auto checked_lcm(const A& a, const B& b)`<br>最小公倍数が上限 limit（省略時は戻り値の型の最大値、BigInt は無制限）以下ならその値、超えれば nullopt を返す。O(log U)
- `template <typename R = void, typename A, typename B> ExtGcd<detail::select_t<R, A, B>> ext_gcd(const A& a, const B& b)`<br>ax + by = g = gcd(a, b) となる {g, x, y} を返す（負数可、両方 0 は {0, 0, 0}）。O(log U)
- `template <typename R = void, typename A, typename B> QuotRem<detail::select_t<R, A, B>> divmod(const A& a, const B& b)`<br>商（0 方向に丸める）と余り（符号は 0 か a と同じ）を返す（b != 0）。O(1)
- `template <typename R = void, typename A, typename B> QuotRem<detail::select_t<R, A, B>> divmod_euclid(const A& a, const B& b)`<br>a = bq + r、0 ≤ r < |b| となる {q, r} を返す（b != 0）。O(1)
- `template <typename R = void, typename A, typename B> auto floor_div(const A& a, const B& b)`<br>⌊a / b⌋ を返す（b != 0）。O(1)
- `template <typename R = void, typename A, typename B> auto ceil_div(const A& a, const B& b)`<br>⌈a / b⌉ を返す（b != 0）。O(1)
- `template <typename R = void, typename A, typename B> auto safe_mod(const A& a, const B& m)`<br>a mod m を [0, m) で返す（m > 0）。O(1)
- `template <typename R = void, typename V = detail::elem_default_t<R>> auto gcd_all(const std::vector<V>& v)`<br>列の最大公約数を返す（空列は 0）。O(n log U)
- `template <typename R = void, typename V = detail::elem_default_t<R>> auto lcm_all(const std::vector<V>& v)`<br>列の最小公倍数を返す（空列は 1、0 を含めば 0）。結果が型に収まること（assert）。O(n log U)
- `template <typename R = void, typename V = detail::elem_default_t<R>, typename L = long long> auto checked_lcm_all(const std::vector<V>& v, const L& limit)`<br>列の最小公倍数が上限以下ならその値、超えれば nullopt を返す（0 を含めば 0、空列は 1。空列で上限 0 は nullopt）。O(n log U)
- `template <typename R = void, typename V = detail::elem_default_t<R>> auto gcd_except_each(const std::vector<V>& v)`<br>各 i について v[i] だけを除いた gcd の列を返す（1 要素なら [0]）。O(n log U)
- `template <typename R = void, typename A, typename B = long long> std::optional<detail::select_t<R, A, B>> inv_mod(const A& a, const B& m = 998244353)`<br>ax ≡ 1 (mod m) の最小非負解を返す（無ければ nullopt、m = 1 は 0）。m > 0、省略時 998244353。O(log U)
- `template <typename R = void, typename A, typename B, typename C> std::optional<Congruence<detail::select_t<R, A, B, C>>> linear_congruence(const A& a, const B& b, const C& m)`<br>ax ≡ b (mod m) の全解 {x0, period}（x = x0 + k·period）を返す（無ければ nullopt）。m > 0。O(log U)
- `template <typename R0 = void, typename A, typename B, typename C, typename D> detail::select_t<R0, A, B, C, D> count_congruent(const A& L, const B& R, const C& r, const D& m)`<br>閉区間 [L, R] で x ≡ r (mod m) となる x の個数を返す（m > 0、L > R は 0）。O(1)
- `template <typename R = void, typename A, typename B, typename C, typename X1, typename X2, typename Y1, typename Y2> detail::select_t<R, A, B, C, X1, X2, Y1, Y2> count_diophantine(const A& a, const B& b, const C& c, const X1& xl, const X2& xr, const Y1& yl, const Y2& yr)`<br>ax + by = c を満たす整数点 (x, y) を [xl, xr] × [yl, yr] で数える（係数は負や 0 も可）。O(log U)
- `template <typename R = void, typename A, typename E, typename B = long long> detail::select_t<R, A, B> pow_mod(const A& a, const E& e, const B& m = 998244353)`<br>a^e mod m の最小非負剰余を返す（e ≥ 0、m > 0、省略時 998244353。0^0 = 1 mod m）。O(log(e + 2)) 回の剰余乗算
- `template <typename R = void, typename A, typename B, typename C> std::optional<LinearSolution<detail::select_t<R, A, B, C>>> linear_diophantine(const A& a, const B& b, const C& c)`<br>ax + by = c（a, b > 0）の一般解 {x0, y0, dx, dy}（0 ≤ x0 < dx）を返す（無ければ nullopt）。O(log U)
- `template <typename R = void, typename A = detail::elem_default_t<R>, typename B = A> std::optional<std::pair<detail::select_t<R, A, B>, detail::select_t<R, A, B>>> crt(const std::vector<A>& r, const std::vector<B>& m)`<br>x ≡ r[i] (mod m[i]) をまとめた {x, lcm}（0 ≤ x < lcm）を返す（矛盾なら nullopt、空は {0, 1}）。法は互いに素でなくてよい。O(q log U)

## math/euclid_bigint.hpp

INT-16〜24・INT-01・02・07〜09 の多倍長版：math/euclid.hpp の関数を BigInt でも使えるようにする。

```cpp
#include "math/euclid_bigint.hpp"
```

（直接使う宣言なし。ほかのヘッダが内部で使う）

## math/fps.hpp

FPS-01 多項式の四則演算と剰余 / FPS-02 微分・積分 / FPS-03 逆数 / FPS-04 log・exp / FPS-05 整数乗

```cpp
#include "math/fps.hpp"
```

- `template <typename T> std::vector<T> poly_add(std::vector<T> a, const std::vector<T>& b)`<br>多項式の和を返す。O(n)
- `template <typename T> std::vector<T> poly_sub(std::vector<T> a, const std::vector<T>& b)`<br>多項式の差を返す。O(n)
- `template <typename T> std::vector<T> poly_mul(const std::vector<T>& a, const std::vector<T>& b)`<br>多項式の積を返す（modint は NTT か任意 mod 畳み込み、それ以外は素朴法）。O(M(n))
- `template <typename T> std::pair<std::vector<T>, std::vector<T>> poly_divmod(std::vector<T> a, std::vector<T> b)`<br>{商, 余り} を返す（b の最高次は非零、末尾の 0 は落とす）。O(M(n))
- `template <typename T> std::vector<T> poly_div(const std::vector<T>& a, const std::vector<T>& b)`<br>商を返す。O(M(n))
- `template <typename T> std::vector<T> poly_mod(const std::vector<T>& a, const std::vector<T>& b)`<br>余りを返す。O(M(n))
- `template <typename T> std::vector<T> fps_derivative(const std::vector<T>& f)`<br>微分を返す。O(n)
- `template <typename T> std::vector<T> fps_integral(const std::vector<T>& f)`<br>積分（定数項 0）を返す。O(n)
- `template <typename T> std::vector<T> fps_inv(const std::vector<T>& f, std::size_t n)`<br>1 / f の先頭 n 項を返す（f[0] は可逆）。O(M(n))
- `template <typename T> std::vector<T> fps_log(const std::vector<T>& f, std::size_t n)`<br>log f の先頭 n 項を返す（f[0] = 1）。O(M(n))
- `template <typename T> std::vector<T> fps_exp(const std::vector<T>& f, std::size_t n)`<br>exp f の先頭 n 項を返す（f[0] = 0）。O(M(n))
- `template <typename T> std::vector<T> fps_pow(const std::vector<T>& f, std::uint64_t k, std::size_t n)`<br>f^k の先頭 n 項を返す（f の先頭の 0 も可）。O(M(n))
- `template <typename T> std::vector<T> fps_sqrt(const std::vector<T>& f, std::size_t n, T s0)`<br>√f の先頭 n 項を返す（s0² = f[0] の s0 を渡す）。O(M(n))
- `template <typename T> std::vector<T> fps_compose(const std::vector<T>& f, const std::vector<T>& g, std::size_t n)`<br>f(g(x)) の先頭 n 項を返す（g[0] = 0）。O(n M(n))
- `template <typename T> std::vector<T> fps_compositional_inverse(const std::vector<T>& f, std::size_t n)`<br>f(g(x)) = x となる g の先頭 n 項を返す（f[0] = 0、f[1] は可逆）。O(n M(n))
- `template <typename T> std::vector<T> taylor_shift(const std::vector<T>& f, T c)`<br>f(x + c) の係数を返す。O(n²)
- `template <typename T> std::vector<T> multipoint_eval(const std::vector<T>& f, const std::vector<T>& xs)`<br>各 xs[i] での f の値を返す。O(M(n) log n)
- `template <typename T> std::vector<T> interpolate(const std::vector<T>& xs, const std::vector<T>& ys)`<br>点 (xs[i], ys[i]) を通る次数 n 未満の多項式を返す。O(n²)
- `template <typename T> T lagrange_equally_spaced(const std::vector<T>& ys, T x)`<br>f(0..n−1) = ys の補間多項式の f(x) を返す。O(n + log mod)
- `template <typename T> std::vector<std::vector<T>> finite_differences(const std::vector<T>& ys)`<br>有限差分の表 d[k][i] を返す。O(n²)
- `template <typename T> T kitamasa(const std::vector<T>& c, const std::vector<T>& a, std::uint64_t n)`<br>a[i] = Σ c[j] a[i−1−j] の a[n] を返す。O(k² log n)
- `template <typename T> T bostan_mori(std::vector<T> P, std::vector<T> Q, std::uint64_t n)`<br>[x^n] P(x) / Q(x) を返す（Q[0] は可逆）。O(M(k) log n)
- `template <typename T> std::vector<T> berlekamp_massey(const std::vector<T>& s)`<br>列 s に合う最短の線形漸化式の係数 c を返す。O(n²)

## math/fraction.hpp

INT-13 有理数（分数）Fraction<T>

```cpp
#include "math/fraction.hpp"
```

- **Fraction**　`template <typename T = long long> struct Fraction`<br>有理数（分母が正の既約分数）。T は int・long long・__int128
  - メンバ　`T num = 0, den = 1`<br>分子と分母（den > 0、既約）
  - `Fraction() = default`<br>0 を作る
  - `Fraction(T n)`<br>整数 n を作る（暗黙変換）。O(1)
  - `Fraction(T n, T d)`<br>n / d（d != 0）を約分して作る。O(log)
  - `void normalize()`<br>num・den を直接書き換えた後に既約に戻す。O(log)
  - `Fraction inv() const`<br>逆数を返す（0 は不可。分子が T の最小値なら表せないので assert）。O(1)
  - `int sign() const`<br>符号 −1 / 0 / 1 を返す。O(1)
  - `T floor() const`<br>⌊x⌋ を返す。O(1)
  - `T ceil() const`<br>⌈x⌉ を返す。O(1)
  - `T round_half_up() const`<br>最も近い整数（半分は大きい側）を返す。O(1)
  - `template <typename F> F to() const`<br>浮動小数点型 F に変換する。O(1)
  - 非メンバ　`Fraction operator+(const Fraction& a, const Fraction& b)`<br>四則 + − * /（整数と混在可。約分後の結果が T に収まらなければ assert、NDEBUG では収まることが前提）。O(log)
  - 非メンバ　`bool operator==(const Fraction& a, const Fraction& b)`<br>比較 == != < <= > >=（丸めない）。O(1)（__int128 は O(log)）
  - 非メンバ　`Fraction abs(const Fraction& a)`<br>絶対値を返す（分子が T の最小値なら表せないので assert）。O(1)
  - 非メンバ　`Fraction pow(Fraction a, long long e)`<br>x^e を返す（e < 0 は逆数のべき。e = LLONG_MIN も可）。O(log |e|)
  - 非メンバ　`Fraction mediant(const Fraction& a, const Fraction& b)`<br>(a.num + b.num) / (a.den + b.den) を返す。O(log)
  - 非メンバ　`int compare(const Fraction& a, const Fraction& b)`<br>a と b を比べて −1 / 0 / 1 を返す。O(1)（__int128 は O(log)）
  - 非メンバ　`std::string to_string(const Fraction& a, bool omit_one = false)`<br>"n/d" の文字列を返す（omit_one なら den = 1 で "n"）
  - 非メンバ　`std::ostream& operator<<(std::ostream& os, const Fraction& a)`<br>"n/d" 形式で書く
  - 非メンバ　`std::istream& operator>>(std::istream& is, Fraction& a)`<br>"n" か "n/d" の 1 語を読む

## math/game.hpp

GAME-01 Grundy 数 / GAME-02 有向グラフ上の勝敗と引き分け / GAME-03 Nim / GAME-04 Misère Nim

```cpp
#include "math/game.hpp"
```

- `std::vector<int> grundy(const std::vector<std::vector<int>>& moves)`<br>有限 DAG の各状態の Grundy 数を返す（moves[v] は v から動ける状態）。O(n + m)
- `std::vector<int> solve_game(const std::vector<std::vector<int>>& moves)`<br>動けなければ負けのゲーム（閉路可）の各状態の勝ち 1・負け −1・引き分け 0 を返す。O(n + m)
- `template <typename T> bool nim_first_wins(const std::vector<T>& piles)`<br>通常 Nim で先手が勝つか。O(n)
- `template <typename T> bool misere_nim_first_wins(const std::vector<T>& piles)`<br>Misère Nim（最後に取ると負け）で先手が勝つか。O(n)
- `template <typename T> T grundy_sum(const std::vector<T>& gs)`<br>不偏ゲームの直和の Grundy 数（xor）を返す。O(n)
- `std::pair<std::uint64_t, std::uint64_t> fibonacci(std::uint64_t k, std::uint64_t m = 998244353)`<br>{F(k) mod m, F(k+1) mod m} を返す。O(log k)
- `template <typename T> T geometric_sum_with_one(T a, T r, std::uint64_t k, T one)`<br>a + ar + … + ar^(k−1) を単位元 one を指定して返す（行列など）。O(log k) 回の乗算
- `template <typename T> T geometric_sum(T a, T r, std::uint64_t k)`<br>a + ar + … + ar^(k−1) を返す（modint など T(1) を持つ型）。O(log k) 回の乗算
- `template <typename A, typename R, typename K, typename M, std::enable_if_t<std::is_integral_v<A>&& std::is_integral_v<R>&& std::is_integral_v<K>&& std::is_integral_v<M>, int>= 0> std::uint64_t geometric_sum(A a_, R r_, K k_, M m_)`<br>整数で a + ar + … + ar^(k−1) mod m を返す（第 4 引数は法、負の a, r 可）。O(log k)
- **LinearFractional**　`template <typename T = long long> struct LinearFractional`<br>一次分数変換 x ↦ (ax + b) / (cx + d)
  - メンバ　`T a, b, c, d`<br>係数
  - `LinearFractional compose(const LinearFractional& g) const`<br>g の後に自分を適用する変換 f(g(x)) を返す。O(1)
- `template <typename T> LinearFractional<T> compose_all(const std::vector<LinearFractional<T>>& fs)`<br>fs[0] を最初に適用する合成を返す。O(n)
- `std::vector<long long> continued_fraction(long long p, long long q)`<br>p / q の連分数展開 [a0; a1, …] を返す。O(log min(p, q))
- `std::vector<std::pair<long long, long long>> convergents(const std::vector<long long>& cf)`<br>連分数から近似分数 {p_k, q_k} の列を返す。O(長さ)

## math/gf2.hpp

MAT-08 GF(2) 行列 / MAT-09 xor 線形基底

```cpp
#include "math/gf2.hpp"
```

- **BitMatrix**　`struct BitMatrix`<br>GF(2) 上の n × m 行列（各行は 64 bit 語の列）
  - `BitMatrix(std::size_t n_, std::size_t m_)`<br>n × m の零行列を作る。O(nm / 64)
  - `bool get(std::size_t i, std::size_t j) const`<br>(i, j) の値を返す。O(1)
  - `void set(std::size_t i, std::size_t j, bool v)`<br>(i, j) を v にする。O(1)
  - `void flip(std::size_t i, std::size_t j)`<br>(i, j) を反転する。O(1)
  - `std::size_t rank() const`<br>階数を返す。O(nm ⌈m / 64⌉)
  - `std::optional<std::pair<std::vector<int>, std::vector<std::vector<int>>>> solve(const std::vector<int>& b) const`<br>a x = b を解き {特殊解, 核の基底} を返す（解なしは nullopt）。O(nm ⌈m / 64⌉)
- **XorBasis**　`template <int B = 64> struct XorBasis`<br>B bit 整数の xor 線形基底
  - `bool insert(U x)`<br>x を加え、独立なら true。O(B)
  - `bool contains(U x) const`<br>x を部分集合の xor で作れるか。O(B)
  - `U max_xor(U x = 0) const`<br>x ^（作れる値）の最大を返す。O(B)
  - `U min_xor(U x) const`<br>x ^（作れる値）の最小を返す。O(B)
  - `int size() const`<br>基底の大きさ（ランク）を返す。O(1)
  - `U count() const`<br>作れる値の個数 2^rank を返す。O(1)
  - `std::optional<U> kth(U k)`<br>作れる値（0 を含む）の小さい方から k 番目（0 始まり）を返す（無ければ nullopt）。O(B)（初回 O(B²)）

## math/integer.hpp

INT-01 符号付き floor_div・ceil_div / INT-02 非負剰余 / INT-03 飽和加算・乗算 / INT-04 整数平方根

```cpp
#include "math/integer.hpp"
```

- `template <typename T> T floor_div(T a, T b)`<br>⌊a / b⌋ を返す（b != 0）。O(1)
- `template <typename T> T ceil_div(T a, T b)`<br>⌈a / b⌉ を返す（b != 0）。O(1)
- `template <typename T> T safe_mod(T a, T m)`<br>a mod m を [0, m) で返す（m > 0）。O(1)
- `u64 sat_add(u64 a, u64 b, u64 cap)`<br>min(a + b, cap) を返す（a, b は非負）。O(1)
- `u64 sat_mul(u64 a, u64 b, u64 cap)`<br>min(a × b, cap) を返す（a, b は非負）。O(1)
- `u64 iroot(u64 x, int k)`<br>r^k <= x の最大の r を返す。O(log x)
- `u64 isqrt(u64 x)`<br>r² <= x の最大の r を返す。O(log x)
- `u64 pow_capped(u64 a, u64 k, u64 cap)`<br>min(a^k, cap) を返す。O(log k)
- `std::tuple<long long, long long, long long> ext_gcd(long long a, long long b)`<br>ax + by = g = gcd(a, b) となる {g, x, y} を返す。O(log min(a, b))
- **Diophantine**　`struct Diophantine`<br>ax + by = c の一般解 x = x0 + t dx、y = y0 − t dy
- `std::optional<Diophantine> linear_diophantine(long long a, long long b, long long c)`<br>ax + by = c（a, b > 0）の一般解を返す（無ければ nullopt）。O(log min(a, b))
- `std::optional<std::pair<long long, long long>> crt(const std::vector<long long>& r, const std::vector<long long>& m)`<br>x ≡ r[i] (mod m[i]) をまとめた {x, lcm} を返す（矛盾なら nullopt）。O(n log)
- `long long floor_sum(long long n, long long m, long long a, long long b)`<br>Σ_{i=0}^{n−1} ⌊(ai + b) / m⌋ を返す。O(log m)
- **QuotientRange**　`struct QuotientRange`<br>⌊n / i⌋ = q となる i の区間 [l, r]
- `std::vector<QuotientRange> quotient_ranges(long long n)`<br>⌊n / i⌋ が一定の区間を i の昇順に返す。O(√n)
- `std::vector<int> to_base(u64 x, int base)`<br>非負の x を base 進の桁列（上位から）にする。O(桁数)
- `u64 from_base(const std::vector<int>& d, int base)`<br>base 進の桁列を整数に戻す。O(桁数)
- 別名　`using Rational = Fraction<long long>`<br>Fraction<long long> の別名

名前空間 `amentorimaru::stern_brocot`

- 別名　`using Path = std::vector<std::pair<char, long long>>`<br>Stern-Brocot 木の道（{'L' か 'R', 回数} の列）
- `Path encode(long long p, long long q)`<br>根 1/1 から既約な p/q への道を返す。O(log max(p, q))
- `std::pair<long long, long long> decode(const Path& path)`<br>道から分数 {p, q} を返す。O(道の長さ)
- `std::optional<std::pair<long long, long long>> ancestor(long long k, long long p, long long q)`<br>p/q の深さ k の祖先を返す（無ければ nullopt）。O(log max(p, q))
- `std::pair<long long, long long> lca(long long a, long long b, long long c, long long d)`<br>a/b と c/d の最小共通祖先を返す。O(log max)
- `std::tuple<long long, long long, long long, long long> range(long long p, long long q)`<br>p/q の部分木の分数の開区間 (a/b, c/d) を返す（1/0 は無限大）。O(log max(p, q))

## math/matrix.hpp

MAT-01 固定長行列と 2×2・3×3 行列式 / MAT-02 動的行列と積 / MAT-03 行列累乗 / MAT-04 行列式 / MAT-05 逆行列

```cpp
#include "math/matrix.hpp"
```

- **FixedMatrix**　`template <typename T, std::size_t N> struct FixedMatrix`<br>N × N の固定長行列（std::array）
  - `std::array<T, N>& operator[](std::size_t i)`<br>i 行目を返す。O(1)
  - `static FixedMatrix identity()`<br>単位行列を返す。O(N²)
  - `FixedMatrix operator*(const FixedMatrix& b) const`<br>行列の積を返す。O(N³)
  - `FixedMatrix pow(std::uint64_t k) const`<br>k 乗を返す。O(N³ log k)
- 別名　`template <std::size_t N, typename T = long long> using StaticMatrix = FixedMatrix<T, N>`<br>FixedMatrix<T, N> の別名（T の既定は long long）
- `template <typename T> T det2(const T& a, const T& b, const T& c, const T& d)`<br>ad − bc を返す。O(1)
- `template <typename T> T det3(const FixedMatrix<T, 3>& m)`<br>3 × 3 の行列式を返す。O(1)
- **Matrix**　`template <typename T = long long> struct Matrix`<br>n × m の動的行列
  - `Matrix(std::size_t n_, std::size_t m_, T init = T())`<br>n × m を init で埋めて作る。O(nm)
  - `explicit Matrix(const std::vector<std::vector<T>>& v)`<br>二次元 vector から作る。O(nm)
  - `std::size_t rows() const`<br>行数を返す。O(1)
  - `std::size_t cols() const`<br>列数を返す。O(1)
  - `std::vector<T>& operator[](std::size_t i)`<br>i 行目を返す。O(1)
  - `static Matrix identity(std::size_t n)`<br>n × n の単位行列を返す。O(n²)
  - `Matrix operator+(const Matrix& b) const`<br>和を返す。O(nm)
  - `Matrix operator-(const Matrix& b) const`<br>差を返す。O(nm)
  - `Matrix operator*(const Matrix& b) const`<br>積を返す（modint は剰余をまとめて取る）。O(nkm)
  - `std::vector<T> mul_vec(const std::vector<T>& v) const`<br>行列とベクトルの積を返す。O(nm)
  - `Matrix pow(std::uint64_t k) const`<br>k 乗を返す（正方）。O(n³ log k)
- 別名　`template <std::uint32_t M = 998244353> using ModMatrix = Matrix<StaticModInt<M>>`<br>Matrix<StaticModInt<M>> の別名
- `template <typename T> std::vector<std::size_t> gaussian_elimination(Matrix<T>& a)`<br>行簡約階段形にし（その場）、主成分のある列の番号を返す（体のみ）。O(nm min(n, m))
- `template <typename T> T determinant(Matrix<T> a)`<br>行列式を返す（体は消去法。整数型は割り算なしで、真の値が T に収まればその値、符号なし型は 2^w を法とした値）。O(n³)
- `template <typename T> std::optional<Matrix<T>> inverse(const Matrix<T>& a)`<br>逆行列を返す（特異なら nullopt、体のみ）。O(n³)
- `template <typename T> std::optional<std::pair<std::vector<T>, std::vector<std::vector<T>>>> solve_linear(const Matrix<T>& a, const std::vector<T>& b)`<br>a x = b を解き {特殊解, 核の基底} を返す（解なしは nullopt、体のみ）。O(nm min(n, m))
- `template <typename T> std::size_t matrix_rank(Matrix<T> a)`<br>階数を返す（体のみ）。O(nm min(n, m))
- `template <typename T> std::vector<std::vector<T>> kernel_basis(const Matrix<T>& a)`<br>a x = 0 の解空間の基底を返す（体のみ）。O(nm min(n, m))
- `template <typename T> std::vector<T> characteristic_polynomial(Matrix<T> a)`<br>特性多項式 det(xI − a) の係数（添字が次数）を返す（体のみ）。O(n³)
- **SparseMatrix**　`template <typename T = long long> struct SparseMatrix`<br>疎行列（ベクトルとの積用）
  - `SparseMatrix(std::size_t n_, std::size_t m_)`<br>n × m の零行列を作る
  - `void add(std::size_t i, std::size_t j, T v)`<br>(i, j) に v を加える（同じ位置は和）。O(1)
  - `std::vector<T> mul(const std::vector<T>& v)`<br>行列とベクトルの積を返す。O(n + 非零数)
- `template <typename T, typename Add, typename Mul> std::vector<std::vector<T>> semiring_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b, Add add, Mul mul, T zero)`<br>半環上の行列積 ⊕_k a[i][k] ⊗ b[k][j] を返す。O(n³)
- `template <typename T> std::vector<std::vector<T>> min_plus_mul(const std::vector<std::vector<T>>& a, const std::vector<std::vector<T>>& b)`<br>(min, +) の行列積を返す（max() を ∞ として扱う）。O(n³)
- **Affine2D**　`template <typename T = long long> struct Affine2D`<br>3 × 3 同次座標による平面のアフィン変換
  - `static Affine2D translate(T dx, T dy)`<br>平行移動を返す。O(1)
  - `static Affine2D scale(T sx, T sy)`<br>拡大縮小を返す。O(1)
  - `static Affine2D rotate(T theta)`<br>角 theta の回転を返す（浮動小数点）。O(1)
  - `static Affine2D rotate90()`<br>反時計回り 90° の回転を返す。O(1)
  - `static Affine2D reflect_x()`<br>x 軸に関する反転を返す。O(1)
  - `Affine2D then(const Affine2D& g) const`<br>自分の後に g を適用する変換を返す。O(1)
  - `std::pair<T, T> apply(T x, T y) const`<br>点 (x, y) を変換した座標を返す。O(1)

## math/modint.hpp

MOD-01 固定 modint / MOD-02 任意 modint

```cpp
#include "math/modint.hpp"
```

- **ModIntBase**　`template <typename Derived> struct ModIntBase`<br>StaticModInt・DynamicModInt に共通の演算
  - `static Derived raw(u32 x)`<br>値 x（0 <= x < 法）をそのまま持つ要素を作る。O(1)
  - `u32 val() const`<br>値（0 以上 法未満）を返す。O(1)
  - `Derived& operator+=(const Derived& b)`<br>四則 + − * / と複合代入（除算は O(log mod)、他は O(1)）
  - `Derived operator-() const`<br>単項 − と +、前置 ++・−−。O(1)
  - 非メンバ　`bool operator==(const Derived& a, const Derived& b)`<br>比較 == !=。O(1)
  - `Derived pow(u64 k) const`<br>k 乗を返す。O(log k)
  - `Derived inv() const`<br>逆元を返す（値と法が互いに素であること）。O(log mod)
  - 非メンバ　`std::ostream& operator<<(std::ostream& os, const Derived& x)`<br>値を書く
  - 非メンバ　`std::istream& operator>>(std::istream& is, Derived& x)`<br>整数を読む（負も可）
- **StaticModInt**　`template <std::uint32_t M = 998244353> struct StaticModInt : ModIntBase<StaticModInt<M>>`<br>コンパイル時に決まる法 M（1 <= M < 2^31）の剰余環
  - `static std::uint32_t mod()`<br>法を返す。O(1)
  - `StaticModInt(long long x)`<br>long long（負も可）から作る（暗黙変換）。O(1)
- **DynamicModInt**　`template <int ID> struct DynamicModInt : ModIntBase<DynamicModInt<ID>>`<br>実行時に決める法の剰余環（ID ごとに別の法）
  - `static std::uint32_t mod()`<br>法を返す。O(1)
  - `static void set_mod(long long m)`<br>法を m（1 <= m < 2^31）にする（使う前に呼ぶ）。O(1)
  - `DynamicModInt(long long x)`<br>long long（負も可）から作る（暗黙変換）。O(1)
- 別名　`using modint998244353 = StaticModInt<998244353>`<br>法 998244353 の modint
- 別名　`using modint1000000007 = StaticModInt<1000000007>`<br>法 1000000007 の modint
- 別名　`using modint754974721 = StaticModInt<754974721>`<br>NTT 用の法の modint（以下同様）
- 別名　`using modint167772161 = StaticModInt<167772161>`<br>NTT 用の法の modint
- 別名　`using modint469762049 = StaticModInt<469762049>`<br>NTT 用の法の modint
- 別名　`using modint924844033 = StaticModInt<924844033>`<br>NTT 用の法の modint
- 別名　`using modint1012924417 = StaticModInt<1012924417>`<br>NTT 用の法の modint
- 別名　`using modint1004535809 = StaticModInt<1004535809>`<br>NTT 用の法の modint
- 別名　`using modint880803841 = StaticModInt<880803841>`<br>NTT 用の法の modint
- 別名　`using modint943718401 = StaticModInt<943718401>`<br>NTT 用の法の modint
- 別名　`using modint120586241 = StaticModInt<120586241>`<br>NTT 用の法の modint
- 別名　`using modint1224736769 = StaticModInt<1224736769>`<br>NTT 用の法の modint
- 別名　`using modint2013265921 = StaticModInt<2013265921>`<br>NTT 用の法の modint
- 別名　`using modint1000000009 = StaticModInt<1000000009>`<br>法 1000000009 の modint
- 別名　`using modint = DynamicModInt<-1>`<br>実行時の法の modint（set_mod で法を決める）

## math/ntt.hpp

CONV-01 NTT 畳み込み（単一法）。3 素数の復元（convolution_ll・convolution_mod）や実数 FFT は convolution.hpp。

```cpp
#include "math/ntt.hpp"
```

- `bool ntt_result_length_ok(std::size_t n, std::size_t m)`<br>長さ n と m の積の結果長が size_t で表せるか。O(1)
- `std::size_t ntt_length(std::size_t n, std::size_t m)`<br>長さ n, m の積に必要な変換長（2 冪）を返す（空や表せなければ 0）。O(log L)
- `template <typename mint> bool ntt_supports_mint(std::size_t L)`<br>その modint の法で変換長 L の NTT ができるか。O(log)
- `template <typename mint> void ntt(std::vector<mint>& a, bool inverse)`<br>modint の列をその場で NTT する（長さは 2 冪、inverse なら逆変換で 1/n 倍）。O(n log n)
- `bool ntt_use_avx2(bool on)`<br>AVX2 版の利用を切り替え、切り替え後の状態を返す。O(1)
- `template <typename mint> std::vector<mint> convolution(std::vector<mint> a, std::vector<mint> b)`<br>modint の列の積を返す（短い側 40 以下は素朴法、他は NTT）。O(L log L)
- `template <std::uint32_t P = 998244353> bool convolution_ntt_supported(std::size_t n, std::size_t m)`<br>convolution_ntt<P> が長さ n, m で使えるか。O(1)
- `template <std::uint32_t P = 998244353> std::vector<long long> convolution_ntt(const std::vector<long long>& a, const std::vector<long long>& b)`<br>long long の 2 列の積を mod P で返す（入力は負でも可）。O(L log L)

## math/ntt_avx2.hpp

CONV-01 の内部処理：法 998244353 専用の AVX2 変換（ntt.hpp から include。単独では使わない）。

```cpp
#include "math/ntt_avx2.hpp"
```

（直接使う宣言なし。ほかのヘッダが内部で使う）

## math/ntt_primes.hpp

CONV-01 NTT 用の法と原始根の定数表（C++17 の inline constexpr）

```cpp
#include "math/ntt_primes.hpp"
```

- **NttPrimeInfo**　`struct NttPrimeInfo`<br>NTT 用の法の情報 {p, 原始根 g, 2 の指数 k, 位数 2^k の根}
- 変数　`int ntt_registered_count = 12`<br>表のうち NTT 用の法の個数（12）
- `int ntt_table_index(std::uint32_t P)`<br>法 P の表の添字を返す（無ければ −1）。O(表の大きさ)
- `int ntt_max_log(std::uint32_t P)`<br>法 P で扱える最大の log2(変換長) を返す（素数でなければ −1）。O(√P)（表の法は O(1)）
- `bool ntt_supports(std::uint32_t P, std::size_t L)`<br>法 P で変換長 L の NTT ができるか。O(√P)（表の法は O(1)）
- **ntt_traits**　`template <std::uint32_t P> struct ntt_traits`<br>コンパイル時の法 P の NTT 情報（is_prime・primitive_root・max_log・root）
  - メンバ　`static bool is_prime = known || ntt_detail::is_prime_u32(P)`<br>P が素数か
  - メンバ　`static int max_log = known ? ntt_prime_table[index<0 ? 0 : index].k : is_prime ? ntt_detail::two_exponent(P - 1): -1`<br>変換長の上限の log2（素数でなければ −1）
  - メンバ　`static std::uint32_t primitive_root = known ? ntt_prime_table[index<0 ? 0 : index].g : is_prime ? ntt_detail::find_primitive_root(P): 0`<br>原始根（素数でなければ 0）
  - メンバ　`static std::uint32_t root = known ? ntt_prime_table[index<0 ? 0 : index].root : is_prime ? ntt_detail::pow_mod(primitive_root, (P - 1)>> max_log, P): 0`<br>位数 2^max_log の根
  - `static bool supports_length(std::size_t L)`<br>変換長 L（2 冪）に対応するか。O(1)

## math/numeric.hpp

NUM-01 誤差付き比較 / NUM-02 Kahan 加算 / NUM-03 Simpson 積分 / NUM-04 Newton 法 / NUM-05 オンライン平均と分散

```cpp
#include "math/numeric.hpp"
```

- `bool approx_equal(double a, double b, double abs_eps = 1e-9, double rel_eps = 1e-9)`<br>|a − b| <= max(abs_eps, rel_eps × max(|a|, |b|)) か。O(1)
- `int sign(double x, double eps = 1e-9)`<br>誤差 eps で 0 とみなした符号 −1 / 0 / 1 を返す。O(1)
- **KahanSum**　`struct KahanSum`<br>補償付き（Kahan）の和
  - `void add(double x)`<br>x を足す。O(1)
  - `double value() const`<br>和を返す。O(1)
- `double kahan_sum(const std::vector<double>& v)`<br>列の補償付きの和を返す。O(n)
- `template <typename F> double simpson(F f, double a, double b, int n)`<br>[a, b] を偶数 n 等分した Simpson 公式の積分値を返す。O(n) 回の評価
- `template <typename F, typename D> std::optional<double> newton(F f, D df, double x0, int iter = 100, double tol = 1e-12)`<br>Newton 法で f(x) = 0 の近似解を返す（失敗なら nullopt）。最大 iter 回の評価
- **RunningStats**　`struct RunningStats`<br>オンラインの平均・分散（Welford 法）
  - `void add(double x)`<br>x を加える。O(1)
  - `long long count() const`<br>個数を返す。O(1)
  - `double mean() const`<br>平均を返す。O(1)
  - `double variance() const`<br>母分散を返す。O(1)
  - `double sample_variance() const`<br>不偏分散を返す（2 個以上）。O(1)
- `std::pair<double, double> linear_regression(const std::vector<double>& xs, const std::vector<double>& ys)`<br>最小二乗の直線 {傾き, 切片} を返す。O(n)
- `std::vector<double> least_squares(std::vector<std::vector<double>> A, std::vector<double> y)`<br>|A c − y|² を最小にする c を返す（n >= d、列フルランク）。O(n d²)
- `std::vector<double> convolve_distribution(const std::vector<double>& p, const std::vector<double>& q)`<br>独立な X + Y の分布を返す（p[i] = P(X = i)）。O(nm)

## math/prime.hpp

PRIME-01 素数列挙 / PRIME-02 最小素因数表 / PRIME-03 区間篩 / PRIME-04 試し割り / PRIME-05 約数列挙

```cpp
#include "math/prime.hpp"
```

- `std::vector<int> primes_up_to(int n)`<br>n 以下の素数を返す。O(n log log n)
- **LinearSieve**　`struct LinearSieve`<br>線形篩（最小素因数・素数・φ・μ の表）
  - メンバ　`std::vector<int> spf, primes, phi, mu`<br>最小素因数 spf、素数の列 primes、Euler の φ、Möbius の μ の表
  - `explicit LinearSieve(int n_)`<br>0..n の表を作る。O(n)
  - `std::vector<std::pair<int, int>> factorize(int x) const`<br>x <= n を {素数, 指数} の昇順に素因数分解する。O(log x)
- `std::vector<long long> segment_sieve(long long L, long long R)`<br>閉区間 [L, R] の素数を返す。O(√R + (R − L) log log R)
- `std::vector<std::pair<u64, int>> factorize(u64 x)`<br>x を試し割りで素因数分解する。O(√x)
- `std::vector<u64> divisors(u64 x)`<br>x の正の約数を昇順に返す。O(√x)
- `std::pair<std::vector<int>, std::vector<long long>> divisor_tables(int n)`<br>0..n の約数の {個数, 和} の表を返す。O(n log n)
- **PrimeCounter**　`struct PrimeCounter`<br>x 以下の素数の個数（x <= n）を表で答える
  - `explicit PrimeCounter(int n)`<br>0..n の表を作る。O(n log log n)
  - `int operator()(int x) const`<br>x 以下の素数の個数を返す。O(1)
- `long long prime_pi(long long n)`<br>n 以下の素数の個数 π(n) を返す（10^11 程度まで）。O(n^(3/4) / log n)
- `template <typename T = long long, typename F> T multiplicative_sum(int n, F f)`<br>素数冪での値 f(p, e, p^e) で決まる乗法的関数の 1..n の和を返す。O(n)
- `long long coprime_count(u64 x, long long N)`<br>1..N のうち x と互いに素な個数を返す。O(√x + 2^k)

## math/set_function.hpp

CONV-07 部分集合・上位集合ゼータ変換と逆変換 / CONV-08 AND・OR 畳み込み / CONV-09 XOR 畳み込み

```cpp
#include "math/set_function.hpp"
```

- `template <typename T> std::vector<T> subset_zeta(std::vector<T> a)`<br>b[S] = Σ_{T ⊆ S} a[T] を返す。O(k 2^k)
- `template <typename T> std::vector<T> subset_mobius(std::vector<T> a)`<br>subset_zeta の逆変換を返す。O(k 2^k)
- `template <typename T> std::vector<T> superset_zeta(std::vector<T> a)`<br>b[S] = Σ_{T ⊇ S} a[T] を返す。O(k 2^k)
- `template <typename T> std::vector<T> superset_mobius(std::vector<T> a)`<br>superset_zeta の逆変換を返す。O(k 2^k)
- `template <typename T> std::vector<T> or_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[S] = Σ_{T ∪ U = S} a[T] b[U] を返す。O(k 2^k)
- `template <typename T> std::vector<T> and_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[S] = Σ_{T ∩ U = S} a[T] b[U] を返す。O(k 2^k)
- `template <typename T> std::vector<T> walsh_hadamard(std::vector<T> a, bool inverse)`<br>Walsh–Hadamard 変換を返す（inverse なら 2^k で割る）。O(k 2^k)
- `template <typename T> std::vector<T> xor_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[S] = Σ_{T ^ U = S} a[T] b[U] を返す。O(k 2^k)
- `template <typename T> std::vector<T> subset_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[S] = Σ_{T ⊆ S} a[T] b[S \ T] を返す。O(k² 2^k)
- `template <typename T> std::vector<T> divisor_zeta(std::vector<T> a)`<br>b[n] = Σ_{d | n} a[d] を返す。O(n log log n)
- `template <typename T> std::vector<T> divisor_mobius(std::vector<T> a)`<br>divisor_zeta の逆変換を返す。O(n log log n)
- `template <typename T> std::vector<T> multiple_zeta(std::vector<T> a)`<br>b[d] = Σ_{d | n} a[n] を返す。O(n log log n)
- `template <typename T> std::vector<T> multiple_mobius(std::vector<T> a)`<br>multiple_zeta の逆変換を返す。O(n log log n)
- `template <typename T> std::vector<T> gcd_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[k] = Σ_{gcd(i, j) = k} a[i] b[j] を返す。O(n log log n)
- `template <typename T> std::vector<T> lcm_convolution(const std::vector<T>& a, const std::vector<T>& b)`<br>c[k] = Σ_{lcm(i, j) = k} a[i] b[j]（k <= n）を返す。O(n log log n)
