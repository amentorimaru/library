#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/string/string.hpp

// STR-01 文字種と数字変換 / STR-02 分割と結合 / STR-03 文字列の置換 / STR-04 括弧の対応関係
// STR-05 式の構文解析
//
// - char_value(c)  '0'-'9' は 0..9、'a'-'z' と 'A'-'Z' は 10..35（36 進の桁値）、それ以外は -1。
//   value_char(v, upper = false) は逆変換。is_digit / is_lower / is_upper / is_alpha
// - split(s, delim)  delim で区切った部分列（空の部分も残す。"a,,b" → {"a", "", "b"}）。join(words, sep)
// - replace_all(s, from, to)  空でない from を左から重ならないように to へ置換。O(|s| + |from| + 出力長)
// - match_brackets(s, pairs = "()[]{}")  match[i] は対応する括弧の位置（括弧以外は -1）。
//   対応が取れなければ std::nullopt。O(n)
// - parse_expression(s)  整数、+ - * /、単項 + -、括弧、空白からなる式の構文木。構文エラーなら std::nullopt。
//   * / は + - より強く、同じ強さは左結合。evaluate(tree) は long long で計算し、0 除算なら std::nullopt
//   （除算は 0 方向への切り捨て）。いずれも O(n)

#include <cassert>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "string_algo.hpp"

