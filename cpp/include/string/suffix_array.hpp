#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/suffix_array.hpp

// INDEX-03 Suffix Array / INDEX-04 LCP 配列と任意の接尾辞間 LCP
//
// - suffix_array(s)  接尾辞を辞書順に並べた開始位置の列。倍長法と基数整列で O(n log n)
//   例 banana → [5,3,1,0,4,2]
// - lcp_array(s, sa)  lcp[i] = sa[i] と sa[i+1] の接尾辞の最長共通接頭辞長（長さ n-1）。Kasai 法 O(n)
// - SuffixLCP q(s)  q.sa、q.rank、q.lcp と、q.lcp_of(i, j) = s[i..] と s[j..] の最長共通接頭辞長（i == j なら n - i）。
//   構築 O(n log n)、質問 O(1)
// s は string か整数の vector（値の範囲は任意。内部で座標圧縮する）。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <vector>

#include "../data_structure/segtree.hpp"

namespace amentorimaru {

/// 接尾辞配列（辞書順に並べた接尾辞の開始位置）を返す。O(n log n)
template <typename S>
std::vector<int> suffix_array(const S& s) {
  const int n = static_cast<int>(s.size());
  std::vector<int> sa(s.size()), rnk(s.size()), tmp(s.size()), cnt;
  if (n == 0) return sa;
  // 初期順位は値の座標圧縮
  std::vector<int> ord(s.size());
  std::iota(ord.begin(), ord.end(), 0);
  std::sort(ord.begin(), ord.end(), [&](int a, int b) { return s[static_cast<std::size_t>(a)] < s[static_cast<std::size_t>(b)]; });
  for (int i = 0, r = 0; i < n; i++) {
    if (i && s[static_cast<std::size_t>(ord[static_cast<std::size_t>(i - 1)])] < s[static_cast<std::size_t>(ord[static_cast<std::size_t>(i)])]) r++;
    rnk[static_cast<std::size_t>(ord[static_cast<std::size_t>(i)])] = r;
  }
  sa = ord;
  for (int k = 1;; k <<= 1) {
    // (rnk[i], rnk[i+k]) で並べる。後半キーの順は sa から作れるので、前半キーで安定な計数整列をする
    std::vector<int> by_second;
    by_second.reserve(s.size());
    for (int i = n - k; i < n; i++) by_second.push_back(i);
    for (int i : sa)
      if (i >= k) by_second.push_back(i - k);
    int classes = *std::max_element(rnk.begin(), rnk.end()) + 1;
    cnt.assign(static_cast<std::size_t>(classes) + 1, 0);
    for (int i = 0; i < n; i++) cnt[static_cast<std::size_t>(rnk[static_cast<std::size_t>(i)] + 1)]++;
    for (std::size_t c = 1; c < cnt.size(); c++) cnt[c] += cnt[c - 1];
    for (int i : by_second) sa[static_cast<std::size_t>(cnt[static_cast<std::size_t>(rnk[static_cast<std::size_t>(i)])]++)] = i;
    auto key2 = [&](int i) { return i + k < n ? rnk[static_cast<std::size_t>(i + k)] : -1; };
    tmp[static_cast<std::size_t>(sa[0])] = 0;
    for (int i = 1; i < n; i++) {
      int a = sa[static_cast<std::size_t>(i - 1)], b = sa[static_cast<std::size_t>(i)];
      bool diff = rnk[static_cast<std::size_t>(a)] != rnk[static_cast<std::size_t>(b)] || key2(a) != key2(b);
      tmp[static_cast<std::size_t>(b)] = tmp[static_cast<std::size_t>(a)] + (diff ? 1 : 0);
    }
    rnk.swap(tmp);
    if (rnk[static_cast<std::size_t>(sa.back())] == n - 1 || k >= n) break;
  }
  return sa;
}

/// 隣り合う接尾辞の LCP 配列を返す。O(n)
template <typename S>
std::vector<int> lcp_array(const S& s, const std::vector<int>& sa) {
  const int n = static_cast<int>(s.size());
  std::vector<int> rnk(s.size()), lcp(n > 0 ? s.size() - 1 : 0);
  for (int i = 0; i < n; i++) rnk[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] = i;
  for (int i = 0, h = 0; i < n; i++) {
    if (h > 0) h--;
    int r = rnk[static_cast<std::size_t>(i)];
    if (r == n - 1) {
      h = 0;
      continue;
    }
    int j = sa[static_cast<std::size_t>(r + 1)];
    while (i + h < n && j + h < n && s[static_cast<std::size_t>(i + h)] == s[static_cast<std::size_t>(j + h)]) h++;
    lcp[static_cast<std::size_t>(r)] = h;
  }
  return lcp;
}

/// 接尾辞配列・順位・LCP と、任意の 2 接尾辞の LCP
struct SuffixLCP {
  struct Min {
    int operator()(int a, int b) const { return a < b ? a : b; }
  };
  int n;
  /// 接尾辞配列 sa、順位 rank、LCP 配列 lcp
  std::vector<int> sa, rank, lcp;
  SparseTable<int, Min> st;
  /// s から作る。O(n log n)
  template <typename S>
  explicit SuffixLCP(const S& s)
      : n(static_cast<int>(s.size())), sa(suffix_array(s)), rank(s.size()), lcp(lcp_array(s, sa)), st(lcp, Min()) {
    for (int i = 0; i < n; i++) rank[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] = i;
  }
  /// s[i..] と s[j..] の最長共通接頭辞長を返す。O(1)
  int lcp_of(int i, int j) const {
    assert(0 <= i && i < n && 0 <= j && j < n);
    if (i == j) return n - i;
    int a = rank[static_cast<std::size_t>(i)], b = rank[static_cast<std::size_t>(j)];
    if (a > b) std::swap(a, b);
    return st.prod(a, b);
  }
};

}  // namespace amentorimaru
// END cpp/include/string/suffix_array.hpp
