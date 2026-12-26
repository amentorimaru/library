#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/heuristic/beamsearch.hpp

// BEAM-01 基本ビームサーチ / BEAM-02 世代内ハッシュ重複排除
//
// 候補型 B の要件
// - bool operator<(const B&, const B&)  小さいほど悪い（狭義弱順序）
// - Container search() const            子候補の列（range-for で回せるもの）
// - long long hash() const              HashedBeamSearch のみ。同じ状態なら同じ値
// 下の Beam は要件を満たす比較の例（score が同じなら hash で順序付け）。
//
// BeamSearch<B>
//   que に初期候補を入れ beam_size > 0 を設定して run() を呼ぶ。run() は que の全候補を展開し、
//   子候補のうち上位 beam_size 個を次の que にする。子が無ければ false を返し que は変えない。
//   que は最小が top の優先度付きキュー。M 個の子に対し O(M (C + log(W + 1)))。
//
// HashedBeamSearch<B>
//   beam_set に初期候補を入れて run() を呼ぶ。各世代の子候補を hash() ごとに最良の 1 個へまとめ、
//   上位 beam_size 個を次の beam_set にする。重複判定はその世代の中だけで、過去の世代に
//   現れた状態も再び候補になる。期待 O(M C + M + W log W)。最良は beam_set.rbegin()。

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 候補型の例（score で比較）
struct Beam {
  double score;
  long long hash() const { return 0LL; }
  friend bool operator<(const Beam& lhs, const Beam& rhs) {
    return lhs.score < rhs.score || (lhs.score == rhs.score && lhs.hash() < rhs.hash());
  }
  friend bool operator>(const Beam& lhs, const Beam& rhs) { return rhs < lhs; }
};

/// 基本のビームサーチ（que に初期候補を入れ beam_size を決めて run を繰り返す）
template <typename B>
struct BeamSearch {
  struct Greater {
    bool operator()(const B& lhs, const B& rhs) const { return rhs < lhs; }
  };
  /// 現世代の候補（最小が top）
  std::priority_queue<B, std::vector<B>, Greater> que;
  /// ビーム幅
  int beam_size = 0;

  /// 1 世代進める（子が無ければ false）。O(M (C + log W))
  bool run() {
    assert(!que.empty());
    assert(beam_size > 0);
    const std::size_t width = static_cast<std::size_t>(beam_size);
    std::priority_queue<B, std::vector<B>, Greater> next_que;
    auto old_que = que;
    while (!old_que.empty()) {
      auto res = old_que.top().search();
      old_que.pop();
      for (auto& v : res) {
        if (next_que.size() < width) {
          next_que.push(std::move(v));
        } else if (next_que.top() < v) {
          next_que.pop();
          next_que.push(std::move(v));
        }
      }
    }
    if (next_que.empty()) return false;
    que = std::move(next_que);
    return true;
  }
};

/// 世代内のハッシュ重複を除くビームサーチ
template <typename B>
struct HashedBeamSearch {
  /// 現世代の候補（最良は rbegin()）
  std::multiset<B> beam_set;
  /// ビーム幅
  int beam_size = 0;

  /// 1 世代進める（子が無ければ false）。期待 O(MC + W log W)
  bool run() {
    assert(!beam_set.empty());
    assert(beam_size > 0);
    const std::size_t width = static_cast<std::size_t>(beam_size);
    std::vector<B> cand;
    std::unordered_map<long long, std::size_t> index;  // この世代のキー → cand の位置
    for (auto& v0 : beam_set) {
      auto res = v0.search();
      for (auto& v : res) {
        auto it = index.find(v.hash());
        if (it == index.end()) {
          index.emplace(v.hash(), cand.size());
          cand.push_back(std::move(v));
        } else if (cand[it->second] < v) {
          cand[it->second] = std::move(v);
        }
      }
    }
    if (cand.empty()) return false;
    auto better = [](const B& lhs, const B& rhs) { return rhs < lhs; };
    if (cand.size() > width) {
      std::nth_element(cand.begin(), cand.begin() + (width - 1), cand.end(), better);
      cand.resize(width);
    }
    std::multiset<B> next_set;
    for (auto& v : cand) next_set.insert(std::move(v));
    beam_set = std::move(next_set);
    return true;
  }
};

}  // namespace amentorimaru
// END cpp/include/heuristic/beamsearch.hpp
