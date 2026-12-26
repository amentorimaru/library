# 畳み込みと FPS の高速化実験

2026-12-26、法 998244353。対象は CONV-01 と FPS-03、FPS-04。試作は [bench/fps](../bench/fps) に隔離してある。公開 API で使えるのは表の「現行」列。先に **逆数の上半分だけを計算し、exp で逆数を持ち回る** と、今の NTT でも 100 万項の exp が 1,018 ms から 260 ms になる。次の候補が疎な入力の分岐と AVX2。

## 使う場面と比較対象

| 計算 | 渡すもの | 返すもの | 計算量 |
|---|---|---|---|
| convolution_ntt | 整数列 a, b。負数も可 | 積の係数 n+m−1 個。空列との積は空列 | O(L log L) |
| poly_mul | modint 列 a, b | 同じ型の係数列 | O(L log L) |
| fps_inv(f,n) | f₀ ≠ 0 | f g ≡ 1 となる g の先頭 n 項 | O(n log n) |
| fps_log(f,n) | f₀ = 1 | 定数項 0 で g′ = f′/f となる g の先頭 n 項 | O(n log n) |
| fps_exp(f,n) | f₀ = 0 | 定数項 1 で g′ = f′g となる g の先頭 n 項 | O(n log n) |

L は積の長さ以上の最小の 2 冪。表は直接 NTT が使える範囲。試作の入力は n ≤ 2²² とし、積の L を 2²³ 以下に収める。[法と変換長の選び方](ntt.md)も参照。

手元の Library Checker の問題リポジトリで制約と公開解法を確認した。参照先は同じ版に固定している。

- [Convolution Mod](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/convolution/convolution_mod/info.toml) は各列 524,288 項まで。出力は最大 1,048,575 項。
- [Inv](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/inv_of_formal_power_series/info.toml)・[Log](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/log_of_formal_power_series/info.toml)・[Exp](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/exp_of_formal_power_series/info.toml) は 50 万項まで。密な 100 万項は追加の負荷試験。
- 疎な [Inv](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/inv_of_formal_power_series_sparse/info.toml)・[Log](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/log_of_formal_power_series_sparse/info.toml)・[Exp](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/exp_of_formal_power_series_sparse/info.toml) は 100 万項、非零項数 K ≤ 10。K は定数項を含む。

## 最初の 1 回に何 ms かかるか

各列 100 万項、または出力 100 万項。全列を同じ -O2 -DNDEBUG -mavx2 でビルド。各セルは 5 プロセスの初回の中央値。括弧内は MODE 番号。

| 計算 | 現行 (0) | ACL の積 (1) | FPS 改良 (2) | FPS 改良＋ACL 内部変換 (3) | AVX2 の積 (5) | FPS 改良＋AVX2 (4) |
|---|---:|---:|---:|---:|---:|---:|
| long long 積 | 102.27 | 65.10 | 100.11 | 61.75 | 29.94 | 29.01 |
| modint 積 | 95.50 | 58.79 | 94.70 | 56.62 | 24.20 | 23.13 |
| inv | 328.33 | 217.83 | 128.72 | 85.11 | 79.30 | 31.45 |
| log | 462.01 | 333.22 | 222.49 | 147.62 | 147.11 | 57.65 |
| exp | 1,018.19 | 740.12 | 260.18 | 179.56 | 304.12 | 62.32 |

- ACL の公開関数との直接比較は上の積 2 行、列 0・1・4。long long は入出力の型変換込みで mod 998244353 の積。整数の正確な積を求める convolution_ll は対象外。
- ACL に FPS API はない。列 1 は現行 FPS に ACL の modint と atcoder::convolution を組み込んだもの。列 3 は改良 FPS と ACL の modint、内部 butterfly を組み合わせた比較専用版。列 2 は現行の ntt を使う。列 5 は現行 FPS に試作の積を組み込む。列 4 と 5 の積単体は同じ処理で、数値の差は測定の揺れ。
- exp の初回ピーク RSS は現行 71.0 MiB、列 2 が 40.5 MiB、列 4 が 36.7 MiB。long long 積では ACL が 41.6 MiB、列 4 が 49.6 MiB。速度と引き換えに根の表を保持する。列 4 の 2 回目は long long 積 23.97 ms、exp 55.57 ms。

### 問題の上限での結果

| 計算 | n | 現行 | ACL の積 (1) | FPS 改良＋AVX2 (4) |
|---|---:|---:|---:|---:|
| long long 積 | 524,288 | 48.69 | 30.95 | 13.65 |
| modint 積 | 524,288 | 45.83 | 27.76 | 10.55 |
| inv | 500,000 | 155.90 | 103.50 | 14.36 |
| log | 500,000 | 219.59 | 158.53 | 25.80 |
| exp | 500,000 | 482.64 | 352.62 | 29.60 |

### AVX2 指定なし、100 万項

