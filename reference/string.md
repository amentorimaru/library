# 文字列（`string/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## string/aho_corasick.hpp

INDEX-02 Aho-Corasick

```cpp
#include "string/aho_corasick.hpp"
```

- **AhoCorasick**　`struct AhoCorasick`<br>複数パターンの一括検索（Aho-Corasick）
  - `AhoCorasick(const std::vector<std::string>& words, int sigma_ = 26, char base_ = 'a')`<br>空でない単語の辞書から作る（文字は base から sigma 種）。O(辞書総長 × σ)
  - `int next(int state, char ch) const`<br>状態 state から文字 ch で移る状態を返す。O(1)
  - `const std::vector<int>& terminal(int state) const`<br>状態 state で終わる単語の番号の列を返す。O(1)
  - `std::vector<std::pair<int, int>> match(const std::string& text) const`<br>text 中の一致 {開始位置, 単語番号} を返す。O(|text| + 出力数)
  - `std::vector<long long> count(const std::string& text) const`<br>各単語の text 中の出現回数（重なりも数える）を返す。O(|text| + 状態数)

## string/rolling_hash.hpp

STR-12 Rolling Hash / STR-13 二次元 Rolling Hash / STR-12b 末尾の追加・削除と回文判定ができる Rolling Hash

```cpp
#include "string/rolling_hash.hpp"
```

- `bool is_primitive_root(std::uint64_t b)`<br>b が法 2^61 − 1 の原始根か（2^61 − 2 = 2·3²·5²·7·11·13·31·41·61·151·331·1321）。O(log)
- `std::uint64_t rolling_hash_base()`<br>RollingHash・DynamicRollingHash で共有する既定の基数（実行ごとの乱数の原始根）を返す。O(1)
- **RollingHash**　`struct RollingHash`<br>Rolling Hash（法 2^61 − 1）
  - `template <typename S> explicit RollingHash(const S& s, std::uint64_t base_ = 0)`<br>文字列か整数列 s から作る（別の文字列と比べるときは base を共有する）。O(n)
  - `int size() const`<br>長さを返す。O(1)
  - `std::uint64_t get(int l, int r) const`<br>[l, r) のハッシュを返す。O(1)
  - `bool same(int l1, int r1, int l2, int r2) const`<br>同じ長さの 2 区間のハッシュが一致するか。O(1)
  - `int lcp(int i, int j) const`<br>s[i..] と s[j..] の最長共通接頭辞長を返す。O(log n)
- **RollingHash2D**　`struct RollingHash2D`<br>二次元 Rolling Hash
  - `template <typename G> explicit RollingHash2D(const G& g, std::uint64_t br_ = 0, std::uint64_t bc_ = 0)`<br>盤面 g から作る。O(HW)
  - `std::uint64_t get(int r0, int c0, int r1, int c1) const`<br>矩形 [r0, r1) × [c0, c1) のハッシュを返す。O(1)
- **DynamicRollingHash**　`struct DynamicRollingHash`<br>末尾の追加・削除ができ、区間の回文判定もできる Rolling Hash
  - `explicit DynamicRollingHash(std::uint64_t base_ = 0)`<br>空の列で作る（別の列と比べるときは base を共有する）。O(1)
  - `template <typename S, typename = decltype(std::declval<const S&>().size())> explicit DynamicRollingHash(const S& s, std::uint64_t base_ = 0)`<br>文字列か整数列 s で作る。O(n)
  - `void reserve(std::size_t n)`<br>長さ n までの領域を確保する。O(n)
  - `int size() const`<br>長さを返す。O(1)
  - `template <typename C> void push_back(const C& c0)`<br>末尾に c を加える。償却 O(1)
  - `void pop_back()`<br>末尾を削除する（空でないこと）。O(1)
  - `std::uint64_t hash() const`<br>全体のハッシュを返す。O(1)
  - `std::uint64_t get(int l, int r) const`<br>[l, r) のハッシュ（同じ基数の RollingHash::get と同じ値）を返す。O(1)
  - `bool same(int l1, int r1, int l2, int r2) const`<br>同じ長さの 2 区間のハッシュが一致するか。O(1)
  - `bool is_palindrome(int l, int r) const`<br>[l, r) が回文か（前から読んだハッシュと後ろから読んだハッシュを比べる）。O(1)
  - `bool is_palindrome() const`<br>全体が回文か。O(1)
  - `int lcp(int i, int j) const`<br>s[i..] と s[j..] の最長共通接頭辞長を返す。O(log n)