namespace amentorimaru {

/// '0'〜'9' か。O(1)
inline bool is_digit(char c) { return '0' <= c && c <= '9'; }
/// 'a'〜'z' か。O(1)
inline bool is_lower(char c) { return 'a' <= c && c <= 'z'; }
/// 'A'〜'Z' か。O(1)
inline bool is_upper(char c) { return 'A' <= c && c <= 'Z'; }
/// 英字か。O(1)
inline bool is_alpha(char c) { return is_lower(c) || is_upper(c); }
/// 文字の 36 進の桁値を返す（それ以外は −1）。O(1)
inline int char_value(char c) {
  if (is_digit(c)) return c - '0';
  if (is_lower(c)) return c - 'a' + 10;
  if (is_upper(c)) return c - 'A' + 10;
  return -1;
}
/// 桁値 v（0..35）の文字を返す。O(1)
inline char value_char(int v, bool upper = false) {
  assert(0 <= v && v < 36);
  return v < 10 ? static_cast<char>('0' + v) : static_cast<char>((upper ? 'A' : 'a') + v - 10);
}

/// delim で区切った部分列を返す（空の部分も残す）。O(n)
inline std::vector<std::string> split(const std::string& s, char delim) {
  std::vector<std::string> res(1);
  for (char c : s) {
    if (c == delim) {
      res.emplace_back();
    } else {
      res.back() += c;
    }
  }
  return res;
}

/// words を sep でつないだ文字列を返す。O(出力長)
inline std::string join(const std::vector<std::string>& words, const std::string& sep) {
  std::string s;
  for (std::size_t i = 0; i < words.size(); i++) {
    if (i) s += sep;
    s += words[i];
  }
  return s;
}

/// from を左から重ならないように to に置き換える。O(|s| + 出力長)
inline std::string replace_all(const std::string& s, const std::string& from, const std::string& to) {
  assert(!from.empty());
  std::string res;
  std::size_t last = 0;
  for (int p : kmp_search(s, from)) {
    auto pos = static_cast<std::size_t>(p);
    if (pos < last) continue;  // 直前の置換と重なる
    res.append(s, last, pos - last);
    res += to;
    last = pos + from.size();
  }
  res.append(s, last, std::string::npos);
  return res;
}

/// 各括弧の対応する位置を返す（括弧以外は −1、対応が取れなければ nullopt）。O(n)
inline std::optional<std::vector<int>> match_brackets(const std::string& s, const std::string& pairs = "()[]{}") {
  assert(pairs.size() % 2 == 0);
  std::vector<int> match(s.size(), -1), st;
  for (std::size_t i = 0; i < s.size(); i++) {
    auto k = pairs.find(s[i]);
    if (k == std::string::npos) continue;
    if (k % 2 == 0) {
      st.push_back(static_cast<int>(i));
    } else {
      if (st.empty() || s[static_cast<std::size_t>(st.back())] != pairs[k - 1]) return std::nullopt;
      match[i] = st.back();
      match[static_cast<std::size_t>(st.back())] = static_cast<int>(i);
      st.pop_back();
    }
  }
  if (!st.empty()) return std::nullopt;
  return match;
}

/// 式の構文木（節点 nodes と根 root）
struct ExprTree {
  struct Node {
    char op;  // 'n' は数値、'u' は単項マイナス、それ以外は二項演算子
    long long value;
    int left, right;
  };
  std::vector<Node> nodes;
  int root = -1;
};

namespace detail {
struct ExprParser {
  const std::string& s;
  std::size_t p = 0;
  ExprTree t;
  bool ok = true;
  explicit ExprParser(const std::string& s_) : s(s_) {}
  void skip() {
    while (p < s.size() && (s[p] == ' ' || s[p] == '\t')) p++;
  }
  int add(char op, long long v, int l, int r) {
    t.nodes.push_back({op, v, l, r});
    return static_cast<int>(t.nodes.size()) - 1;
  }
  int expr() {
    int l = term();
    while (ok) {
      skip();
      if (p < s.size() && (s[p] == '+' || s[p] == '-')) {
        char op = s[p++];
        int r = term();
        l = add(op, 0, l, r);
      } else {
        break;
      }
    }
    return l;
  }
  int term() {
    int l = factor();
    while (ok) {
      skip();
      if (p < s.size() && (s[p] == '*' || s[p] == '/')) {
        char op = s[p++];
        int r = factor();
        l = add(op, 0, l, r);
      } else {
        break;
      }
    }
    return l;
  }
  int factor() {
    skip();
    if (p >= s.size()) return ok = false, -1;
    if (s[p] == '-' || s[p] == '+') {
      char op = s[p++];
      int x = factor();
      return op == '-' ? add('u', 0, x, -1) : x;
    }
    if (s[p] == '(') {
      p++;
      int x = expr();
      skip();
      if (p >= s.size() || s[p] != ')') return ok = false, -1;
      p++;
      return x;
    }
    if (!is_digit(s[p])) return ok = false, -1;
    long long v = 0;
    while (p < s.size() && is_digit(s[p])) v = v * 10 + (s[p++] - '0');
    return add('n', v, -1, -1);
  }
};
}  // namespace detail

/// 整数・四則・単項 ±・括弧の式を構文解析する（エラーなら nullopt）。O(n)
inline std::optional<ExprTree> parse_expression(const std::string& s) {
  detail::ExprParser ps(s);
  int root = ps.expr();
  ps.skip();
  if (!ps.ok || ps.p != s.size()) return std::nullopt;
  ps.t.root = root;
  return ps.t;
}

/// 構文木を long long で計算する（0 除算なら nullopt）。O(n)
inline std::optional<long long> evaluate(const ExprTree& t) {
  // 子は親より先に作られるので添字順に計算できる
  std::vector<long long> val(t.nodes.size());
  for (std::size_t i = 0; i < t.nodes.size(); i++) {
    const auto& nd = t.nodes[i];
    auto L = [&] { return val[static_cast<std::size_t>(nd.left)]; };
    auto R = [&] { return val[static_cast<std::size_t>(nd.right)]; };
    switch (nd.op) {
      case 'n': val[i] = nd.value; break;
      case 'u': val[i] = -L(); break;
      case '+': val[i] = L() + R(); break;
      case '-': val[i] = L() - R(); break;
      case '*': val[i] = L() * R(); break;
      default:
        if (R() == 0) return std::nullopt;
        val[i] = L() / R();
    }
  }
  return val[static_cast<std::size_t>(t.root)];
}

}  // namespace amentorimaru
// END cpp/include/string/string.hpp
