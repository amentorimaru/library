#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/string_index.hpp

// INDEX-05 部分文字列の辞書順比較 / INDEX-06 異なる部分文字列の個数 / INDEX-07 Suffix Automaton
// INDEX-08 Suffix Tree / INDEX-09 回文木 / INDEX-10 Runs 列挙 / INDEX-11 Lyndon 分解
// INDEX-12 ワイルドカード文字列照合
// 区間は半開区間 [l, r)。
//
// - SubstringCompare c(s)  compare(l1, r1, l2, r2) は s[l1, r1) と s[l2, r2) の辞書順比較（-1 / 0 / 1）。
//   SuffixLCP を内部に持つ。構築 O(n log n)、質問 O(1)
// - count_distinct_substrings(s)  異なる空でない部分文字列の個数。O(n log n)
// - SuffixAutomaton sam(s, sigma = 26, base = 'a')  contains(t)（t が部分文字列か）、distinct_substrings()、
//   longest_common_substring(t)（{長さ, t 側の終了位置}）。構築 O(n σ)、質問 O(|t|)
// - SuffixTree st(s)  接尾辞配列と LCP から作る圧縮接尾辞木。nodes[v] = {depth, l, r, parent, children}
//   （[l, r) は接尾辞配列上の範囲、depth は根からの文字数）。find(t) は t で始まる接尾辞の接尾辞配列上の範囲 {l, r}、
//   occurrences(t) は出現位置の昇順列。構築 O(n log n)、検索 O(|t| log σ + 出力数)
// - PalindromicTree pt  add(c) で末尾に文字を足し、新しい回文ができたら真。distinct() は異なる回文の数、
//   nodes[v] は {len, link, next, count}（count は末尾として現れた回数。total_counts() で各回文の出現数）。
//   合計 O(n log σ)
// - runs(s)  {最小周期 p, l, r} の列（r - l >= 2p の極大反復）を (p, l, r) の辞書順で。Lyndon 配列と LCE で O(n log n)
// - lyndon_factorization(s)  分解の境界 0 = a_0 < … < a_k = n。Duval 法 O(n)
// - wildcard_match(text, pat, wc = '?')  pat の wc は任意の 1 文字に一致。全一致位置。直接照合 O(nm)
//   wildcard_match_fft(text, pat, wc = '?')  text と pat の両方に wc を許す。乱択ハッシュと NTT で O((n + m) log)、
//   誤判定確率は 1 位置あたり約 1/998244353

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "../math/convolution.hpp"
#include "../random/random.hpp"
#include "suffix_array.hpp"

