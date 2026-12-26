#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/aho_corasick.hpp

// INDEX-02 Aho-Corasick
// AhoCorasick ac(words, sigma = 26, base = 'a')  空でない単語の辞書から作る。O(辞書総長 × σ)
// - ac.match(text)  一致した {開始位置, 単語番号} を、終わる位置の昇順（同じ位置なら長い単語から）に。
//   O(|text| + 出力数)
// - ac.count(text)  各単語の出現回数（重なりも数える）。O(|text| + 状態数)
// - ac.next(state, c) / ac.terminal(state)  状態遷移と、その状態で終わる単語番号の列（直接のもの）

#include <cassert>
#include <cstddef>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace amentorimaru {

/// 複数パターンの一括検索（Aho-Corasick）
struct AhoCorasick {
  int sigma;
  char base;
  std::vector<std::vector<int>> go;
  std::vector<int> fail, out_link;  // out_link は fail を辿って最初に単語が終わる状態（無ければ -1）
  std::vector<std::vector<int>> ends;
  std::vector<int> len;  // 各単語の長さ
  std::vector<int> order;  // BFS 順

  /// 空でない単語の辞書から作る（文字は base から sigma 種）。O(辞書総長 × σ)
  AhoCorasick(const std::vector<std::string>& words, int sigma_ = 26, char base_ = 'a') : sigma(sigma_), base(base_) {
    add_node();
    for (std::size_t id = 0; id < words.size(); id++) {
      assert(!words[id].empty());
      int v = 0;
      for (char ch : words[id]) {
        int c = ch - base;
        assert(0 <= c && c < sigma);
        if (go[static_cast<std::size_t>(v)][static_cast<std::size_t>(c)] < 0) {
          int u = add_node();
          go[static_cast<std::size_t>(v)][static_cast<std::size_t>(c)] = u;
        }
        v = go[static_cast<std::size_t>(v)][static_cast<std::size_t>(c)];
      }
      ends[static_cast<std::size_t>(v)].push_back(static_cast<int>(id));
      len.push_back(static_cast<int>(words[id].size()));
    }
    std::queue<int> q;
    for (int c = 0; c < sigma; c++) {
      int& u = go[0][static_cast<std::size_t>(c)];
      if (u < 0) {
        u = 0;
      } else {
        fail[static_cast<std::size_t>(u)] = 0;
        q.push(u);
      }
    }
    order.push_back(0);
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      order.push_back(v);
      int f = fail[static_cast<std::size_t>(v)];
      out_link[static_cast<std::size_t>(v)] = ends[static_cast<std::size_t>(f)].empty() ? out_link[static_cast<std::size_t>(f)] : f;
      for (int c = 0; c < sigma; c++) {
        int& u = go[static_cast<std::size_t>(v)][static_cast<std::size_t>(c)];
        int fu = go[static_cast<std::size_t>(f)][static_cast<std::size_t>(c)];
        if (u < 0) {
          u = fu;
        } else {
          fail[static_cast<std::size_t>(u)] = fu;
          q.push(u);
        }
      }
    }
  }
  int add_node() {
    go.emplace_back(static_cast<std::size_t>(sigma), -1);
    fail.push_back(0), out_link.push_back(-1), ends.emplace_back();
    return static_cast<int>(go.size()) - 1;
  }
  /// 状態 state から文字 ch で移る状態を返す。O(1)
  int next(int state, char ch) const {
    int c = ch - base;
    assert(0 <= c && c < sigma);
    return go[static_cast<std::size_t>(state)][static_cast<std::size_t>(c)];
  }
  /// 状態 state で終わる単語の番号の列を返す。O(1)
  const std::vector<int>& terminal(int state) const { return ends[static_cast<std::size_t>(state)]; }

  /// text 中の一致 {開始位置, 単語番号} を返す。O(|text| + 出力数)
  std::vector<std::pair<int, int>> match(const std::string& text) const {
    std::vector<std::pair<int, int>> res;
    int v = 0;
    for (std::size_t i = 0; i < text.size(); i++) {
      v = next(v, text[i]);
      for (int u = ends[static_cast<std::size_t>(v)].empty() ? out_link[static_cast<std::size_t>(v)] : v; u > 0; u = out_link[static_cast<std::size_t>(u)])
        for (int id : ends[static_cast<std::size_t>(u)]) res.emplace_back(static_cast<int>(i) + 1 - len[static_cast<std::size_t>(id)], id);
    }
    return res;
  }

  /// 各単語の text 中の出現回数（重なりも数える）を返す。O(|text| + 状態数)
  std::vector<long long> count(const std::string& text) const {
    std::vector<long long> visit(go.size(), 0), res(len.size(), 0);
    int v = 0;
    for (char ch : text) visit[static_cast<std::size_t>(v = next(v, ch))]++;
    for (std::size_t k = order.size(); k-- > 1;) {  // 深い状態から fail 先へ足し込む
      int u = order[k];
      visit[static_cast<std::size_t>(fail[static_cast<std::size_t>(u)])] += visit[static_cast<std::size_t>(u)];
    }
    for (std::size_t u = 0; u < go.size(); u++)
      for (int id : ends[u]) res[static_cast<std::size_t>(id)] += visit[u];
    return res;
  }
};

}  // namespace amentorimaru
// END cpp/include/string/aho_corasick.hpp
