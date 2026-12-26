# 型引数の共通仕様

利用者が選ぶ値型はテンプレートで変更できるようにする。通常の変数宣言では型引数を省略できるようにし、既存の明示指定も維持する。新規実装と既存項目のレビューの両方に適用する。

## 型の決め方

- 明示した型を優先する。入力から型が自然に決まる関数や、演算と単位元を渡す SegTree は型推論を使う。
- 推論材料がない整数の重み・集計値・キー・辞書の値には、既存の Graph に合わせて long long を既定とする。実数専用の値は double を基本とする。既に意味のある既定型がある場合は維持する。
- 入力要素と累積結果は別に選べるようにする。PrefixSum や Fenwick に vector<int> を渡す場合も、集計型を省略したら long long で足す。演算の途中で int に戻さない。小数や modint を集計するときは集計型を明示する。
- 添字・頂点番号、ビット幅に意味のある内部表現、BigInt の内部ブロックは別扱い。対応する型の条件をヘッダに書く。例えば整数専用のハッシュ表では、型を選べる範囲も整数キーに限る。
- テンプレートの既定型と、値の初期化は独立に扱う。既存の初期値・単位元・番兵の意味は変更しない。

## 最優先　行列の型と演算（MAT-01〜07・10〜12）

動的・疎行列の既定要素型は long long を提案する。固定長は既存の型引数順を維持し、サイズだけでも宣言できる別名を追加する。以下は変更後の目標。

```cpp
using namespace amentorimaru;
Matrix a(2, 3);                   // Matrix<long long>
Matrix b(2, 3, 0.5);              // Matrix<double>（初期値から推論）
Matrix<> c(2, 3, 0);              // 既定型を明示。Matrix c(2,3,0) なら int
Matrix<modint998244353> d(2, 2);
SparseMatrix s(5, 8);             // SparseMatrix<long long>
FixedMatrix<double, 3> f;         // 既存 API
StaticMatrix<3> g;                // 提案する別名。FixedMatrix<long long, 3>
auto id = Matrix<>::identity(3);
```

### レビューで見つかった修正点

1. 型省略。C++20 で Matrix a(2,2) と SparseMatrix s(2,2) の推論が失敗する。既定型、明示型、初期値・二次元 vector からの推論をそれぞれ型検査する。
2. 整数除算。行列 [[2,1],[1,1]] の determinant は double と modint998244353 で 1、long long で誤って 2 となった。整数で 1÷2 が 0 になるため。加減乗算・非負整数累乗・det2/ det3 は整数可。一般の行列式・掃き出し・逆行列・連立方程式・階数・核・現行の特性多項式は体上の演算を前提とする。組み込み整数型での誤用はコンパイル時に明示的に拒否するか、整数用の正しい別実装を使う。暗黙に double へ変換しない。modint は素数法を前提にする。
3. 不要な二乗。1×1 の long long 行列 [4000000000] の pow(1) で、答えは収まるのに最終反復の二乗で UBSan が符号付きオーバーフローを検出した。Matrix と FixedMatrix とも、指数を右シフトした後、残りがある場合だけ二乗する。pow(0) が単位行列、pow(1) が入力と一致し、両方とも UBSan で異常がないことを確認する。必要な中間積は利用者が型の範囲に収める。

## Mod の第一候補は 998244353

剰余計算専用の API は、型を推論できず法を省略した場合に固定法 998244353 を使う。次の候補は 1000000007。問題で法が指定されていればそれに合わせる。普通の Matrix の既定型は long long のまま。整数の結果が知らないうちに剰余にならないようにする。

### 現在使える書き方

```cpp
#include "math/modint.hpp"
#include "math/matrix.hpp"
#include "math/combinatorics.hpp"
#include <cassert>

int main() {
    namespace am = amentorimaru;
    using mint = am::modint998244353;
    am::Matrix<mint> a(2, 2);
    a.a = {{2, 1}, {1, 1}};
    assert(am::determinant(a) == mint(1));
    assert(a.pow(2)[0][0] == mint(5));
    am::Factorials<mint> f(10);
    assert(f.C(10, 3).val() == 120);
    assert(mint(-1).val() == 998244352);
    assert(am::modint1000000007(-1).val() == 1000000006);
    assert(am::StaticModInt<17>(20).val() == 3);
    am::modint::set_mod(13);
    assert(am::modint(20).val() == 7);
    assert(mint(20).val() == 20);
}
```

親リポジトリの base.cpp は ACL の mint が 1000000007、mint2 が 998244353。既存解答への影響を避け、上の例では関数内で型を指定する。実行時の法は値を作る前に設定し、変更前の値や階乗表を再利用しない。

### 実装担当向けの受け入れ条件

- StaticModInt<> は modint998244353 と同じ型。既存の modint は動的な法のまま残す。
- ModMatrix<> は Matrix<modint998244353> の別名とし、ModMatrix<1000000007> でも使えるようにする。行列式・逆行列の検証には両方の素数法を使う。
- Factorials f(10) と binom_large_n(10, 3) は固定法 998244353 を既定とし、型の明示指定も残す。動的な法を変更しても既定型の結果が変わらないことを確認する。
- 任意法を使える演算と、素数法や特定の変換長を必要とする演算は区別する。NTT の対応法を無条件には広げない。

