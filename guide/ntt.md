# 畳み込みで法を選ぶ

## 3 素数を使う理由

長さ n と m の列を掛けると、出力は n+m−1 個。通常の 2 冪長 NTT は、この個数以上で最小の 2 冪 L にゼロ埋めする。法が素数 P のとき、L が P−1 を割り切ればその法で直接変換できる。

- 998244353−1 = 119 × 2²³。長さ 2²³ までの変換を直接行える。
- 1000000007−1 = 500000003 × 2。長さ 4 以上の 2 冪長 NTT には対応しない。

後者でも、別の素数で計算した余りを組み合わせれば元の係数を求められる。例えば 23 は 5 で割ると 3、7 で割ると 2。係数が 0 以上 35 未満だと分かっていれば、この組に対応するのは 23 だけ。これが中国剰余定理（CRT）を使う理由。

現行の [crt3](../cpp/include/math/convolution.hpp) は下表の ★ 3 個で畳み込み、Garner 法で余りを組み合わせる。積は約 5.95×10²⁵。任意法版では入力を目標の法で非負に正規化し、畳み込み係数がこの積未満なら一意に復元できる。整数版では正負を考慮し、結果が long long に収まることが前提。3 個という数はこの実装で必要な復元範囲から選ばれている。

## NTT 用に事前登録する 12 素数

