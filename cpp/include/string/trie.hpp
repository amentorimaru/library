#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/trie.hpp

// INDEX-01 Trie
// Trie t(sigma = 26, base = 'a')  文字 c は c - base が [0, sigma) であること。
// - insert(w)        単語を 1 個足す（重複も数える）。O(|w|)
// - count(w)         w と等しい単語の個数。count_prefix(p) は p で始まる単語の個数。O(|p| + 1)
// - erase(w)         w が 1 個以上あれば 1 個減らして真。O(|w|)
// nodes[v].next[c] は子（無ければ -1）、nodes[v].pass は v を通る単語数、nodes[v].end は v で終わる単語数。

#include <cassert>
#include <string>
#include <vector>

namespace amentorimaru {

/// Trie（単語の多重集合と接頭辞の個数）
struct Trie {
  /// 節点（子 next、通る単語数 pass、終わる単語数 end）
  struct Node {
    std::vector<int> next;
    int pass = 0, end = 0;
  };
  int sigma;
  char base;
  std::vector<Node> nodes;

  /// 文字 base から sigma 種の空の Trie を作る
  explicit Trie(int sigma_ = 26, char base_ = 'a') : sigma(sigma_), base(base_) { new_node(); }
  int new_node() {
    nodes.push_back({std::vector<int>(static_cast<std::size_t>(sigma), -1), 0, 0});
    return static_cast<int>(nodes.size()) - 1;
  }
  int code(char ch) const {
    int c = ch - base;
    assert(0 <= c && c < sigma);
    return c;
  }
  /// 単語 w を 1 個加える。O(|w|)
  void insert(const std::string& w) {
    int v = 0;
    nodes[0].pass++;
    for (char ch : w) {
      int c = code(ch);
      int nx = nodes[static_cast<std::size_t>(v)].next[static_cast<std::size_t>(c)];
      if (nx < 0) {
        nx = new_node();
        nodes[static_cast<std::size_t>(v)].next[static_cast<std::size_t>(c)] = nx;
      }
      v = nx;
      nodes[static_cast<std::size_t>(v)].pass++;
    }
    nodes[static_cast<std::size_t>(v)].end++;
  }
  /// p をたどった節点を返す（無ければ −1）。O(|p|)
  int find(const std::string& p) const {
    int v = 0;
    for (char ch : p) {
      int c = ch - base;
      if (c < 0 || c >= sigma) return -1;
      v = nodes[static_cast<std::size_t>(v)].next[static_cast<std::size_t>(c)];
      if (v < 0) return -1;
    }
    return v;
  }
  /// w と等しい単語の個数を返す。O(|w|)
  int count(const std::string& w) const {
    int v = find(w);
    return v < 0 ? 0 : nodes[static_cast<std::size_t>(v)].end;
  }
  /// p で始まる単語の個数を返す。O(|p|)
  int count_prefix(const std::string& p) const {
    int v = find(p);
    return v < 0 ? 0 : nodes[static_cast<std::size_t>(v)].pass;
  }
  /// w を 1 個減らし、あれば true。O(|w|)
  bool erase(const std::string& w) {
    if (count(w) == 0) return false;
    int v = 0;
    nodes[0].pass--;
    for (char ch : w) {
      v = nodes[static_cast<std::size_t>(v)].next[static_cast<std::size_t>(code(ch))];
      nodes[static_cast<std::size_t>(v)].pass--;
    }
    nodes[static_cast<std::size_t>(v)].end--;
    return true;
  }
};

}  // namespace amentorimaru
// END cpp/include/string/trie.hpp