namespace amentorimaru {

/// 部分文字列どうしの辞書順比較
struct SubstringCompare {
  SuffixLCP q;
  /// s から作る。O(n log n)
  template <typename S>
  explicit SubstringCompare(const S& s) : q(s) {}
  /// s[l1, r1) と s[l2, r2) を比べて −1 / 0 / 1 を返す。O(1)
  int compare(int l1, int r1, int l2, int r2) const {
    const int a = r1 - l1, b = r2 - l2;
    int l = (a == 0 || b == 0) ? 0 : std::min({q.lcp_of(l1, l2), a, b});
    if (l == a && l == b) return 0;
    if (l == a) return -1;
    if (l == b) return 1;
    return q.rank[static_cast<std::size_t>(l1 + l)] < q.rank[static_cast<std::size_t>(l2 + l)] ? -1 : 1;
  }
};

/// 異なる空でない部分文字列の個数を返す。O(n log n)
template <typename S>
long long count_distinct_substrings(const S& s) {
  const long long n = static_cast<long long>(s.size());
  if (n == 0) return 0;
  auto sa = suffix_array(s);
  auto lcp = lcp_array(s, sa);
  long long res = n * (n + 1) / 2;
  for (int x : lcp) res -= x;
  return res;
}

/// Suffix Automaton
struct SuffixAutomaton {
  int sigma, base;
  std::vector<int> len, link, nxt;  // nxt[v * sigma + c]
  int last = 0;
  /// s から作る。O(n σ)
  SuffixAutomaton(const std::string& s, int sigma_ = 26, int base_ = 'a') : sigma(sigma_), base(base_) {
    new_node(0, -1);
    for (char ch : s) extend(static_cast<int>(static_cast<unsigned char>(ch)) - base);
  }
  int new_node(int l, int lk) {
    len.push_back(l), link.push_back(lk);
    nxt.resize(nxt.size() + static_cast<std::size_t>(sigma), -1);
    return static_cast<int>(len.size()) - 1;
  }
  int& go(int v, int c) { return nxt[static_cast<std::size_t>(v) * static_cast<std::size_t>(sigma) + static_cast<std::size_t>(c)]; }
  int go(int v, int c) const { return nxt[static_cast<std::size_t>(v) * static_cast<std::size_t>(sigma) + static_cast<std::size_t>(c)]; }
  /// 末尾に文字 c（0 始まりの番号）を加える。O(σ) 償却
  void extend(int c) {
    assert(0 <= c && c < sigma);
    int cur = new_node(len[static_cast<std::size_t>(last)] + 1, 0);
    int p = last;
    while (p >= 0 && go(p, c) < 0) go(p, c) = cur, p = link[static_cast<std::size_t>(p)];
    if (p >= 0) {
      int q = go(p, c);
      if (len[static_cast<std::size_t>(p)] + 1 == len[static_cast<std::size_t>(q)]) {
        link[static_cast<std::size_t>(cur)] = q;
      } else {
        int cl = new_node(len[static_cast<std::size_t>(p)] + 1, link[static_cast<std::size_t>(q)]);
        for (int k = 0; k < sigma; k++) go(cl, k) = go(q, k);
        while (p >= 0 && go(p, c) == q) go(p, c) = cl, p = link[static_cast<std::size_t>(p)];
        link[static_cast<std::size_t>(q)] = link[static_cast<std::size_t>(cur)] = cl;
      }
    }
    last = cur;
  }
  /// t が部分文字列か。O(|t|)
  bool contains(const std::string& t) const {
    int v = 0;
    for (char ch : t) {
      int c = static_cast<int>(static_cast<unsigned char>(ch)) - base;
      if (c < 0 || c >= sigma) return false;
      v = go(v, c);
      if (v < 0) return false;
    }
    return true;
  }
  /// 異なる空でない部分文字列の個数を返す。O(状態数)
  long long distinct_substrings() const {
    long long r = 0;
    for (std::size_t v = 1; v < len.size(); v++) r += len[v] - len[static_cast<std::size_t>(link[v])];
    return r;
  }
  /// t との最長共通部分文字列 {長さ, t 側の終了位置} を返す。O(|t|)
  std::pair<int, int> longest_common_substring(const std::string& t) const {
    int v = 0, l = 0, best = 0, end = 0;
    for (int i = 0; i < static_cast<int>(t.size()); i++) {
      int c = static_cast<int>(static_cast<unsigned char>(t[static_cast<std::size_t>(i)])) - base;
      if (c < 0 || c >= sigma) {
        v = 0, l = 0;
        continue;
      }
      while (v > 0 && go(v, c) < 0) v = link[static_cast<std::size_t>(v)], l = len[static_cast<std::size_t>(v)];
      if (go(v, c) >= 0) v = go(v, c), l++;
      if (l > best) best = l, end = i + 1;
    }
    return {best, end};
  }
};

/// 接尾辞配列と LCP から作る圧縮接尾辞木
template <typename S>
struct SuffixTree {
  /// 節点（文字数 depth、接尾辞配列上の範囲 [l, r)、親 parent、子 children）
  struct Node {
    int depth, l, r, parent;
    std::vector<int> children;
  };
  S s;
  std::vector<int> sa, lcp;
  std::vector<Node> nodes;
  /// s から作る。O(n log n)
  explicit SuffixTree(const S& s_) : s(s_), sa(suffix_array(s_)), lcp(lcp_array(s_, sa)) {
    const int n = static_cast<int>(s.size());
    nodes.push_back({0, 0, n, -1, {}});
    // 葉を sa 順に並べ、LCP の単調スタックで内部節点を作る
    std::vector<int> st{0};
    for (int i = 0; i < n; i++) {
      int h = i == 0 ? 0 : lcp[static_cast<std::size_t>(i - 1)];
      int last = -1;
      while (nodes[static_cast<std::size_t>(st.back())].depth > h) {
        last = st.back();
        st.pop_back();
        nodes[static_cast<std::size_t>(last)].r = i;
        if (nodes[static_cast<std::size_t>(st.back())].depth < h) {
          // last と st.back() の間に深さ h の節点を挟む
          int v = static_cast<int>(nodes.size());
          nodes.push_back({h, nodes[static_cast<std::size_t>(last)].l, i, st.back(), {}});
          nodes[static_cast<std::size_t>(last)].parent = v;
          st.push_back(v);
        } else {
          nodes[static_cast<std::size_t>(last)].parent = st.back();
        }
      }
      (void)last;
      int leaf = static_cast<int>(nodes.size());
      nodes.push_back({n - sa[static_cast<std::size_t>(i)], i, i + 1, st.back(), {}});
      if (nodes[static_cast<std::size_t>(leaf)].depth == nodes[static_cast<std::size_t>(st.back())].depth) {
        // 接尾辞が内部節点そのもの（空接尾辞は無いので起こるのは重複の無い場合のみ）
      }
      st.push_back(leaf);
    }
    while (st.size() > 1) {
      int v = st.back();
      st.pop_back();
      nodes[static_cast<std::size_t>(v)].r = n;
      nodes[static_cast<std::size_t>(v)].parent = st.back();
    }
    for (int v = 1; v < static_cast<int>(nodes.size()); v++) nodes[static_cast<std::size_t>(nodes[static_cast<std::size_t>(v)].parent)].children.push_back(v);
    for (auto& nd : nodes)
      std::sort(nd.children.begin(), nd.children.end(), [&](int a, int b) { return nodes[static_cast<std::size_t>(a)].l < nodes[static_cast<std::size_t>(b)].l; });
  }
  // 節点 v の depth 文字目（0 始まり）
  auto char_at(int v, int d) const { return s[static_cast<std::size_t>(sa[static_cast<std::size_t>(nodes[static_cast<std::size_t>(v)].l)] + d)]; }
  /// t で始まる接尾辞の接尾辞配列上の範囲 {l, r} を返す。O(|t| log σ)
  std::pair<int, int> find(const S& t) const {
    int v = 0, d = 0;
    const int m = static_cast<int>(t.size());
    while (d < m) {
      const Node& nd = nodes[static_cast<std::size_t>(v)];
      if (d < nd.depth) {
        if (char_at(v, d) != t[static_cast<std::size_t>(d)]) return {0, 0};
        d++;
        continue;
      }
      // 子を二分探索（子は接尾辞配列順 = 次の文字の昇順）
      int lo = 0, hi = static_cast<int>(nd.children.size());
      while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (char_at(nd.children[static_cast<std::size_t>(mid)], d) < t[static_cast<std::size_t>(d)]) lo = mid + 1;
        else hi = mid;
      }
      if (lo == static_cast<int>(nd.children.size()) || char_at(nd.children[static_cast<std::size_t>(lo)], d) != t[static_cast<std::size_t>(d)]) return {0, 0};
      v = nd.children[static_cast<std::size_t>(lo)];
      d++;
    }
    return {nodes[static_cast<std::size_t>(v)].l, nodes[static_cast<std::size_t>(v)].r};
  }
  /// t の出現位置を昇順に返す。O(|t| log σ + 出力数)
  std::vector<int> occurrences(const S& t) const {
    auto [l, r] = find(t);
    std::vector<int> res(sa.begin() + l, sa.begin() + r);
    std::sort(res.begin(), res.end());
    return res;
  }
};