同じ CPU で全列から -mavx2 を外した。列 7 は [通常の整数演算による Montgomery 乗算](../bench/fps/portable.hpp) と FPS 改良。初回の積単体は ACL のほうが速い。AVX2 が使えない環境での積の置き換えは保留する。

| 計算 | 現行 | ACL の積 (1) | FPS 改良 (2) | FPS 改良＋ACL 内部変換 (3) | FPS 改良＋整数演算 (7) |
|---|---:|---:|---:|---:|---:|
| long long 積 | 103.86 | 66.08 | 100.50 | 61.74 | 68.30 |
| modint 積 | 95.40 | 58.90 | 95.91 | 56.52 | 61.85 |
| inv | 333.65 | 219.09 | 127.17 | 84.58 | 92.54 |
| log | 467.86 | 331.40 | 221.35 | 148.81 | 156.65 |
| exp | 1,027.94 | 741.10 | 261.59 | 178.46 | 189.41 |

### 非零項が少ないとき、100 万項

同じ入力で列 4 と [疎な漸化式](../bench/fps/sparse.hpp) を比較。非定数項を次数 1 からほぼ等間隔に置いた。入力は長さ n の配列で、非零項を探す時間を含む。K=1 の inv・log は定数列、exp の入力は 1 次式。

| 計算 | K=10 通常 (4) | K=10 疎 (6) | K=1 通常 (4) | K=1 疎 (6) |
|---|---:|---:|---:|---:|
| inv | 31.31 | 7.49 | 30.70 | 2.11 |
| log | 61.31 | 10.47 | 58.53 | 6.87 |
| exp | 63.00 | 11.00 | 62.67 | 10.05 |

## 実装班への引き継ぎ

### 1. inv と log を先に差し替える