## string/string.hpp

STR-01 文字種と数字変換 / STR-02 分割と結合 / STR-03 文字列の置換 / STR-04 括弧の対応関係

```cpp
#include "string/string.hpp"
```

- `bool is_digit(char c)`<br>'0'〜'9' か。O(1)
- `bool is_lower(char c)`<br>'a'〜'z' か。O(1)
- `bool is_upper(char c)`<br>'A'〜'Z' か。O(1)
- `bool is_alpha(char c)`<br>英字か。O(1)
- `int char_value(char c)`<br>文字の 36 進の桁値を返す（それ以外は −1）。O(1)
- `char value_char(int v, bool upper = false)`<br>桁値 v（0..35）の文字を返す。O(1)
- `std::vector<std::string> split(const std::string& s, char delim)`<br>delim で区切った部分列を返す（空の部分も残す）。O(n)
- `std::string join(const std::vector<std::string>& words, const std::string& sep)`<br>words を sep でつないだ文字列を返す。O(出力長)
- `std::string replace_all(const std::string& s, const std::string& from, const std::string& to)`<br>from を左から重ならないように to に置き換える。O(|s| + 出力長)
- `std::optional<std::vector<int>> match_brackets(const std::string& s, const std::string& pairs = "()[]{}")`<br>各括弧の対応する位置を返す（括弧以外は −1、対応が取れなければ nullopt）。O(n)
- **ExprTree**　`struct ExprTree`<br>式の構文木（節点 nodes と根 root）
- `std::optional<ExprTree> parse_expression(const std::string& s)`<br>整数・四則・単項 ±・括弧の式を構文解析する（エラーなら nullopt）。O(n)
- `std::optional<long long> evaluate(const ExprTree& t)`<br>構文木を long long で計算する（0 除算なら nullopt）。O(n)

## string/string_algo.hpp

STR-06 Z-algorithm / STR-07 KMP と失敗関数 / STR-08 Manacher / STR-09 最小周期

```cpp
#include "string/string_algo.hpp"
```

- `template <typename S> std::vector<int> z_algorithm(const S& s)`<br>z[i] = s と s[i..] の最長共通接頭辞長を返す（Z-algorithm）。O(n)
- `template <typename S> std::vector<int> prefix_function(const S& s)`<br>失敗関数（最長の真の接頭辞かつ接尾辞の長さ）を返す。O(n)
- `template <typename S> std::vector<int> kmp_search(const S& text, const S& pat)`<br>pat が現れる開始位置をすべて返す（KMP）。O(n + m)
- `template <typename S> std::pair<std::vector<int>, std::vector<int>> manacher(const S& s)`<br>各中心の回文半径 {奇数長, 偶数長} を返す（Manacher）。O(n)
- `template <typename S> int minimum_period(const S& s)`<br>最小周期を返す。O(n)
- `template <typename S> int min_rotation(const S& s)`<br>辞書順最小の巡回シフトの開始位置を返す。O(n)
- **SubsequenceAutomaton**　`struct SubsequenceAutomaton`<br>部分列オートマトン（next[i][c] は i 以降で c が最初に現れる位置）
  - `explicit SubsequenceAutomaton(const std::string& s, int sigma_ = 26, char base_ = 'a')`<br>s から作る。O(n σ)
  - `bool contains(const std::string& t) const`<br>t が s の部分列か。O(|t|)

## string/string_index.hpp

INDEX-05 部分文字列の辞書順比較 / INDEX-06 異なる部分文字列の個数 / INDEX-07 Suffix Automaton

```cpp
#include "string/string_index.hpp"
```

- **SubstringCompare**　`struct SubstringCompare`<br>部分文字列どうしの辞書順比較
  - `template <typename S> explicit SubstringCompare(const S& s)`<br>s から作る。O(n log n)
  - `int compare(int l1, int r1, int l2, int r2) const`<br>s[l1, r1) と s[l2, r2) を比べて −1 / 0 / 1 を返す。O(1)