[ACL の原始根表](https://github.com/atcoder/ac-library/blob/master/atcoder/internal_math.hpp) の 4 法、[maspy の NTT 設定](https://github.com/maspypy/library/blob/60a0710658c0df15deba17af838f986819ba1085/mod/modint.hpp#L67) にある法、下記の出題例、既存の長い変換用の候補を合わせた。並びは用途別。★ は現在の CRT で用いる 3 法。

P−1 = q × 2^k とし、q は奇数。g は素数 P の原始根、ω は g^q mod P。表の数値は独立に計算した。原始根は複数あり、別のライブラリと ω が異なっても正しい場合がある。

| 素数 P | q | k | 原始根 g | 最大長用の根 ω | 主な用途・選定理由 |
|---:|---:|---:|---:|---:|---|
| 998244353 | 119 | 23 | 3 | 15311432 | 既定、ACL、Library Checker |
| 754974721 | 45 | 24 | 11 | 739831874 | ★ ACL |
| 167772161 | 5 | 25 | 3 | 243 | ★ ACL |
| 469762049 | 7 | 26 | 3 | 2187 | ★ ACL |
| 924844033 | 441 | 21 | 5 | 44009197 | AtCoder AGC005 D・F |
| 1012924417 | 483 | 21 | 5 | 673144645 | yukicoder No.963、maspy |
| 1004535809 | 479 | 21 | 3 | 702606812 | maspy |
| 880803841 | 105 | 23 | 26 | 273508579 | maspy |
| 943718401 | 225 | 22 | 7 | 754500478 | maspy |
| 120586241 | 115 | 20 | 6 | 57539930 | maspy |
| 1224736769 | 73 | 24 | 3 | 1098543633 | 2^24 対応の別の法 |
| 2013265921 | 15 | 27 | 31 | 440564289 | この表で最長の 2^27 対応 |

### 原始根と回転因子を区別する

- g の位数は P−1。ω の位数は 2^k。例えば 998244353 なら g=3、ω=15311432。長さ 8 の変換では ω を 2^20 乗した 372528824 を使う。逆変換にはその逆元が必要。
- 長さ L=2^j の根は g^((P−1)/L) mod P。最大長の ω から k−j 回二乗してもよい。原始根と最大長の根を取り違えない。
- 最大長は数学上の上限。実行時のメモリと時間は別途確認する。3 素数すべてで変換する場合の共通上限は 2^24。法が指定された問題で、対応長の都合だけで別の法の余りを出力してはいけない。

### よく使うが長い 2 冪長 NTT に向かない法

| 素数 P | q | k | 原始根 g | 最大長用の根 ω | 最大変換長 |
|---:|---:|---:|---:|---:|---:|
| 1000000007 | 500000003 | 1 | 5 | 1000000006 | 2 |
| 1000000009 | 125000001 | 3 | 13 | 827747651 | 8 |

この 2 法も既知の定数として登録する。通常の長い畳み込みでは任意法版を使う。原始根が存在するだけでは、必要な変換長に対応する保証にならない。

## 問題から選ぶ

問題は解法選択の参考資料。リンク先は公開された解説・コード・問題定義で、実装班の自動実行先にはしない。検証は自作の小さい入力で行う。

| 問題 | 学べること | 手元で試すこと |
|---|---|---|
| [Library Checker – Convolution](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/convolution/convolution_mod/info.toml) | 998244353 の基本 | 法省略と明示指定で同じ係数列になることを確かめる |
| [Library Checker – Convolution (Mod 1,000,000,007)](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/convolution/convolution_mod_1000000007/info.toml) | 直接 NTT が使えない場合 | 負数を含む列で CRT と二重ループを比較する |
| [AtCoder AGC005 F – Many Easy Problems](https://omochan.hatenablog.com/entry/2018/03/11/123105) | 木の数え上げを 924844033 の畳み込みへ変換する例 | 同じ入力をこの法の専用版と自動版で比較する |
| [AtCoder AGC005 D – K Perm Counting の解説](https://drken1215.hatenablog.com/entry/2018/07/10/134500) | 同じ法でも DP と包除で解ける例 | 法とアルゴリズムの選択を切り分ける |
| [yukicoder No.963 の検証コード](https://github.com/NyaanNyaan/library/blob/b3981adc80a800b2584980b01821324ea6c77183/verify/verify-yuki/yuki-0963.test.cpp) | 1012924417 上の形式的冪級数 | poly_mul の経路と係数を確認する |
| [Library Checker – Inv of Formal Power Series](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/inv_of_formal_power_series/task.md) | 乗算を繰り返す FPS での利用 | 定数項が非零の f と逆級数の積が先頭 n 項で 1 になることを確認する |
| [Library Checker – Convolution (Large)](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/convolution/convolution_mod_large/info.toml) | 998244353 でも単一変換の長さに上限がある | 両列が 2^24 個なら必要長は 2^25。今回は非対応を正しく判定する。分割畳み込みは別課題 |
| [Library Checker – Wildcard Pattern Matching の判定例](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/string/wildcard_pattern_matching/info.toml) | 整数のゼロ判定と法上のゼロ判定の違い | 998244353 のみを使う参考実装は WA 想定。係数の上界と判定式を確認する |

## 今すぐ使える単一法の例

```cpp
#include "math/convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    using mint = amentorimaru::StaticModInt<469762049>;
    std::vector<mint> a{1, 2}, b{3, 4};
    auto c = amentorimaru::convolution(a, b);
    assert(c[0].val() == 3 && c[1].val() == 10 && c[2].val() == 8);
}
```

998244353 なら `using mint = amentorimaru::StaticModInt<>;` と書ける。上の小例は短いので素朴法。現行実装は短い側が 40 要素を超えると単一法の NTT を使う。上の NTT 用 12 法は既存の汎用実装で検証済み。C++17 と C++20 のそれぞれで、各法について長さ (41,45)、(63,67)、(127,131)、(256,260) の積を素朴法と比較し、長さ 1024 の NTT 往復も確認した。事前登録後の実装にも同じ検査を行う。

## 専用 API（実装済み）

[第2回指示書の手順 7](../NEXT.md) に沿って [ntt.hpp](../cpp/include/math/ntt.hpp) と [ntt_primes.hpp](../cpp/include/math/ntt_primes.hpp) に実装した。ntt.hpp だけを include すれば、展開後に 3 素数の CRT と実数 FFT は入らない。

```cpp
#include "math/ntt.hpp"
#include <vector>

int main() {
    std::vector<long long> a{1, 2}, b{3, 4};
    auto x = amentorimaru::convolution_ntt(a, b);              // 998244353
    auto y = amentorimaru::convolution_ntt<469762049>(a, b);   // 法を明示
}
```

戻り値は両方とも vector<long long> で、各係数は [0,P) に正規化する。入力のどちらかが空なら空列。専用 API は単一法に限定する。自動選択を任せる場合は convolution_mod、剰余を取らない整数の積は convolution_ll を使う。

- 合成数の P はコンパイルエラーになる。変換が必要で、長さが P の対応長を超える場合は、NDEBUG でも標準エラーに理由を出して異常終了する（誤った値は返さない）。
- 事前の判定には `convolution_ntt_supported<P>(n, m)` を使う。変換長は `ntt_length(n, m)` で求まり、表せない長さなら 0。
- 法の定数は `ntt_traits<P>` で参照できる（`primitive_root`、`max_log`、`root`、`supports_length(L)`）。
- convolution_mod の経路は `convolution_mod_route(n, m, mod)` で長さと法だけから決まる。順に empty、zero、naive、single、crt、unsupported。