[試作の extend と logarithm](../bench/fps/prototype.hpp) と [Nyaan の逆数更新](https://github.com/NyaanNyaan/library/blob/b3981adc80a800b2584980b01821324ea6c77183/fps/ntt-friendly-fps.hpp#L48-L68) を参照。g が f の逆数として m 項まで正しいとする。

1. f の先頭 2m 項と g の先頭 m 項を、長さ 2m で変換して掛ける。積の次数は最大 3m−2。巡回して戻る項は次数 m 未満にしか現れない。
2. 逆変換後、次数 m 未満を 0 にする。これで誤差 fg−1 の先頭 2m 項が得られる。
3. 誤差をもう一度 g に掛け、上半分の符号を反転して g に追記する。g の変換結果を再利用すると、1 段に長さ 2m の変換が計 5 回で済む。現行は大きな段で長さ 4m の変換が 6 回。
4. log は f′ と inv(f,n−1) を掛け、先頭 n−1 項を積分する。n ≤ 1 を先に返す。素数 p かつ 1 ≤ i < p のとき、逆数表は v₁=1、vᵢ=−⌊p/i⌋v[p mod i] で線形に作る。exp の全段でも表は一度でよい。

### 2. exp の中で毎回 log を作り直す処理を省く

[公開解法の exp](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/exp_of_formal_power_series/sol/correct.cpp) と [maspy の密な exp](https://github.com/maspypy/library/blob/60a0710658c0df15deba17af838f986819ba1085/poly/fps_exp.hpp) を比較した。今回の [exponential](../bench/fps/prototype.hpp) では g = exp(f) mod xᵐ と h = 1/g mod xᵐ を持つ。D は x 倍した微分で、係数 i に i を掛ける。

1. g は次数 m 未満なので Dg の上半分は 0。r = (Df)g − Dg の下半分も 0。長さ 2m の巡回積 (Df)g の上半分だけを残せば r が得られる。
2. r h は D(f−log g) に次数 2m 未満で一致する。下半分を消し、上半分の係数 i を i で割って δ = f−log g を得る。r が次数 m から始まるので h は m 項で足りる。
3. δ² は次数 2m 以上。g に gδ の上半分を追記すると exp(f) が 2m 項まで決まる。g の変換結果を使い回す。次の段が必要なら h を手順 1 の逆数更新で伸ばす。

1 段の主処理は長さ 2m の変換 8 回、h の更新に長さ m の変換 5 回（初段を除く）。最後は n で切る。循環の影響を受ける下半分は各積の後で必ず捨てる。

### 3. 非零項が少ない場合は係数を直接決める

[公開解法の疎な exp](https://github.com/yosupo06/library-checker-problems/blob/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8/polynomial/exp_of_formal_power_series_sparse/sol/correct.cpp) と [maspy の項数分岐](https://github.com/maspypy/library/blob/60a0710658c0df15deba17af838f986819ba1085/poly/fps_inv.hpp) を参照。和は 1 ≤ j ≤ i で fⱼ ≠ 0 の項だけを使う。計算量は O(n(K+1))、出力を含め O(n+K) 空間。

- inv は g₀ = 1/f₀、gᵢ = −g₀ Σ fⱼ gᵢ₋ⱼ。
- log は b₀ = 0、bᵢ = i fᵢ − Σ fⱼ bᵢ₋ⱼ。全項を決めた後に gᵢ = bᵢ/i とする。
- exp は g₀ = 1、gᵢ = (Σ j fⱼ gᵢ₋ⱼ)/i。j fⱼ は先に法で正規化する。

まず 998244353、K ≤ 10 で導入する。11 項目を見つけたら走査を打ち切れる。この範囲は 10(p−1)² が uint64_t に収まるので和を取った後だけ剰余を計算できる。符号付き 64 bit ではあふれ得る。別の法や大きい K にはこの上限を流用しない。実測の K=1、10 は最適な切り替え点を保証しない。

### 4. AVX2 は選択可能な内部処理にする

[Nyaan の AVX2 版](https://github.com/NyaanNyaan/library/blob/b3981adc80a800b2584980b01821324ea6c77183/ntt/ntt-avx2.hpp) も参照した。[今回の試作](../bench/fps/simd.hpp) は 8 個の 32 bit 値をまとめ、偶数・奇数レーンに分けて 64 bit 積を取る。末端 3 段をレジスタ上でまとめ、順変換と逆変換で対応する順序を使うことで、配列全体のビット反転を省く。

- 998244353 専用。p < 2³⁰ のため、内部値を [0,2p) に保てば積は 4p² < p·2³²。周波数領域の値を通常の modint 演算に渡さない。製品版では内部バッファの型を分ける。
- R = 2³²。根は R 倍で保存し、点ごとの積は R⁻¹ 倍になる。逆変換の最後で R²/L を Montgomery 乗算し、[0,p) に戻す。この逆変換は点ごとの積と対で使う。公開 ntt の往復や周波数順は維持する。
- AVX2 非対応時は通常版を使う。全体に対する target pragma は避ける。公開版に ACL 内部関数への依存を加えない。根の表は単一スレッドの試作で、並列利用は未検証。
- 先に 998244353 の固定法だけを対象にし、既定型・動的法・他の素数・CRT・短い列の素朴法を維持する。試作の full は短い入力でも NTT を使うため、そのまま置き換えない。サイズ上限を超える際は既存の経路判定に戻す。

## 再現方法と検証範囲

Linux、Core i7-14700K、論理 CPU 4、GCC 13.3.0、C++20。mt19937 の seed は 47。入力生成・ファイル入出力・検算は計時外。新規プロセスの初回と直後の再計算を記録した。初回のセットは測定スクリプトの指定順、残りは固定 seed でシャッフル。初回はプロセス内の根の表が空の状態を指す。OS のキャッシュは消していない。ピーク RSS は Linux の ru_maxrss で入力を含む。小規模では起動元のメモリ使用量の影響もある。

ライブラリのルートで実行する。ACL は手元の atcoder/convolution を含む親ディレクトリを ACL_ROOT で指定できる。この作業環境では自動検出する。計測時の atcoder/convolution.hpp の SHA-256 は `342df1b5245e63cf0a309f172cdc0b68c07963270bf925684b20e2fe140f67be`。CPU 番号が違う環境では --cpu を変更または省略する。

```sh
python3 bench/fps/summarize.py
python3 bench/fps/measure.py check --std c++17
python3 bench/fps/measure.py check --std c++20
python3 bench/fps/measure.py portable --cpu 4 > /tmp/fps-portable.csv
# 以下の 3 種は AVX2 対応機で実行
python3 bench/fps/measure.py dense --cpu 4 > /tmp/fps-dense.csv
python3 bench/fps/measure.py conv --cpu 4 > /tmp/fps-conv.csv
python3 bench/fps/measure.py sparse --cpu 4 > /tmp/fps-sparse.csv
python3 bench/fps/summarize.py /tmp/fps-{dense,conv,sparse,portable}.csv
```

- [実測 CSV](../bench/fps/results-20261226.csv) は 665 行、各行 2 回の計時。op は 0 が modint 積、1 が inv、2 が log、3 が exp、4 が long long 積。k=0 は密な入力。密な列は 65,536 項も収録。1 件でも出力サイズか係数が異なれば測定を失敗させる。
- [小規模の独立検算](../bench/fps/selftest.hpp) は各モード 400 入力組 × 5 演算。空列、長さ 1、2 冪前後、長さの異なる積、負数・整数両端、零列、疎な列、乱択を含む。C++17 と C++20 の各 8 モードで ASan・UBSan を通過。リーク検査は無効。
- 大きい入力の計時では、密な列は現行、疎な列はモード 4 を基準に全係数が一致した。さらに検算を追加した [測定コード](../bench/fps/perf.cpp) で全 4 種を各 1 セット再実行し、基準の FPS が fg=1、f Dg=Df、Dg=(Df)g をそれぞれ xⁿ を法として満たすことを ACL の積で確認した。
- 競プロサイトへのアクセス・提出は行っていない。数値はこの CPU のローカル実測。別 CPU、ジャッジのコンパイル条件、入力読み書き、他の法での性能は未確認。
