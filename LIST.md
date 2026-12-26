# amentorimaru ライブラリ候補一覧

[問題から引くガイド・計算量の読み方](guide/README.md) · 各 ID から個別の説明へ移動できます。

7 分野・40 カテゴリ・477 件。既存コードの再利用は前提にせず、すべて候補として開始する。

- ★ は既存のヘッダや空の DSU ファイルから読み取った希望機能（12 件）。★ の後も [着手順](PLAN.md) に従い、各行末の番号が小さい順に進める。
- 1 項目は機能の単位。複数項目を同じヘッダで提供してよい。ACL や標準ライブラリで足りるものも含む。
- 依頼時は「BEAM-02 の仕様を作る」のように ID で指定する。追記時は既存 ID を維持する。
- 実装とテストが済んだ項目は行末に「レビュー待ち」と提供ヘッダ（cpp/include からの相対パス）を書く。チェックは仕様・動作検証・レビューが済み、利用方法が決まったら付ける。大会前の公開確認は [README](README.md) を参照。

## 目次

- [共通・入出力](#section-1)（66）
- [AHC・乱数・検証](#section-2)（59）
- [データ構造・区間クエリ](#section-3)（82）
- [グラフ・木](#section-4)（91）
- [DP・数列・ゲーム](#section-5)（35）
- [数学・多項式](#section-6)（91）
- [文字列・幾何](#section-7)（53）

<a id="section-1"></a>

## 共通・入出力

### IO 入出力

- [ ] [IO-01](guide/1.md#io-01) 高速入力 〔順 092〕 レビュー待ち `io/fast_io.hpp`
- [ ] [IO-02](guide/1.md#io-02) バッファ出力 〔順 093〕 レビュー待ち `io/fast_io.hpp`
- [ ] [IO-03](guide/1.md#io-03) 128 bit 整数の入出力 〔順 018〕 レビュー待ち `io/io.hpp`
- [ ] [IO-04](guide/1.md#io-04) pair・tuple の入出力 〔順 094〕 レビュー待ち `io/io.hpp`
- [ ] [IO-05](guide/1.md#io-05) 配列・行列の入出力 〔順 019〕 レビュー待ち `io/io.hpp`
- [ ] [IO-06](guide/1.md#io-06) 複数列の読み分け（read_tuple） 〔順 020〕 レビュー待ち `io/io.hpp`
- [ ] [IO-07](guide/1.md#io-07) 1-indexed 入力の変換 〔順 021〕 レビュー待ち `io/io.hpp`
- [ ] [IO-08](guide/1.md#io-08) Yes/No 出力 〔順 022〕 レビュー待ち `io/io.hpp`
- [ ] [IO-09](guide/1.md#io-09) 実数の精度指定 〔順 095〕 レビュー待ち `io/io.hpp`
- [ ] [IO-10](guide/1.md#io-10) 対話用の送信と flush 〔順 096〕 レビュー待ち `io/io.hpp`

### BASE 基本操作

- [ ] [BASE-01](guide/1.md#base-01) 整数型と INF 定数 〔順 016〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-02](guide/1.md#base-02) chmin・chmax 〔順 017〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-03](guide/1.md#base-03) 多次元 vector 生成 〔順 085〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-04](guide/1.md#base-04) 範囲出力付きデバッグ 〔順 086〕 レビュー待ち `base/debug.hpp`
- [ ] [BASE-05](guide/1.md#base-05) 再帰ラムダ 〔順 087〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-06](guide/1.md#base-06) 符号付きサイズ取得 〔順 088〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-07](guide/1.md#base-07) 添字付き走査 〔順 089〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-08](guide/1.md#base-08) 固定容量 vector 〔順 090〕 レビュー待ち `base/base.hpp`
- [ ] [BASE-09](guide/1.md#base-09) 多次元配列の一次元化 〔順 091〕 レビュー待ち `base/base.hpp`

### ARR 配列

- [ ] [ARR-01](guide/1.md#arr-01) 座標圧縮と逆変換 〔順 025〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-02](guide/1.md#arr-02) sort・unique 〔順 026〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-03](guide/1.md#arr-03) argsort 〔順 027〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-04](guide/1.md#arr-04) 添字による並べ替え 〔順 097〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-05](guide/1.md#arr-05) 逆順列 〔順 028〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-06](guide/1.md#arr-06) 順列の合成と累乗 〔順 098〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-07](guide/1.md#arr-07) 順列のサイクル分解 〔順 099〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-08](guide/1.md#arr-08) 転倒数 〔順 029〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-09](guide/1.md#arr-09) ランレングス圧縮と復元 〔順 030〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-10](guide/1.md#arr-10) 頻度表 〔順 031〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-11](guide/1.md#arr-11) mex 〔順 032〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-12](guide/1.md#arr-12) 隣接差分 〔順 100〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-13](guide/1.md#arr-13) 区間の併合 〔順 101〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-14](guide/1.md#arr-14) 自分以外の総積 〔順 102〕 レビュー待ち `array/array.hpp`
- [ ] [ARR-15](guide/1.md#arr-15) 安定な順位付け 〔順 103〕 レビュー待ち `array/array.hpp`

### BIT ビットと列挙

- [ ] [BIT-01](guide/1.md#bit-01) 立っているビットの列挙 〔順 104〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-02](guide/1.md#bit-02) 部分集合列挙 〔順 105〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-03](guide/1.md#bit-03) 要素数固定の部分集合列挙 〔順 106〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-04](guide/1.md#bit-04) 上位集合列挙 〔順 107〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-05](guide/1.md#bit-05) Gray code 〔順 108〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-06](guide/1.md#bit-06) 直積列挙 〔順 109〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-07](guide/1.md#bit-07) 組合せ列挙 〔順 110〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-08](guide/1.md#bit-08) 重複組合せ列挙 〔順 111〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-09](guide/1.md#bit-09) 整数分割 〔順 112〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-10](guide/1.md#bit-10) 集合分割 〔順 113〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-11](guide/1.md#bit-11) 完全ペアリング列挙 〔順 114〕 レビュー待ち `bit/enumerate.hpp`
- [ ] [BIT-12](guide/1.md#bit-12) 順列の順位と復元 〔順 115〕 レビュー待ち `bit/enumerate.hpp`

### SEARCH 探索

- [ ] [SEARCH-01](guide/1.md#search-01) 整数二分探索 〔順 033〕 レビュー待ち `search/binary_search.hpp`
- [ ] [SEARCH-02](guide/1.md#search-02) 実数二分探索 〔順 034〕 レビュー待ち `search/binary_search.hpp`
- [ ] [SEARCH-03](guide/1.md#search-03) 指数探索 〔順 116〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-04](guide/1.md#search-04) 整数凸関数の最小化 〔順 117〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-05](guide/1.md#search-05) 黄金分割探索 〔順 118〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-06](guide/1.md#search-06) 境界の個数を返す二分探索 〔順 119〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-07](guide/1.md#search-07) しゃくとり法 〔順 120〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-08](guide/1.md#search-08) 半分全列挙 〔順 121〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-09](guide/1.md#search-09) Floyd の周期検出 〔順 122〕 レビュー待ち `search/search.hpp`
- [ ] [SEARCH-10](guide/1.md#search-10) ダブリングと区間集約 〔順 123〕 レビュー待ち `search/search.hpp`

### GRID 盤面

- [ ] [GRID-01](guide/1.md#grid-01) 座標型と方向ベクトル 〔順 039〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-02](guide/1.md#grid-02) 4・8 近傍列挙 〔順 040〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-03](guide/1.md#grid-03) 番兵付きグリッド 〔順 041〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-04](guide/1.md#grid-04) 回転・反転 〔順 124〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-05](guide/1.md#grid-05) 部分盤面の切り出し 〔順 125〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-06](guide/1.md#grid-06) 平行移動を除く正規化 〔順 126〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-07](guide/1.md#grid-07) 連結領域のラベル付け 〔順 127〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-08](guide/1.md#grid-08) グリッド BFS 〔順 042〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-09](guide/1.md#grid-09) 二次元座標圧縮 〔順 128〕 レビュー待ち `grid/grid.hpp`
- [ ] [GRID-10](guide/1.md#grid-10) サイコロの回転 〔順 129〕 レビュー待ち `grid/grid.hpp`

<a id="section-2"></a>

## AHC・乱数・検証

### RNG 乱数

- [ ] [RNG-01](guide/2.md#rng-01) ★ 固定 seed・可変 seed の切替 〔順 001〕 レビュー待ち `random/seed.hpp`
- [ ] [RNG-02](guide/2.md#rng-02) ★ 64 bit 疑似乱数器 〔順 002〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-03](guide/2.md#rng-03) ★ 整数乱数の閉区間・半開区間 〔順 003〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-04](guide/2.md#rng-04) ★ 実数乱数 [0,1) 〔順 004〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-05](guide/2.md#rng-05) ★ 指定区間の実数乱数 〔順 005〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-06](guide/2.md#rng-06) ★ 重複なし整数抽出（randset） 〔順 006〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-07](guide/2.md#rng-07) ★ シャッフル 〔順 007〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-08](guide/2.md#rng-08) ランダム順列 〔順 076〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-09](guide/2.md#rng-09) 重み付き抽選 〔順 077〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-10](guide/2.md#rng-10) 正規乱数 〔順 078〕 レビュー待ち `random/random.hpp`
- [ ] [RNG-11](guide/2.md#rng-11) 乱数状態の保存と復元 〔順 079〕 レビュー待ち `random/random.hpp`

### TIME 時間管理

- [ ] [TIME-01](guide/2.md#time-01) ★ 単調時計のタイマー 〔順 008〕 レビュー待ち `other/timer.hpp`
- [ ] [TIME-02](guide/2.md#time-02) 残り時間と進捗率 〔順 080〕 レビュー待ち `other/timer.hpp`
- [ ] [TIME-03](guide/2.md#time-03) 区間別の時間配分 〔順 081〕 レビュー待ち `other/timer.hpp`
- [ ] [TIME-04](guide/2.md#time-04) 時計呼び出しの間引き 〔順 082〕 レビュー待ち `other/timer.hpp`
- [ ] [TIME-05](guide/2.md#time-05) 固定反復数への切替 〔順 083〕 レビュー待ち `other/timer.hpp`
- [ ] [TIME-06](guide/2.md#time-06) 処理別の時間計測 〔順 084〕 レビュー待ち `other/timer.hpp`

### SA 局所探索

- [ ] [SA-01](guide/2.md#sa-01) 山登り法 〔順 214〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-02](guide/2.md#sa-02) 多点スタート 〔順 215〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-03](guide/2.md#sa-03) ★ 焼きなまし法 〔順 010〕 レビュー待ち `heuristic/annealing.hpp`
- [ ] [SA-04](guide/2.md#sa-04) 線形・指数温度スケジュール 〔順 216〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-05](guide/2.md#sa-05) 初期温度の推定 〔順 217〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-06](guide/2.md#sa-06) 近傍の重み付き選択 〔順 218〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-07](guide/2.md#sa-07) 差分更新と undo 〔順 219〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-08](guide/2.md#sa-08) ベスト解の保存 〔順 220〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-09](guide/2.md#sa-09) 受理率の集計 〔順 221〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-10](guide/2.md#sa-10) タブー探索 〔順 222〕 レビュー待ち `heuristic/local_search.hpp`
- [ ] [SA-11](guide/2.md#sa-11) 大近傍探索 〔順 223〕 レビュー待ち `heuristic/local_search.hpp`

### BEAM ビームサーチ

- [ ] [BEAM-01](guide/2.md#beam-01) ★ 基本ビームサーチ 〔順 011〕 レビュー待ち `heuristic/beamsearch.hpp`
- [ ] [BEAM-02](guide/2.md#beam-02) ★ 世代内ハッシュ重複排除 〔順 012〕 レビュー待ち `heuristic/beamsearch.hpp`
- [ ] [BEAM-03](guide/2.md#beam-03) 履歴全体の訪問管理 〔順 235〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-04](guide/2.md#beam-04) 親ポインタからの操作列復元 〔順 236〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-05](guide/2.md#beam-05) 差分更新型ビームサーチ 〔順 237〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-06](guide/2.md#beam-06) 多様性を保つ候補選択 〔順 238〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-07](guide/2.md#beam-07) 時間に応じた幅調整 〔順 239〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-08](guide/2.md#beam-08) 多段ビームサーチ 〔順 240〕 レビュー待ち `heuristic/beam_tools.hpp`
- [ ] [BEAM-09](guide/2.md#beam-09) Chokudai Search 〔順 241〕 レビュー待ち `heuristic/beam_tools.hpp`

### AHC 探索支援

- [ ] [AHC-01](guide/2.md#ahc-01) Zobrist hash 〔順 224〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-02](guide/2.md#ahc-02) 世代番号付き配列 〔順 225〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-03](guide/2.md#ahc-03) O(1) 挿入削除・ランダム取得集合 〔順 226〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-04](guide/2.md#ahc-04) 上位 K 件の保持 〔順 227〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-05](guide/2.md#ahc-05) 固定長メモリプール 〔順 228〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-06](guide/2.md#ahc-06) 小型状態のビットパック 〔順 229〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-07](guide/2.md#ahc-07) ロールアウト 〔順 230〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-08](guide/2.md#ahc-08) モンテカルロ木探索 〔順 231〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-09](guide/2.md#ahc-09) 遺伝的アルゴリズム 〔順 232〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-10](guide/2.md#ahc-10) 粒子フィルタ 〔順 233〕 レビュー待ち `heuristic/ahc.hpp`
- [ ] [AHC-11](guide/2.md#ahc-11) 操作ログの再生 〔順 234〕 レビュー待ち `heuristic/ahc.hpp`

### TEST テスト支援

- [ ] [TEST-01](guide/2.md#test-01) 小規模全探索との比較 〔順 065〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-02](guide/2.md#test-02) 失敗 seed の再現 〔順 066〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-03](guide/2.md#test-03) 反例の縮小 〔順 067〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-04](guide/2.md#test-04) ランダム木 〔順 068〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-05](guide/2.md#test-05) 連結単純グラフ生成 〔順 069〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-06](guide/2.md#test-06) ランダム DAG 〔順 070〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-07](guide/2.md#test-07) ランダム文字列 〔順 071〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-08](guide/2.md#test-08) 浮動小数点の誤差判定 〔順 072〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-09](guide/2.md#test-09) マイクロベンチマーク 〔順 073〕 レビュー待ち `testing/testing.hpp`
- [ ] [TEST-10](guide/2.md#test-10) ヘッダ単体のコンパイル検査 〔順 074〕 レビュー待ち `../../scripts/check.sh`
- [ ] [TEST-11](guide/2.md#test-11) 展開前後の出力比較 〔順 075〕 レビュー待ち `../../scripts/compare_bundle.sh`

<a id="section-3"></a>

## データ構造・区間クエリ

### UF Union-Find

- [ ] [UF-01](guide/3.md#uf-01) ★ DSU と成分数 〔順 009〕 レビュー待ち `graph/dsu.hpp`
- [ ] [UF-02](guide/3.md#uf-02) 重み付き DSU 〔順 135〕 レビュー待ち `graph/weighted_dsu.hpp`
- [ ] [UF-03](guide/3.md#uf-03) 復元可能 DSU 〔順 136〕 レビュー待ち `graph/rollback_dsu.hpp`
- [ ] [UF-04](guide/3.md#uf-04) 部分永続 DSU 〔順 311〕 レビュー待ち `graph/dsu_extra.hpp`
- [ ] [UF-05](guide/3.md#uf-05) 永続 DSU 〔順 312〕 レビュー待ち `graph/dsu_extra.hpp`
- [ ] [UF-06](guide/3.md#uf-06) 区間並列 Union-Find 〔順 313〕 レビュー待ち `graph/dsu_extra.hpp`
- [ ] [UF-07](guide/3.md#uf-07) Union-Find 木 〔順 314〕 レビュー待ち `graph/dsu_extra.hpp`
- [ ] [UF-08](guide/3.md#uf-08) オフライン動的連結性 〔順 315〕 レビュー待ち `graph/dsu_extra.hpp`

### SUM 累積和と差分

- [ ] [SUM-01](guide/3.md#sum-01) 一次元累積和 〔順 035〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-02](guide/3.md#sum-02) 二次元累積和 〔順 036〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-03](guide/3.md#sum-03) 三次元累積和 〔順 130〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-04](guide/3.md#sum-04) 一次元いもす 〔順 037〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-05](guide/3.md#sum-05) 二次元いもす 〔順 038〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-06](guide/3.md#sum-06) 斜め累積和 〔順 131〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-07](guide/3.md#sum-07) 円環累積和 〔順 132〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-08](guide/3.md#sum-08) 等差数列の区間加算 〔順 133〕 レビュー待ち `array/prefix_sum.hpp`
- [ ] [SUM-09](guide/3.md#sum-09) 座標圧縮付き長方形加算 〔順 134〕 レビュー待ち `array/prefix_sum.hpp`

### QUEUE キューと集合

- [ ] [QUEUE-01](guide/3.md#queue-01) 単調スタック 〔順 137〕 レビュー待ち `data_structure/queue.hpp`
- [ ] [QUEUE-02](guide/3.md#queue-02) スライド最小・最大 〔順 138〕 レビュー待ち `data_structure/queue.hpp`
- [ ] [QUEUE-03](guide/3.md#queue-03) SWAG キュー 〔順 139〕 レビュー待ち `data_structure/queue.hpp`
- [ ] [QUEUE-04](guide/3.md#queue-04) SWAG deque 〔順 316〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-05](guide/3.md#queue-05) 削除可能ヒープ 〔順 317〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-06](guide/3.md#queue-06) meld 可能ヒープ 〔順 318〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-07](guide/3.md#queue-07) 両端優先度付きキュー 〔順 319〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-08](guide/3.md#queue-08) 中央値と絶対偏差和 〔順 320〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-09](guide/3.md#queue-09) 上位 K 個の和 〔順 321〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-10](guide/3.md#queue-10) 区間集合 〔順 322〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-11](guide/3.md#queue-11) 区間ラベル管理 〔順 323〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-12](guide/3.md#queue-12) 動的 mex 〔順 324〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-13](guide/3.md#queue-13) 順序統計木 〔順 325〕 レビュー待ち `data_structure/collections.hpp`
- [ ] [QUEUE-14](guide/3.md#queue-14) 整数の predecessor 集合 〔順 326〕 レビュー待ち `data_structure/collections.hpp`

### SEG 区間集約

- [ ] [SEG-01](guide/3.md#seg-01) Fenwick Tree 〔順 140〕 レビュー待ち `data_structure/fenwick.hpp`
- [ ] [SEG-02](guide/3.md#seg-02) Fenwick Tree 上の二分探索 〔順 141〕 レビュー待ち `data_structure/fenwick.hpp`
- [ ] [SEG-03](guide/3.md#seg-03) 区間加算・区間和 BIT 〔順 142〕 レビュー待ち `data_structure/fenwick.hpp`
- [ ] [SEG-04](guide/3.md#seg-04) Segment Tree 〔順 143〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-05](guide/3.md#seg-05) 区間加算・最小値 〔順 144〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-06](guide/3.md#seg-06) 区間更新・区間和 〔順 145〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-07](guide/3.md#seg-07) 区間 affine 変換・区間和 〔順 146〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-08](guide/3.md#seg-08) 区間反転・転倒数 〔順 327〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-09](guide/3.md#seg-09) 区間 gcd 〔順 328〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-10](guide/3.md#seg-10) 双対 Segment Tree 〔順 147〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-11](guide/3.md#seg-11) 動的 Segment Tree 〔順 329〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-12](guide/3.md#seg-12) 永続 Segment Tree 〔順 330〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-13](guide/3.md#seg-13) Segment Tree Beats 〔順 331〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-14](guide/3.md#seg-14) Sparse Table 〔順 148〕 レビュー待ち `data_structure/segtree.hpp`
- [ ] [SEG-15](guide/3.md#seg-15) Disjoint Sparse Table 〔順 332〕 レビュー待ち `data_structure/segtree_extra.hpp`
- [ ] [SEG-16](guide/3.md#seg-16) 線形構築 RMQ 〔順 333〕 レビュー待ち `data_structure/segtree_extra.hpp`

### MULTI 多次元・頻度

- [ ] [MULTI-01](guide/3.md#multi-01) 二次元 BIT 〔順 343〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-02](guide/3.md#multi-02) 疎な二次元 BIT 〔順 344〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-03](guide/3.md#multi-03) 二次元 Segment Tree 〔順 345〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-04](guide/3.md#multi-04) 二次元 Sparse Table 〔順 346〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-05](guide/3.md#multi-05) 領域木 〔順 347〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-06](guide/3.md#multi-06) KD-tree 〔順 348〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-07](guide/3.md#multi-07) 静的区間頻度 〔順 349〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-08](guide/3.md#multi-08) 区間の異なる値の個数 〔順 350〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-09](guide/3.md#multi-09) 簡潔ビットベクトル 〔順 351〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-10](guide/3.md#multi-10) Wavelet Matrix 〔順 352〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-11](guide/3.md#multi-11) 重み付き Wavelet Matrix 〔順 353〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-12](guide/3.md#multi-12) 動的 Wavelet Matrix 〔順 354〕 レビュー待ち `data_structure/wavelet.hpp`
- [ ] [MULTI-13](guide/3.md#multi-13) 長方形和 〔順 355〕 レビュー待ち `data_structure/multi.hpp`
- [ ] [MULTI-14](guide/3.md#multi-14) 長方形の和集合面積 〔順 356〕 レビュー待ち `data_structure/multi.hpp`

### SEQ 動的列と辞書

- [ ] [SEQ-01](guide/3.md#seq-01) 暗黙 Treap 〔順 334〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-02](guide/3.md#seq-02) 反転・遅延伝播付き列 〔順 335〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-03](guide/3.md#seq-03) Splay Tree 〔順 336〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-04](guide/3.md#seq-04) 永続配列 〔順 337〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-05](guide/3.md#seq-05) 永続スタック 〔順 338〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-06](guide/3.md#seq-06) 永続キュー 〔順 339〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-07](guide/3.md#seq-07) 動的 bitset 〔順 340〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-08](guide/3.md#seq-08) Binary Trie と全体 xor 〔順 341〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-09](guide/3.md#seq-09) 高速 HashMap（整数キーの辞書） 〔順 014〕 レビュー待ち `data_structure/hash_table.hpp`
- [ ] [SEQ-10](guide/3.md#seq-10) 挿入順を保つ集合 〔順 342〕 レビュー待ち `data_structure/sequence.hpp`
- [ ] [SEQ-11](guide/3.md#seq-11) 高速 HashSet（整数キーの集合） 〔順 013〕 レビュー待ち `data_structure/hash_table.hpp`

### OFF オフライン処理

- [ ] [OFF-01](guide/3.md#off-01) 平方分割 〔順 357〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-02](guide/3.md#off-02) Mo 法 〔順 358〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-03](guide/3.md#off-03) 更新付き Mo 法 〔順 359〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-04](guide/3.md#off-04) rollback Mo 法 〔順 360〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-05](guide/3.md#off-05) 木上の Mo 法 〔順 361〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-06](guide/3.md#off-06) 並列二分探索 〔順 362〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-07](guide/3.md#off-07) CDQ 分割統治 〔順 363〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-08](guide/3.md#off-08) 時間軸 Segment Tree 〔順 364〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-09](guide/3.md#off-09) 平面走査 〔順 365〕 レビュー待ち `other/offline.hpp`
- [ ] [OFF-10](guide/3.md#off-10) Hilbert 順序 〔順 366〕 レビュー待ち `other/offline.hpp`

<a id="section-4"></a>

## グラフ・木

### GRAPH グラフ表現と探索

- [ ] [GRAPH-01](guide/4.md#graph-01) 辺番号付き隣接リスト 〔順 043〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-02](guide/4.md#graph-02) CSR 〔順 242〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-03](guide/4.md#graph-03) 逆グラフ 〔順 044〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-04](guide/4.md#graph-04) 反復 DFS と行き帰り順 〔順 045〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-05](guide/4.md#graph-05) 連結成分 〔順 046〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-06](guide/4.md#graph-06) 二部判定と奇閉路復元 〔順 047〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-07](guide/4.md#graph-07) トポロジカルソート 〔順 048〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-08](guide/4.md#graph-08) 辞書順最小トポロジカル順 〔順 243〕 レビュー待ち `graph/graph.hpp`
- [ ] [GRAPH-09](guide/4.md#graph-09) 有向閉路復元 〔順 244〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-10](guide/4.md#graph-10) 無向閉路復元 〔順 245〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-11](guide/4.md#graph-11) Euler 路 〔順 246〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-12](guide/4.md#graph-12) DAG 到達可能性の一括判定 〔順 247〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-13](guide/4.md#graph-13) 区間辺グラフ 〔順 248〕 レビュー待ち `graph/graph_extra.hpp`
- [ ] [GRAPH-14](guide/4.md#graph-14) 補グラフの連結成分 〔順 249〕 レビュー待ち `graph/graph_extra.hpp`

### PATH 最短路

- [ ] [PATH-01](guide/4.md#path-01) BFS 〔順 049〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-02](guide/4.md#path-02) 多始点 BFS 〔順 050〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-03](guide/4.md#path-03) 0-1 BFS 〔順 051〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-04](guide/4.md#path-04) Dijkstra 〔順 052〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-05](guide/4.md#path-05) 経路と辺列の復元 〔順 053〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-06](guide/4.md#path-06) Bellman-Ford と負閉路の影響範囲 〔順 054〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-07](guide/4.md#path-07) Floyd-Warshall 〔順 055〕 レビュー待ち `graph/shortest_path.hpp`
- [ ] [PATH-08](guide/4.md#path-08) DAG 最短路・最長路 〔順 250〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-09](guide/4.md#path-09) Dial 法 〔順 251〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-10](guide/4.md#path-10) Radix Heap 〔順 252〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-11](guide/4.md#path-11) Johnson 法 〔順 253〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-12](guide/4.md#path-12) A* 探索 〔順 254〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-13](guide/4.md#path-13) K 番目の最短歩道 〔順 255〕 レビュー待ち `graph/shortest_path_extra.hpp`
- [ ] [PATH-14](guide/4.md#path-14) 最短閉路 〔順 256〕 レビュー待ち `graph/shortest_path_extra.hpp`

### CONN 連結性と特殊グラフ

- [ ] [CONN-01](guide/4.md#conn-01) 強連結成分分解と縮約 DAG 〔順 257〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-02](guide/4.md#conn-02) Lowlink・橋・関節点 〔順 258〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-03](guide/4.md#conn-03) 二辺連結成分分解 〔順 259〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-04](guide/4.md#conn-04) 二重連結成分分解と Block-Cut Tree 〔順 260〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-05](guide/4.md#conn-05) Dominator Tree 〔順 261〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-06](guide/4.md#conn-06) 2-SAT 〔順 262〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-07](guide/4.md#conn-07) Functional Graph の周期と木の分解 〔順 263〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-08](guide/4.md#conn-08) Functional Graph 上の移動距離 〔順 264〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-09](guide/4.md#conn-09) なもりグラフ分解 〔順 265〕 レビュー待ち `graph/connectivity.hpp`
- [ ] [CONN-10](guide/4.md#conn-10) サボテングラフ分解 〔順 266〕 レビュー待ち `graph/connectivity.hpp`

### TREE 木の基本

- [ ] [TREE-01](guide/4.md#tree-01) 根付き木と部分木サイズ 〔順 057〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-02](guide/4.md#tree-02) 木の直径と中心 〔順 058〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-03](guide/4.md#tree-03) Euler Tour 〔順 059〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-04](guide/4.md#tree-04) ダブリング LCA 〔順 060〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-05](guide/4.md#tree-05) RMQ による LCA 〔順 267〕 レビュー待ち `tree/tree_extra.hpp`
- [ ] [TREE-06](guide/4.md#tree-06) k 個上の祖先 〔順 061〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-07](guide/4.md#tree-07) パス上の k 番目 〔順 062〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-08](guide/4.md#tree-08) 重み付き距離 〔順 063〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-09](guide/4.md#tree-09) パス復元 〔順 064〕 レビュー待ち `tree/tree.hpp`
- [ ] [TREE-10](guide/4.md#tree-10) 部分木・パスの差分加算 〔順 268〕 レビュー待ち `tree/tree_extra.hpp`
- [ ] [TREE-11](guide/4.md#tree-11) 全方位木 DP 〔順 269〕 レビュー待ち `tree/tree_extra.hpp`
- [ ] [TREE-12](guide/4.md#tree-12) 重心 〔順 270〕 レビュー待ち `tree/tree_extra.hpp`
- [ ] [TREE-13](guide/4.md#tree-13) 木の同型判定 〔順 271〕 レビュー待ち `tree/tree_extra.hpp`
- [ ] [TREE-14](guide/4.md#tree-14) Cartesian Tree 〔順 272〕 レビュー待ち `tree/tree_extra.hpp`

### ADV 木の発展

- [ ] [ADV-01](guide/4.md#adv-01) Heavy-Light Decomposition 〔順 273〕 レビュー待ち `tree/hld.hpp`
- [ ] [ADV-02](guide/4.md#adv-02) 向き付きパス集約 〔順 274〕 レビュー待ち `tree/hld.hpp`
- [ ] [ADV-03](guide/4.md#adv-03) 補助木（Virtual Tree） 〔順 275〕 レビュー待ち `tree/hld.hpp`
- [ ] [ADV-04](guide/4.md#adv-04) 重心分解 〔順 276〕 レビュー待ち `tree/tree_advanced.hpp`
- [ ] [ADV-05](guide/4.md#adv-05) DSU on Tree 〔順 277〕 レビュー待ち `tree/tree_advanced.hpp`
- [ ] [ADV-06](guide/4.md#adv-06) Link-Cut Tree 〔順 278〕 レビュー待ち `tree/link_cut_tree.hpp`
- [ ] [ADV-07](guide/4.md#adv-07) Euler Tour Tree 〔順 279〕 レビュー待ち `tree/euler_tour_tree.hpp`
- [ ] [ADV-08](guide/4.md#adv-08) Static Top Tree 〔順 280〕 レビュー待ち `tree/static_top_tree.hpp`
- [ ] [ADV-09](guide/4.md#adv-09) 木上の距離別ペア数 〔順 281〕 レビュー待ち `tree/tree_advanced.hpp`
- [ ] [ADV-10](guide/4.md#adv-10) Prüfer 列の変換と復元 〔順 282〕 レビュー待ち `tree/tree_advanced.hpp`

### MST 全域木と組合せ最適化

- [ ] [MST-01](guide/4.md#mst-01) Kruskal 法 〔順 056〕 レビュー待ち `graph/mst.hpp`
- [ ] [MST-02](guide/4.md#mst-02) Prim 法 〔順 283〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-03](guide/4.md#mst-03) Borůvka 法 〔順 284〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-04](guide/4.md#mst-04) Manhattan MST 〔順 285〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-05](guide/4.md#mst-05) 有向最小全域木 〔順 286〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-06](guide/4.md#mst-06) 全域木の個数 〔順 287〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-07](guide/4.md#mst-07) Steiner 木 〔順 288〕 レビュー待ち `graph/mst_extra.hpp`
- [ ] [MST-08](guide/4.md#mst-08) 最小頂点被覆の小サイズ探索 〔順 289〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-09](guide/4.md#mst-09) 最大独立集合 〔順 290〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-10](guide/4.md#mst-10) 最大クリーク 〔順 291〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-11](guide/4.md#mst-11) 極大クリーク列挙 〔順 292〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-12](guide/4.md#mst-12) 彩色数 〔順 293〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-13](guide/4.md#mst-13) 三角形列挙 〔順 294〕 レビュー待ち `graph/graph_search.hpp`
- [ ] [MST-14](guide/4.md#mst-14) 4 サイクル検出 〔順 295〕 レビュー待ち `graph/graph_search.hpp`

### FLOW フローとマッチング

- [ ] [FLOW-01](guide/4.md#flow-01) 最大流と最小カット 〔順 296〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-02](guide/4.md#flow-02) 最小費用流と slope 〔順 297〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-03](guide/4.md#flow-03) 上下限制約付きフロー 〔順 298〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-04](guide/4.md#flow-04) 負費用辺を持つ最小費用流 〔順 299〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-05](guide/4.md#flow-05) 燃やす埋める問題 〔順 300〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-06](guide/4.md#flow-06) 無向大域最小カット 〔順 301〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-07](guide/4.md#flow-07) Gomory-Hu 木 〔順 302〕 レビュー待ち `graph/flow.hpp`
- [ ] [FLOW-08](guide/4.md#flow-08) 二部最大マッチング 〔順 303〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-09](guide/4.md#flow-09) 二部グラフの最小頂点被覆 〔順 304〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-10](guide/4.md#flow-10) 一般グラフ最大マッチング 〔順 305〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-11](guide/4.md#flow-11) 重み付き一般マッチング 〔順 306〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-12](guide/4.md#flow-12) 割当問題（Hungarian 法） 〔順 307〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-13](guide/4.md#flow-13) 安定マッチング 〔順 308〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-14](guide/4.md#flow-14) DAG 最小パス被覆 〔順 309〕 レビュー待ち `graph/matching.hpp`
- [ ] [FLOW-15](guide/4.md#flow-15) 二部辺彩色 〔順 310〕 レビュー待ち `graph/matching.hpp`

<a id="section-5"></a>

## DP・数列・ゲーム

### DP 基本 DP

- [ ] [DP-01](guide/5.md#dp-01) LIS と復元 〔順 149〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-02](guide/5.md#dp-02) 最長共通部分列と復元 〔順 150〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-03](guide/5.md#dp-03) 編集距離 〔順 151〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-04](guide/5.md#dp-04) 部分和 bitset 〔順 152〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-05](guide/5.md#dp-05) 重さ基準のナップサック 〔順 153〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-06](guide/5.md#dp-06) 価値基準のナップサック 〔順 154〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-07](guide/5.md#dp-07) 個数制限付きナップサック 〔順 367〕 レビュー待ち `dp/dp_extra.hpp`
- [ ] [DP-08](guide/5.md#dp-08) 巡回セールスマン 〔順 155〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-09](guide/5.md#dp-09) 桁 DP 〔順 156〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-10](guide/5.md#dp-10) 区間 DP 〔順 368〕 レビュー待ち `dp/dp_extra.hpp`
- [ ] [DP-11](guide/5.md#dp-11) 連結性を管理する輪郭 DP 〔順 369〕 レビュー待ち `dp/dp_extra.hpp`
- [ ] [DP-12](guide/5.md#dp-12) 最大部分配列和 〔順 370〕 レビュー待ち `dp/dp_extra.hpp`
- [ ] [DP-13](guide/5.md#dp-13) 最大長方形 〔順 157〕 レビュー待ち `dp/dp.hpp`
- [ ] [DP-14](guide/5.md#dp-14) 二分探索木の最適化 〔順 371〕 レビュー待ち `dp/dp_extra.hpp`

### OPT DP 高速化

- [ ] [OPT-01](guide/5.md#opt-01) 単調 Convex Hull Trick 〔順 372〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-02](guide/5.md#opt-02) 動的 Convex Hull Trick 〔順 373〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-03](guide/5.md#opt-03) Li Chao Tree 〔順 374〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-04](guide/5.md#opt-04) 線分追加 Li Chao Tree 〔順 375〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-05](guide/5.md#opt-05) Slope Trick 〔順 376〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-06](guide/5.md#opt-06) 分割統治 DP 最適化 〔順 377〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-07](guide/5.md#opt-07) Knuth 最適化 〔順 378〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-08](guide/5.md#opt-08) Monotone Minima 〔順 379〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-09](guide/5.md#opt-09) SMAWK 〔順 380〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-10](guide/5.md#opt-10) Aliens Trick 〔順 381〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-11](guide/5.md#opt-11) 凸 min-plus 畳み込み 〔順 382〕 レビュー待ち `dp/optimization.hpp`
- [ ] [OPT-12](guide/5.md#opt-12) LARSCH 法 〔順 383〕 レビュー待ち `dp/optimization.hpp`

### GAME ゲームと数列

- [ ] [GAME-01](guide/5.md#game-01) Grundy 数 〔順 384〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-02](guide/5.md#game-02) 有向グラフ上の勝敗と引き分け 〔順 385〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-03](guide/5.md#game-03) Nim 〔順 386〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-04](guide/5.md#game-04) Misère Nim 〔順 387〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-05](guide/5.md#game-05) 不偏ゲームの直和 〔順 388〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-06](guide/5.md#game-06) Fibonacci 高速倍加 〔順 389〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-07](guide/5.md#game-07) 等比数列和 〔順 390〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-08](guide/5.md#game-08) 一次分数変換の合成 〔順 391〕 レビュー待ち `math/game.hpp`
- [ ] [GAME-09](guide/5.md#game-09) 連分数 〔順 392〕 レビュー待ち `math/game.hpp`

<a id="section-6"></a>

## 数学・多項式

### INT 整数演算

- [ ] [INT-01](guide/6.md#int-01) 符号付き floor_div・ceil_div 〔順 023〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-02](guide/6.md#int-02) 非負剰余 〔順 024〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-03](guide/6.md#int-03) 飽和加算・乗算 〔順 158〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-04](guide/6.md#int-04) 整数平方根 〔順 159〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-05](guide/6.md#int-05) 整数 k 乗根 〔順 160〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-06](guide/6.md#int-06) べき乗と上限判定 〔順 161〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-07](guide/6.md#int-07) 拡張 gcd 〔順 162〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-08](guide/6.md#int-08) 一次不定方程式 〔順 163〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-09](guide/6.md#int-09) 合同式の統合（CRT） 〔順 164〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-10](guide/6.md#int-10) floor_sum 〔順 165〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-11](guide/6.md#int-11) 商が一定の区間列挙 〔順 166〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-12](guide/6.md#int-12) 進数変換 〔順 167〕 レビュー待ち `math/integer.hpp`
- [ ] [INT-13](guide/6.md#int-13) 有理数 〔順 168〕 レビュー待ち `math/fraction.hpp`（`math/integer.hpp` の Rational は別名）
- [ ] [INT-14](guide/6.md#int-14) 高速 BigInt（符号付き多倍長整数） 〔順 015〕 レビュー待ち `math/bigint.hpp`
- [ ] [INT-15](guide/6.md#int-15) Stern-Brocot 木 〔順 169〕 レビュー待ち `math/integer.hpp`

### PRIME 素数と約数

- [ ] [PRIME-01](guide/6.md#prime-01) 素数列挙 〔順 170〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-02](guide/6.md#prime-02) 最小素因数表 〔順 171〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-03](guide/6.md#prime-03) 区間篩 〔順 172〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-04](guide/6.md#prime-04) 試し割りによる素因数分解 〔順 173〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-05](guide/6.md#prime-05) 約数列挙 〔順 174〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-06](guide/6.md#prime-06) Euler φ 関数とテーブル 〔順 175〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-07](guide/6.md#prime-07) Möbius 関数とテーブル 〔順 176〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-08](guide/6.md#prime-08) 約数個数・約数和テーブル 〔順 177〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-09](guide/6.md#prime-09) 素数計数 〔順 178〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-10](guide/6.md#prime-10) 乗法的関数の総和 〔順 179〕 レビュー待ち `math/prime.hpp`
- [ ] [PRIME-11](guide/6.md#prime-11) 互いに素な整数の個数 〔順 180〕 レビュー待ち `math/prime.hpp`

### MOD 剰余と組合せ

- [ ] [MOD-01](guide/6.md#mod-01) 固定 modint 〔順 181〕 レビュー待ち `math/modint.hpp`
- [ ] [MOD-02](guide/6.md#mod-02) 任意 modint 〔順 182〕 レビュー待ち `math/modint.hpp`
- [ ] [MOD-03](guide/6.md#mod-03) 逆元の一括計算 〔順 183〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-04](guide/6.md#mod-04) 階乗・逆階乗・二項係数 〔順 184〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-05](guide/6.md#mod-05) 順列数・重複組合せ・多項係数 〔順 185〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-06](guide/6.md#mod-06) 巨大 n・小さい k の二項係数 〔順 186〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-07](guide/6.md#mod-07) Lucas の定理 〔順 187〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-08](guide/6.md#mod-08) 合成数 mod の二項係数 〔順 188〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-09](guide/6.md#mod-09) Catalan 数 〔順 189〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-10](guide/6.md#mod-10) 完全順列 〔順 190〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-11](guide/6.md#mod-11) Stirling 数（両種） 〔順 191〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-12](guide/6.md#mod-12) Bell 数 〔順 192〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-13](guide/6.md#mod-13) 分割数 〔順 193〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-14](guide/6.md#mod-14) 冪和 〔順 194〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-15](guide/6.md#mod-15) 包除原理 〔順 195〕 レビュー待ち `math/combinatorics.hpp`
- [ ] [MOD-16](guide/6.md#mod-16) Burnside の補題による彩色数 〔順 196〕 レビュー待ち `math/combinatorics.hpp`

### MAT 線形代数

- [ ] [MAT-01](guide/6.md#mat-01) 固定長行列と 2×2・3×3 行列式 〔順 393〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-02](guide/6.md#mat-02) 動的行列と積 〔順 394〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-03](guide/6.md#mat-03) 行列累乗 〔順 395〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-04](guide/6.md#mat-04) 行列式 〔順 396〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-05](guide/6.md#mat-05) 逆行列 〔順 397〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-06](guide/6.md#mat-06) 掃き出し法と連立方程式 〔順 398〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-07](guide/6.md#mat-07) 階数と核の基底 〔順 399〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-08](guide/6.md#mat-08) GF(2) 行列 〔順 400〕 レビュー待ち `math/gf2.hpp`
- [ ] [MAT-09](guide/6.md#mat-09) xor 線形基底 〔順 401〕 レビュー待ち `math/gf2.hpp`
- [ ] [MAT-10](guide/6.md#mat-10) 特性多項式 〔順 402〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-11](guide/6.md#mat-11) 疎行列とベクトルの積 〔順 403〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-12](guide/6.md#mat-12) 半環上の行列積 〔順 404〕 レビュー待ち `math/matrix.hpp`
- [ ] [MAT-13](guide/6.md#mat-13) アフィン変換 〔順 405〕 レビュー待ち `math/matrix.hpp`

### CONV 畳み込みと集合関数

- [ ] [CONV-01](guide/6.md#conv-01) NTT 畳み込み 〔順 406〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-02](guide/6.md#conv-02) 整数畳み込み 〔順 407〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-03](guide/6.md#conv-03) 任意 mod 畳み込み 〔順 408〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-04](guide/6.md#conv-04) 実数 FFT 〔順 409〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-05](guide/6.md#conv-05) 巡回畳み込み 〔順 410〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-06](guide/6.md#conv-06) オンライン畳み込み 〔順 411〕 レビュー待ち `math/convolution.hpp`
- [ ] [CONV-07](guide/6.md#conv-07) 部分集合・上位集合ゼータ変換と逆変換 〔順 412〕 レビュー待ち `math/set_function.hpp`
- [ ] [CONV-08](guide/6.md#conv-08) AND・OR 畳み込み 〔順 413〕 レビュー待ち `math/set_function.hpp`
- [ ] [CONV-09](guide/6.md#conv-09) XOR 畳み込み 〔順 414〕 レビュー待ち `math/set_function.hpp`
- [ ] [CONV-10](guide/6.md#conv-10) 部分集合畳み込み 〔順 415〕 レビュー待ち `math/set_function.hpp`
- [ ] [CONV-11](guide/6.md#conv-11) 約数・倍数ゼータ変換と逆変換 〔順 416〕 レビュー待ち `math/set_function.hpp`
- [ ] [CONV-12](guide/6.md#conv-12) gcd・lcm 畳み込み 〔順 417〕 レビュー待ち `math/set_function.hpp`

### FPS 形式的冪級数と漸化式

- [ ] [FPS-01](guide/6.md#fps-01) 多項式の四則演算と剰余 〔順 418〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-02](guide/6.md#fps-02) 微分・積分 〔順 419〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-03](guide/6.md#fps-03) 逆数 〔順 420〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-04](guide/6.md#fps-04) log・exp 〔順 421〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-05](guide/6.md#fps-05) 整数乗 〔順 422〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-06](guide/6.md#fps-06) 平方根 〔順 423〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-07](guide/6.md#fps-07) 合成 〔順 424〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-08](guide/6.md#fps-08) 合成逆元 〔順 425〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-09](guide/6.md#fps-09) Taylor shift 〔順 426〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-10](guide/6.md#fps-10) 多点評価 〔順 427〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-11](guide/6.md#fps-11) 補間 〔順 428〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-12](guide/6.md#fps-12) 等間隔 Lagrange 補間 〔順 429〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-13](guide/6.md#fps-13) 有限差分 〔順 430〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-14](guide/6.md#fps-14) Kitamasa 法 〔順 431〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-15](guide/6.md#fps-15) Bostan-Mori 法 〔順 432〕 レビュー待ち `math/fps.hpp`
- [ ] [FPS-16](guide/6.md#fps-16) Berlekamp-Massey 法 〔順 433〕 レビュー待ち `math/fps.hpp`

### NUM 数値計算と統計

- [ ] [NUM-01](guide/6.md#num-01) 誤差付き比較 〔順 434〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-02](guide/6.md#num-02) Kahan 加算 〔順 435〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-03](guide/6.md#num-03) Simpson 積分 〔順 436〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-04](guide/6.md#num-04) Newton 法 〔順 437〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-05](guide/6.md#num-05) オンライン平均と分散 〔順 438〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-06](guide/6.md#num-06) 線形回帰 〔順 439〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-07](guide/6.md#num-07) 最小二乗法 〔順 440〕 レビュー待ち `math/numeric.hpp`
- [ ] [NUM-08](guide/6.md#num-08) 確率分布の畳み込み 〔順 441〕 レビュー待ち `math/numeric.hpp`

<a id="section-7"></a>

## 文字列・幾何

### STR 文字列の基本

- [ ] [STR-01](guide/7.md#str-01) 文字種と数字変換 〔順 197〕 レビュー待ち `string/string.hpp`
- [ ] [STR-02](guide/7.md#str-02) 区切り文字での分割と結合 〔順 198〕 レビュー待ち `string/string.hpp`
- [ ] [STR-03](guide/7.md#str-03) 文字列の置換 〔順 199〕 レビュー待ち `string/string.hpp`
- [ ] [STR-04](guide/7.md#str-04) 括弧の対応関係 〔順 200〕 レビュー待ち `string/string.hpp`
- [ ] [STR-05](guide/7.md#str-05) 式の構文解析 〔順 201〕 レビュー待ち `string/string.hpp`
- [ ] [STR-06](guide/7.md#str-06) Z-algorithm 〔順 202〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-07](guide/7.md#str-07) KMP と失敗関数 〔順 203〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-08](guide/7.md#str-08) Manacher 〔順 204〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-09](guide/7.md#str-09) 最小周期 〔順 205〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-10](guide/7.md#str-10) 辞書順最小巡回シフト 〔順 206〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-11](guide/7.md#str-11) 部分列オートマトン 〔順 207〕 レビュー待ち `string/string_algo.hpp`
- [ ] [STR-12](guide/7.md#str-12) Rolling Hash 〔順 208〕 レビュー待ち `string/rolling_hash.hpp`
- [ ] [STR-13](guide/7.md#str-13) 二次元 Rolling Hash 〔順 209〕 レビュー待ち `string/rolling_hash.hpp`

### INDEX 文字列索引

- [ ] [INDEX-01](guide/7.md#index-01) Trie 〔順 210〕 レビュー待ち `string/trie.hpp`
- [ ] [INDEX-02](guide/7.md#index-02) Aho-Corasick 〔順 211〕 レビュー待ち `string/aho_corasick.hpp`
- [ ] [INDEX-03](guide/7.md#index-03) Suffix Array 〔順 212〕 レビュー待ち `string/suffix_array.hpp`
- [ ] [INDEX-04](guide/7.md#index-04) LCP 配列と任意の接尾辞間 LCP 〔順 213〕 レビュー待ち `string/suffix_array.hpp`
- [ ] [INDEX-05](guide/7.md#index-05) 部分文字列の辞書順比較 〔順 442〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-06](guide/7.md#index-06) 異なる部分文字列の個数 〔順 443〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-07](guide/7.md#index-07) Suffix Automaton 〔順 444〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-08](guide/7.md#index-08) Suffix Tree 〔順 445〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-09](guide/7.md#index-09) 回文木 〔順 446〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-10](guide/7.md#index-10) Runs 列挙 〔順 447〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-11](guide/7.md#index-11) Lyndon 分解 〔順 448〕 レビュー待ち `string/string_index.hpp`
- [ ] [INDEX-12](guide/7.md#index-12) ワイルドカード文字列照合 〔順 449〕 レビュー待ち `string/string_index.hpp`

### GEO 平面幾何の基本

- [ ] [GEO-01](guide/7.md#geo-01) 整数点と実数点 〔順 450〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-02](guide/7.md#geo-02) 内積・外積・向き判定 〔順 451〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-03](guide/7.md#geo-03) 偏角ソート 〔順 452〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-04](guide/7.md#geo-04) 回転・射影・反射 〔順 453〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-05](guide/7.md#geo-05) 直線と線分の交差判定 〔順 454〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-06](guide/7.md#geo-06) 交点と重複区間 〔順 455〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-07](guide/7.md#geo-07) 点・直線・線分の距離 〔順 456〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-08](guide/7.md#geo-08) 多角形の面積 〔順 457〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-09](guide/7.md#geo-09) 点の内外判定 〔順 458〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-10](guide/7.md#geo-10) 凸包 〔順 459〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-11](guide/7.md#geo-11) 凸多角形内外判定 〔順 460〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-12](guide/7.md#geo-12) 回転キャリパーによる直径 〔順 461〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-13](guide/7.md#geo-13) 最近点対 〔順 462〕 レビュー待ち `geometry/geometry.hpp`
- [ ] [GEO-14](guide/7.md#geo-14) 格子点数（Pick の定理） 〔順 463〕 レビュー待ち `geometry/geometry.hpp`

### CIRCLE 円と発展幾何

- [ ] [CIRCLE-01](guide/7.md#circle-01) 円の位置関係 〔順 464〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-02](guide/7.md#circle-02) 円と直線・円同士の交点 〔順 465〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-03](guide/7.md#circle-03) 接線と共通接線 〔順 466〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-04](guide/7.md#circle-04) 外心・内心・垂心 〔順 467〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-05](guide/7.md#circle-05) 最小包含円 〔順 468〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-06](guide/7.md#circle-06) 円の共通部分面積 〔順 469〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-07](guide/7.md#circle-07) 凸多角形の切断 〔順 470〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-08](guide/7.md#circle-08) 半平面共通部分 〔順 471〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-09](guide/7.md#circle-09) Minkowski 和 〔順 472〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-10](guide/7.md#circle-10) Voronoi 図 〔順 473〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-11](guide/7.md#circle-11) Delaunay 三角形分割 〔順 474〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-12](guide/7.md#circle-12) Manhattan 距離の座標変換 〔順 475〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-13](guide/7.md#circle-13) 三次元ベクトルと外積 〔順 476〕 レビュー待ち `geometry/circle.hpp`
- [ ] [CIRCLE-14](guide/7.md#circle-14) 三次元凸包 〔順 477〕 レビュー待ち `geometry/circle.hpp`