/// 回文木（Eertree）
struct PalindromicTree {
  /// 節点（長さ len、最長の真の回文接尾辞 link、遷移 next、末尾として現れた回数 count）
  struct Node {
    int len, link;
    std::map<int, int> next;
    long long count = 0;
  };
  std::vector<Node> nodes;
  std::vector<int> s;
  int last = 1;
  /// 空の回文木を作る
  PalindromicTree() {
    nodes.push_back({-1, 0, {}, 0});  // 0: 長さ -1 の根
    nodes.push_back({0, 0, {}, 0});   // 1: 空回文
  }
  int find(int v) const {
    const int i = static_cast<int>(s.size()) - 1;
    while (true) {
      int l = nodes[static_cast<std::size_t>(v)].len;
      if (i - 1 - l >= 0 && s[static_cast<std::size_t>(i - 1 - l)] == s[static_cast<std::size_t>(i)]) return v;
      if (l == -1) return v;
      v = nodes[static_cast<std::size_t>(v)].link;
    }
  }
  /// 末尾に文字 c を加え、新しい回文ができたら true。償却 O(log σ)
  bool add(int c) {
    s.push_back(c);
    int p = find(last);
    auto it = nodes[static_cast<std::size_t>(p)].next.find(c);
    if (it != nodes[static_cast<std::size_t>(p)].next.end()) {
      last = it->second;
      nodes[static_cast<std::size_t>(last)].count++;
      return false;
    }
    int v = static_cast<int>(nodes.size());
    int len = nodes[static_cast<std::size_t>(p)].len + 2;
    int lk = 1;
    if (len > 1) {
      int q = find(nodes[static_cast<std::size_t>(p)].link);
      lk = nodes[static_cast<std::size_t>(q)].next.at(c);
    }
    nodes.push_back({len, lk, {}, 1});
    nodes[static_cast<std::size_t>(p)].next[c] = v;
    last = v;
    return true;
  }
  /// 異なる回文の個数を返す。O(1)
  int distinct() const { return static_cast<int>(nodes.size()) - 2; }
  // 各節点の出現回数（接尾辞リンクに沿って足し上げる）
  /// 各回文の出現回数を返す。O(節点数)
  std::vector<long long> total_counts() const {
    std::vector<long long> c(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); i++) c[i] = nodes[i].count;
    for (std::size_t i = nodes.size(); i-- > 2;) c[static_cast<std::size_t>(nodes[i].link)] += c[i];
    return c;
  }
};