- `template <typename S> long long count_distinct_substrings(const S& s)`<br>異なる空でない部分文字列の個数を返す。O(n log n)
- **SuffixAutomaton**　`struct SuffixAutomaton`<br>Suffix Automaton
  - `SuffixAutomaton(const std::string& s, int sigma_ = 26, int base_ = 'a')`<br>s から作る。O(n σ)
  - `void extend(int c)`<br>末尾に文字 c（0 始まりの番号）を加える。O(σ) 償却
  - `bool contains(const std::string& t) const`<br>t が部分文字列か。O(|t|)
  - `long long distinct_substrings() const`<br>異なる空でない部分文字列の個数を返す。O(状態数)
  - `std::pair<int, int> longest_common_substring(const std::string& t) const`<br>t との最長共通部分文字列 {長さ, t 側の終了位置} を返す。O(|t|)
- **SuffixTree**　`template <typename S> struct SuffixTree`<br>接尾辞配列と LCP から作る圧縮接尾辞木
  - **Node**　`struct Node`<br>節点（文字数 depth、接尾辞配列上の範囲 [l, r)、親 parent、子 children）
  - `explicit SuffixTree(const S& s_)`<br>s から作る。O(n log n)
  - `std::pair<int, int> find(const S& t) const`<br>t で始まる接尾辞の接尾辞配列上の範囲 {l, r} を返す。O(|t| log σ)
  - `std::vector<int> occurrences(const S& t) const`<br>t の出現位置を昇順に返す。O(|t| log σ + 出力数)
- **PalindromicTree**　`struct PalindromicTree`<br>回文木（Eertree）
  - **Node**　`struct Node`<br>節点（長さ len、最長の真の回文接尾辞 link、遷移 next、末尾として現れた回数 count）
  - `PalindromicTree()`<br>空の回文木を作る
  - `bool add(int c)`<br>末尾に文字 c を加え、新しい回文ができたら true。償却 O(log σ)
  - `int distinct() const`<br>異なる回文の個数を返す。O(1)
  - `std::vector<long long> total_counts() const`<br>各回文の出現回数を返す。O(節点数)
- `template <typename S> std::vector<std::tuple<int, int, int>> runs(const S& s)`<br>極大反復（runs）{最小周期 p, l, r} の列を返す。O(n log n)
- `template <typename S> std::vector<int> lyndon_factorization(const S& s)`<br>Lyndon 分解の境界の列を返す。O(n)
- `std::vector<int> wildcard_match(const std::string& text, const std::string& pat, char wc = '?')`<br>pat の wc を任意の 1 文字としたときの一致位置を返す。O(nm)
- `std::vector<int> wildcard_match_fft(const std::string& text, const std::string& pat, char wc = '?')`<br>text と pat の両方の wc を任意の 1 文字としたときの一致位置を返す（乱択）。O((n + m) log(n + m))

## string/suffix_array.hpp

INDEX-03 Suffix Array / INDEX-04 LCP 配列と任意の接尾辞間 LCP

```cpp
#include "string/suffix_array.hpp"
```

- `template <typename S> std::vector<int> suffix_array(const S& s)`<br>接尾辞配列（辞書順に並べた接尾辞の開始位置）を返す。O(n log n)
- `template <typename S> std::vector<int> lcp_array(const S& s, const std::vector<int>& sa)`<br>隣り合う接尾辞の LCP 配列を返す。O(n)
- **SuffixLCP**　`struct SuffixLCP`<br>接尾辞配列・順位・LCP と、任意の 2 接尾辞の LCP
  - メンバ　`std::vector<int> sa, rank, lcp`<br>接尾辞配列 sa、順位 rank、LCP 配列 lcp
  - `template <typename S> explicit SuffixLCP(const S& s)`<br>s から作る。O(n log n)
  - `int lcp_of(int i, int j) const`<br>s[i..] と s[j..] の最長共通接頭辞長を返す。O(1)

## string/trie.hpp

INDEX-01 Trie

```cpp
#include "string/trie.hpp"
```

- **Trie**　`struct Trie`<br>Trie（単語の多重集合と接頭辞の個数）
  - **Node**　`struct Node`<br>節点（子 next、通る単語数 pass、終わる単語数 end）
  - `explicit Trie(int sigma_ = 26, char base_ = 'a')`<br>文字 base から sigma 種の空の Trie を作る
  - `void insert(const std::string& w)`<br>単語 w を 1 個加える。O(|w|)
  - `int find(const std::string& p) const`<br>p をたどった節点を返す（無ければ −1）。O(|p|)
  - `int count(const std::string& w) const`<br>w と等しい単語の個数を返す。O(|w|)
  - `int count_prefix(const std::string& p) const`<br>p で始まる単語の個数を返す。O(|p|)
  - `bool erase(const std::string& w)`<br>w を 1 個減らし、あれば true。O(|w|)