## 宣言例と受け入れ条件

以下は移行後の目標。変数宣言では C++17 以降のクラステンプレート引数推論を利用する。関数の引数型など推論できない場所で既定型を使う場合は Graph<> のように書く。

```cpp
#include "graph/graph.hpp"
#include "graph/weighted_dsu.hpp"
#include "array/prefix_sum.hpp"
#include "data_structure/fenwick.hpp"
#include "data_structure/hash_table.hpp"
#include <type_traits>
#include <vector>

int main() {
    using namespace amentorimaru;
    Graph g(4);
    Graph<double> weighted(4);
    WeightedDSU d(4);
    Fenwick bit(4);
    Fenwick<int> small(4);
    HashSet seen;
    HashMap freq;
    HashMap<int> by_id;
    HashMap<int, double> score;
    std::vector<int> a{2000000000, 2000000000};
    PrefixSum sums(a);
    Fenwick from_array(a);
    static_assert(std::is_same_v<decltype(g), Graph<long long>>);
    static_assert(std::is_same_v<decltype(d), WeightedDSU<long long>>);
    static_assert(std::is_same_v<decltype(bit), Fenwick<long long>>);
    static_assert(std::is_same_v<decltype(seen), HashSet<long long>>);
    static_assert(std::is_same_v<decltype(freq), HashMap<long long, long long>>);
    static_assert(std::is_same_v<decltype(by_id), HashMap<int, long long>>);
    static_assert(std::is_same_v<decltype(sums), PrefixSum<long long>>);
    static_assert(std::is_same_v<decltype(from_array), Fenwick<long long>>);
    return sums.sum(0, 2) != 4000000000LL || from_array.sum(0, 2) != 4000000000LL;
}
```

## レビュー順

1. 上記の行列を最優先とする。続いて HashSet・HashMap、Fenwick・RangeAddFenwick、PrefixSum 系、WeightedDSU から対応する。Graph は既定型の回帰確認に使う。
2. 多次元版、いもす、区間更新、木・グラフの重みなども同じ基準で確認する。
3. 既定型・明示型・入力からの推論をそれぞれコンパイルし、境界値で結果も照合する。型を固定する必要がある場合は理由と範囲を利用例に添える。

## 実装状況（実装班、2026-12-26）

レビュー担当の再検証待ち。回帰テストは [types_defaults.cpp](../test/unit/types_defaults.cpp) ほか各 test/unit にある。

- **行列（初回の指摘はすべて修正済み）**
  - 型省略：`Matrix a(2,3)` と `SparseMatrix s(5,8)` は long long、`StaticMatrix<3>` は `FixedMatrix<long long,3>`、`ModMatrix<>` と `ModMatrix<1000000007>`。
  - 整数除算：掃き出し系は組み込み整数型を static_assert で拒否する。対象は gaussian_elimination、inverse、solve_linear、matrix_rank、kernel_basis、characteristic_polynomial。
  - determinant：整数型は Z/2^w 上の消去法で計算する。2 の指数が最小の軸を選び、奇数部分の逆元だけを使う。真の値が型に収まればその値、符号なし型なら 2^w を法とした値になる。int、符号なし、`__int128` 系、厳密な `-std=c++20` のどれでも正しい。
  - 0×0 の inverse は 0×0 を返す。
  - pow：最後の不要な二乗をしない。
- **剰余**
  - `StaticModInt<>` は `modint998244353` と同じ型。`Factorials f(10)` と `binom_large_n(10,3)` は固定法 998244353 を使い、動的な法の変更に影響されない。
  - power_sum：法が k+2 以下なら周期で計算する。判定は long long で行う。
- **集計型の推論**：型を省略して列から作ると、集計型は `default_sum_t<要素型>` になる（int → long long）。明示した集計型でも異なる要素型の列を受け取る。対象は次の 4 つ。
  - PrefixSum 系
  - Fenwick
  - RangeAssignSum・RangeAffineSum
  - WeightedWaveletMatrix（重みだけ。キー型は元の型のまま）
- **集成体の推論**：`Point2 p{50000,0}`、`Point3 q{1,2,3}`、`LinearFractional f{1,2,3,4}` は C++17 でも C++20 でも long long になる。実数の初期値は std::common_type で決めた共通型のまま（double を含めば double、float だけなら float、long double を含めば long double）、明示した型はその型。共通型に default_sum_t をかける `default_coord_t` を使い、同じ型の推論ガイドを置いて C++20 の集成体推論より優先させている。
- **関数の既定**：
  - `read`・`read_vec`・`read_mat`・`infinity` の型は long long。
  - `knuth_dp`・`interval_dp`・`larsch` の T は、省略すると cost の戻り値型から推論する（整数は 64 bit）。
  - 剰余を取る関数は法を省略すると 998244353。対象は convolution_mod、fibonacci、count_spanning_trees、count_arborescences。
  - 整数 4 引数の `geometric_sum(a, r, k, m)` は第 4 引数を必ず法として扱う。単位元を渡す環用は `geometric_sum_with_one`。