/// 極大反復（runs）{最小周期 p, l, r} の列を返す。O(n log n)
template <typename S>
std::vector<std::tuple<int, int, int>> runs(const S& s) {
  const int n = static_cast<int>(s.size());
  std::vector<std::tuple<int, int, int>> res;
  if (n <= 1) return res;
  std::vector<long long> a(s.begin(), s.end()), ra(a.rbegin(), a.rend());
  SuffixLCP fw(a), bw(ra);
  auto lce = [&](int i, int j) { return (i >= n || j >= n) ? 0 : fw.lcp_of(i, j); };
  // 位置 i, j の手前（s[..i) と s[..j)）の最長共通接尾辞
  auto lcs = [&](int i, int j) { return (i <= 0 || j <= 0) ? 0 : bw.lcp_of(n - i, n - j); };
  for (int inv = 0; inv < 2; inv++) {
    std::vector<long long> b(a);
    if (inv)
      for (auto& x : b) x = -x;
    auto sa = suffix_array(b);
    std::vector<int> rk(static_cast<std::size_t>(n));
    for (int i = 0; i < n; i++) rk[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] = i;
    // Lyndon 配列: i から始まる最長 Lyndon 語の終端 = rank が i より小さい次の位置
    std::vector<int> st;
    std::vector<int> nsv(static_cast<std::size_t>(n), n);
    for (int i = n - 1; i >= 0; i--) {
      while (!st.empty() && rk[static_cast<std::size_t>(st.back())] > rk[static_cast<std::size_t>(i)]) st.pop_back();
      nsv[static_cast<std::size_t>(i)] = st.empty() ? n : st.back();
      st.push_back(i);
    }
    for (int i = 0; i < n; i++) {
      int j = nsv[static_cast<std::size_t>(i)], p = j - i;
      int l = i - lcs(i, j), r = j + lce(i, j);
      if (r - l >= 2 * p) res.push_back({p, l, r});
    }
  }
  std::sort(res.begin(), res.end());
  res.erase(std::unique(res.begin(), res.end()), res.end());
  return res;
}

