#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/string_algo.hpp

// STR-06 Z-algorithm / STR-07 KMP と失敗関数 / STR-08 Manacher / STR-09 最小周期
// STR-10 辞書順最小巡回シフト / STR-11 部分列オートマトン
// 引数 s は std::string か vector（== と < が使える要素）。
//
// - z_algorithm(s)  z[i] = s と s[i..] の最長共通接頭辞長（z[0] = n）。O(n)
// - prefix_function(s)  pi[i] = s[0..i] の真の接頭辞かつ接尾辞である最長の長さ。O(n)
// - kmp_search(text, pat)  pat（空でない）が現れる開始位置すべて（重なりも含む）。O(n + m)
// - manacher(s)  {odd, even}。odd[i] は i 中心の奇数長回文の半径（長さ 2 odd[i] - 1）、
//   even[i] は i-1 と i の間を中心とする偶数長回文の半径（長さ 2 even[i]、even[0] = 0）。O(n)
// - minimum_period(s)  s[i] = s[i+p] が範囲内で成り立つ最小の p（空でない s）。n % p == 0 なら完全反復。O(n)
// - min_rotation(s)  辞書順最小の巡回シフトの開始位置（最小のもの）。Booth 法 O(n)
// - SubsequenceAutomaton sa(s, sigma = 26, base = 'a')  sa.next[i][c] は i 以降で文字 c が最初に現れる位置（無ければ n）。
//   sa.contains(t) は t が s の部分列か。構築 O(n σ)、質問 O(|t|)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace amentorimaru {

/// z[i] = s と s[i..] の最長共通接頭辞長を返す（Z-algorithm）。O(n)
template <typename S>
std::vector<int> z_algorithm(const S& s) {
  const int n = static_cast<int>(s.size());
  std::vector<int> z(s.size(), 0);
  if (n == 0) return z;
  z[0] = n;
  for (int i = 1, l = 0, r = 0; i < n; i++) {
    int k = i < r ? std::min(r - i, z[static_cast<std::size_t>(i - l)]) : 0;
    while (i + k < n && s[static_cast<std::size_t>(k)] == s[static_cast<std::size_t>(i + k)]) k++;
    z[static_cast<std::size_t>(i)] = k;
    if (i + k > r) l = i, r = i + k;
  }
  return z;
}

/// 失敗関数（最長の真の接頭辞かつ接尾辞の長さ）を返す。O(n)
template <typename S>
std::vector<int> prefix_function(const S& s) {
  std::vector<int> pi(s.size(), 0);
  for (std::size_t i = 1; i < s.size(); i++) {
    int k = pi[i - 1];
    while (k > 0 && !(s[i] == s[static_cast<std::size_t>(k)])) k = pi[static_cast<std::size_t>(k - 1)];
    if (s[i] == s[static_cast<std::size_t>(k)]) k++;
    pi[i] = k;
  }
  return pi;
}

/// pat が現れる開始位置をすべて返す（KMP）。O(n + m)
template <typename S>
std::vector<int> kmp_search(const S& text, const S& pat) {
  assert(!pat.empty());
  auto pi = prefix_function(pat);
  std::vector<int> res;
  int k = 0;
  const int m = static_cast<int>(pat.size());
  for (std::size_t i = 0; i < text.size(); i++) {
    while (k > 0 && !(text[i] == pat[static_cast<std::size_t>(k)])) k = pi[static_cast<std::size_t>(k - 1)];
    if (text[i] == pat[static_cast<std::size_t>(k)]) k++;
    if (k == m) {
      res.push_back(static_cast<int>(i) - m + 1);
      k = pi[static_cast<std::size_t>(k - 1)];
    }
  }
  return res;
}

/// 各中心の回文半径 {奇数長, 偶数長} を返す（Manacher）。O(n)
template <typename S>
std::pair<std::vector<int>, std::vector<int>> manacher(const S& s) {
  const int n = static_cast<int>(s.size());
  std::vector<int> odd(s.size()), even(s.size());
  for (int i = 0, l = 0, r = -1; i < n; i++) {
    int k = i > r ? 1 : std::min(odd[static_cast<std::size_t>(l + r - i)], r - i + 1);
    while (i - k >= 0 && i + k < n && s[static_cast<std::size_t>(i - k)] == s[static_cast<std::size_t>(i + k)]) k++;
    odd[static_cast<std::size_t>(i)] = k;
    if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
  }
  for (int i = 0, l = 0, r = -1; i < n; i++) {
    int k = i > r ? 0 : std::min(even[static_cast<std::size_t>(l + r - i + 1)], r - i + 1);
    while (i - k - 1 >= 0 && i + k < n && s[static_cast<std::size_t>(i - k - 1)] == s[static_cast<std::size_t>(i + k)]) k++;
    even[static_cast<std::size_t>(i)] = k;
    if (i + k - 1 > r) l = i - k, r = i + k - 1;
  }
  return {odd, even};
}

/// 最小周期を返す。O(n)
template <typename S>
int minimum_period(const S& s) {
  assert(!s.empty());
  auto pi = prefix_function(s);
  return static_cast<int>(s.size()) - pi.back();
}

/// 辞書順最小の巡回シフトの開始位置を返す。O(n)
template <typename S>
int min_rotation(const S& s) {
  const int n = static_cast<int>(s.size());
  assert(n > 0);
  // 2 本の候補 i, j を比べて負けた側を飛ばす（最小表現法）
  int i = 0, j = 1, k = 0;
  while (i < n && j < n && k < n) {
    const auto& a = s[static_cast<std::size_t>((i + k) % n)];
    const auto& b = s[static_cast<std::size_t>((j + k) % n)];
    if (a == b) {
      k++;
      continue;
    }
    if (b < a) {
      i += k + 1;
    } else {
      j += k + 1;
    }
    if (i == j) j++;
    k = 0;
  }
  return std::min(i, j);
}

/// 部分列オートマトン（next[i][c] は i 以降で c が最初に現れる位置）
struct SubsequenceAutomaton {
  int n, sigma;
  char base;
  std::vector<std::vector<int>> next;  // (n+1) × sigma
  /// s から作る。O(n σ)
  explicit SubsequenceAutomaton(const std::string& s, int sigma_ = 26, char base_ = 'a')
      : n(static_cast<int>(s.size())), sigma(sigma_), base(base_), next(s.size() + 1, std::vector<int>(static_cast<std::size_t>(sigma_), static_cast<int>(s.size()))) {
    for (std::size_t i = s.size(); i-- > 0;) {
      next[i] = next[i + 1];
      int c = s[i] - base;
      assert(0 <= c && c < sigma);
      next[i][static_cast<std::size_t>(c)] = static_cast<int>(i);
    }
  }
  /// t が s の部分列か。O(|t|)
  bool contains(const std::string& t) const {
    int pos = 0;
    for (char ch : t) {
      int c = ch - base;
      if (c < 0 || c >= sigma || pos >= n) return false;
      int q = next[static_cast<std::size_t>(pos)][static_cast<std::size_t>(c)];
      if (q >= n) return false;
      pos = q + 1;
    }
    return true;
  }
};

}  // namespace amentorimaru
// END cpp/include/string/string_algo.hpp