/// Lyndon 分解の境界の列を返す。O(n)
template <typename S>
std::vector<int> lyndon_factorization(const S& s) {
  const int n = static_cast<int>(s.size());
  std::vector<int> res{0};
  int i = 0;
  while (i < n) {
    int j = i + 1, k = i;
    while (j < n && !(s[static_cast<std::size_t>(j)] < s[static_cast<std::size_t>(k)])) {
      if (s[static_cast<std::size_t>(k)] < s[static_cast<std::size_t>(j)]) k = i;
      else k++;
      j++;
    }
    while (i <= k) i += j - k, res.push_back(i);
  }
  return res;
}

/// pat の wc を任意の 1 文字としたときの一致位置を返す。O(nm)
inline std::vector<int> wildcard_match(const std::string& text, const std::string& pat, char wc = '?') {
  std::vector<int> res;
  const std::size_t n = text.size(), m = pat.size();
  if (m > n) return res;
  for (std::size_t i = 0; i + m <= n; i++) {
    bool ok = true;
    for (std::size_t j = 0; j < m && ok; j++) ok = pat[j] == wc || pat[j] == text[i + j];
    if (ok) res.push_back(static_cast<int>(i));
  }
  return res;
}

/// text と pat の両方の wc を任意の 1 文字としたときの一致位置を返す（乱択）。O((n + m) log(n + m))
inline std::vector<int> wildcard_match_fft(const std::string& text, const std::string& pat, char wc = '?') {
  using mint = modint998244353;
  const std::size_t n = text.size(), m = pat.size();
  std::vector<int> res;
  if (m > n) return res;
  if (m == 0) {
    for (std::size_t i = 0; i <= n; i++) res.push_back(static_cast<int>(i));
    return res;
  }
  std::array<mint, 256> val;
  for (auto& v : val) v = mint(static_cast<long long>(random::rng() % (mint::mod() - 1)) + 1);
  // Σ_j P_j T_{i+j} (P_j - T_{i+j})² = Σ P³T - 2 P²T² + P T³（wc は 0）
  std::vector<mint> t1(n), t2(n), t3(n), p1(m), p2(m), p3(m);
  for (std::size_t i = 0; i < n; i++) {
    mint x = text[i] == wc ? mint(0) : val[static_cast<unsigned char>(text[i])];
    t1[i] = x, t2[i] = x * x, t3[i] = x * x * x;
  }
  for (std::size_t j = 0; j < m; j++) {
    mint x = pat[m - 1 - j] == wc ? mint(0) : val[static_cast<unsigned char>(pat[m - 1 - j])];
    p1[j] = x, p2[j] = x * x, p3[j] = x * x * x;
  }
  auto a = convolution(p3, t1), b = convolution(p2, t2), c = convolution(p1, t3);
  for (std::size_t i = 0; i + m <= n; i++) {
    std::size_t k = i + m - 1;
    if (a[k] - mint(2) * b[k] + c[k] == mint(0)) res.push_back(static_cast<int>(i));
  }
  return res;
}

}  // namespace amentorimaru

// END cpp/include/string/string_index.hpp
