// STR-01〜13、INDEX-01〜04 の愚直比較
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <map>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "../../cpp/include/string/aho_corasick.hpp"
#include "../../cpp/include/string/rolling_hash.hpp"
#include "../../cpp/include/string/string.hpp"
#include "../../cpp/include/string/string_algo.hpp"
#include "../../cpp/include/string/suffix_array.hpp"
#include "../../cpp/include/string/trie.hpp"

namespace A = amentorimaru;
using ll = long long;
static std::mt19937 mt(31);
static int rnd(int lo, int hi) { return lo + int(mt() % unsigned(hi - lo + 1)); }
static size_t z(int x) { return static_cast<size_t>(x); }
static std::string rstr(int n, int sigma) {
  std::string s;
  for (int i = 0; i < n; i++) s += char('a' + rnd(0, sigma - 1));
  return s;
}

int main() {
  // STR-01〜04
  assert(A::char_value('7') == 7 && A::char_value('c') == 12 && A::char_value('Z') == 35 && A::char_value('-') == -1);
  assert(A::value_char(11) == 'b' && A::value_char(11, true) == 'B' && A::value_char(3) == '3');
  assert((A::split("a,,b", ',') == std::vector<std::string>{"a", "", "b"}) && A::split("", ',').size() == 1);
  assert(A::join({"x", "y", "z"}, ", ") == "x, y, z" && A::join({}, "-").empty());
  assert(A::replace_all("aaaa", "aa", "b") == "bb" && A::replace_all("abcabc", "bc", "") == "aa");
  assert(A::replace_all("xyz", "q", "r") == "xyz" && A::replace_all("aaa", "aa", "X") == "Xa");
  {
    auto m = A::match_brackets("a(b[c]{})");
    assert(m && (*m)[1] == 8 && (*m)[3] == 5 && (*m)[6] == 7 && (*m)[0] == -1);
    assert(!A::match_brackets("(]") && !A::match_brackets("((") && !A::match_brackets(")"));
  }
  for (int it = 0; it < 2000; it++) {  // replace_all を愚直と比較
    std::string s = rstr(rnd(0, 12), 2), from = rstr(rnd(1, 3), 2), to = rstr(rnd(0, 2), 3);
    std::string e;
    for (size_t i = 0; i < s.size();) {
      if (s.compare(i, from.size(), from) == 0) e += to, i += from.size();
      else e += s[i++];
    }
    assert(A::replace_all(s, from, to) == e);
  }
  // STR-05
  {
    auto ev = [](const std::string& s) { auto t = A::parse_expression(s); return t ? A::evaluate(*t) : std::nullopt; };
    assert(ev("1 + 2 * 3") == 7 && ev("(1+2)*3") == 9 && ev("-3 - -4") == 1 && ev("7/2") == 3 && ev("-7/2") == -3);
    assert(ev("10-4-3") == 3 && ev("2*3/4") == 1 && ev(" 42 ") == 42 && ev("+5") == 5);
    assert(!A::parse_expression("1+") && !A::parse_expression("(1") && !A::parse_expression("1 2") && !A::parse_expression(""));
    assert(A::parse_expression("1/0") && !ev("1/0"));
  }
  for (int it = 0; it < 3000; it++) {
    int n = rnd(0, 14), sigma = rnd(1, 3);
    std::string s = rstr(n, sigma);
    // STR-06
    auto zz = A::z_algorithm(s);
    for (int i = 0; i < n; i++) {
      int k = 0;
      while (i + k < n && s[z(k)] == s[z(i + k)]) k++;
      assert(zz[z(i)] == k);
    }
    // STR-07
    auto pi = A::prefix_function(s);
    for (int i = 0; i < n; i++) {
      int best = 0;
      for (int k = 1; k <= i; k++)
        if (s.compare(0, z(k), s, z(i - k + 1), z(k)) == 0) best = k;
      assert(pi[z(i)] == best);
    }
    std::string pat = rstr(rnd(1, 3), sigma);
    std::vector<int> occ;
    for (int i = 0; i + int(pat.size()) <= n; i++)
      if (s.compare(z(i), pat.size(), pat) == 0) occ.push_back(i);
    assert(A::kmp_search(s, pat) == occ);
    // STR-08
    auto [odd, even] = A::manacher(s);
    auto pal = [&](int l, int r) {
      for (; l < r; l++, r--)
        if (s[z(l)] != s[z(r)]) return false;
      return true;
    };
    for (int i = 0; i < n; i++) {
      int k = 0;
      while (i - k >= 0 && i + k < n && pal(i - k, i + k)) k++;
      assert(odd[z(i)] == k);
      k = 0;
      while (i - k - 1 >= 0 && i + k < n && pal(i - k - 1, i + k)) k++;
      assert(even[z(i)] == k);
    }
    if (n) {
      // STR-09
      int p = 1;
      while (true) {
        bool ok = true;
        for (int i = 0; i + p < n; i++) ok &= s[z(i)] == s[z(i + p)];
        if (ok) break;
        p++;
      }
      assert(A::minimum_period(s) == p);
      // STR-10
      int best = 0;
      for (int i = 1; i < n; i++)
        if (s.substr(z(i)) + s.substr(0, z(i)) < s.substr(z(best)) + s.substr(0, z(best))) best = i;
      assert(A::min_rotation(s) == best);
    }
    // STR-11
    A::SubsequenceAutomaton sa(s, 3);
    std::string t = rstr(rnd(0, 5), sigma);
    size_t j = 0;
    for (char ch : s)
      if (j < t.size() && t[j] == ch) j++;
    assert(sa.contains(t) == (j == t.size()));
    // STR-12
    A::RollingHash rh(s);
    for (int k = 0; k < 10 && n; k++) {
      int l1 = rnd(0, n), r1 = rnd(l1, n), len = r1 - l1, l2 = rnd(0, n - len);
      assert(rh.same(l1, r1, l2, l2 + len) == (s.compare(z(l1), z(len), s, z(l2), z(len)) == 0));
      int i = rnd(0, n - 1), jj = rnd(0, n - 1), e = 0;
      while (i + e < n && jj + e < n && s[z(i + e)] == s[z(jj + e)]) e++;
      assert(rh.lcp(i, jj) == e);
    }
    // INDEX-03・04
    auto sarr = A::suffix_array(s);
    std::vector<int> es(z(n));
    for (int i = 0; i < n; i++) es[z(i)] = i;
    std::sort(es.begin(), es.end(), [&](int a, int b) { return s.substr(z(a)) < s.substr(z(b)); });
    assert(sarr == es);
    if (n) {
      A::SuffixLCP sl(s);
      for (int a = 0; a < n; a++)
        for (int b = 0; b < n; b++) {
          int e = 0;
          while (a + e < n && b + e < n && s[z(a + e)] == s[z(b + e)]) e++;
          assert(sl.lcp_of(a, b) == e);
        }
    }
  }
  {
    std::string b = "banana";
    assert((A::suffix_array(b) == std::vector<int>{5, 3, 1, 0, 4, 2}));
    assert((A::lcp_array(b, A::suffix_array(b)) == std::vector<int>{1, 3, 0, 0, 2}));
    assert((A::suffix_array(std::vector<int>{-5, 1000000000, -5}) == std::vector<int>{2, 0, 1}));
    assert((A::kmp_search(std::string("ababa"), std::string("aba")) == std::vector<int>{0, 2}));
    // 長い文字列での一致数（ハッシュの衝突がないこと）
    std::string big(200000, 'a');
    A::RollingHash h(big);
    assert(h.same(0, 100000, 100000, 200000) && !h.same(0, 3, 1, 3));
  }
  // STR-12：基数は原始根
  {
    assert(A::is_primitive_root(37) && A::is_primitive_root(43) && !A::is_primitive_root(2) && !A::is_primitive_root(26));
    assert(!A::is_primitive_root(0) && !A::is_primitive_root(1) && !A::is_primitive_root((1ULL << 61) - 2));
    assert(A::is_primitive_root(A::rolling_hash_base()) && A::rolling_hash_base() > 37);
    assert(A::RollingHash::default_base() == A::rolling_hash_base() && A::is_primitive_root(A::RollingHash2D::row_base()));
  }
  // STR-12b：末尾の追加・削除を乱択で、毎回作り直した RollingHash と素朴な回文判定と比べる
  for (int it = 0; it < 300; it++) {
    A::DynamicRollingHash dh;
    std::string s;
    for (int q = 0; q < 60; q++) {
      if (!s.empty() && mt() % 3 == 0) {
        dh.pop_back(), s.pop_back();
      } else {
        char c = static_cast<char>('a' + mt() % 2);
        dh.push_back(c), s.push_back(c);
      }
      assert(dh.size() == static_cast<int>(s.size()));
      A::RollingHash rh(s);
      const int n = static_cast<int>(s.size());
      assert(dh.hash() == rh.get(0, n));
      for (int k = 0; k < 6; k++) {
        int l = rnd(0, n), r = rnd(l, n);
        assert(dh.get(l, r) == rh.get(l, r));
        bool pal = true;
        for (int i = l, j = r - 1; i < j; i++, j--) pal &= s[z(i)] == s[z(j)];
        assert(dh.is_palindrome(l, r) == pal);
        int l2 = rnd(0, n), len = rnd(0, std::min(n - l, n - l2));
        assert(dh.same(l, l + len, l2, l2 + len) == (s.substr(z(l), z(len)) == s.substr(z(l2), z(len))));
        int lc = 0;
        while (l + lc < n && l2 + lc < n && s[z(l + lc)] == s[z(l2 + lc)]) lc++;
        assert(dh.lcp(l, l2) == lc);
      }
      assert(dh.is_palindrome() == std::equal(s.begin(), s.end(), s.rbegin()));
    }
  }
  {  // 文字列・整数列から作る（値 0 と負の値も区別する）
    A::DynamicRollingHash a(std::string("abcba")), b(std::vector<int>{0, -1, 0});
    assert(a.is_palindrome() && !a.is_palindrome(0, 2) && a.is_palindrome(1, 4) && b.is_palindrome());
    A::DynamicRollingHash c(std::vector<int>{0, 0}), d(std::vector<int>{0});
    assert(c.hash() != d.hash());
    A::DynamicRollingHash e(a.base);
    for (char ch : std::string("bcb")) e.push_back(ch);
    assert(e.hash() == a.get(1, 4));
  }
  // STR-13
  for (int it = 0; it < 200; it++) {
    int H = rnd(1, 5), W = rnd(1, 5);
    std::vector<std::string> g(z(H));
    for (auto& row : g) row = rstr(W, 2);
    A::RollingHash2D rh(g);
    for (int k = 0; k < 20; k++) {
      int h = rnd(0, H), w = rnd(0, W), r0 = rnd(0, H - h), c0 = rnd(0, W - w), r1 = rnd(0, H - h), c1 = rnd(0, W - w);
      bool eq = true;
      for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) eq &= g[z(r0 + i)][z(c0 + j)] == g[z(r1 + i)][z(c1 + j)];
      assert((rh.get(r0, c0, r0 + h, c0 + w) == rh.get(r1, c1, r1 + h, c1 + w)) == eq);
    }
  }
  // INDEX-01
  for (int it = 0; it < 300; it++) {
    A::Trie tr;
    std::multiset<std::string> ms;
    for (int k = 0; k < 20; k++) {
      std::string w = rstr(rnd(0, 4), 2);
      if (mt() % 4 == 0) {
        bool had = ms.count(w) > 0;
        assert(tr.erase(w) == had);
        if (had) ms.erase(ms.find(w));
      } else {
        tr.insert(w), ms.insert(w);
      }
      std::string p = rstr(rnd(0, 3), 2);
      int cp = 0;
      for (auto& x : ms) cp += x.compare(0, p.size(), p) == 0;
      assert(tr.count_prefix(p) == cp && tr.count(p) == int(ms.count(p)));
    }
  }
  // INDEX-02
  for (int it = 0; it < 500; it++) {
    std::vector<std::string> words;
    for (int k = 0; k < rnd(1, 5); k++) words.push_back(rstr(rnd(1, 3), 2));
    A::AhoCorasick ac(words, 2);
    std::string text = rstr(rnd(0, 20), 2);
    std::vector<std::pair<int, int>> e;
    for (int end = 1; end <= int(text.size()); end++) {
      std::vector<std::pair<int, int>> here;  // 長い単語から
      for (size_t id = 0; id < words.size(); id++) {
        int L = int(words[id].size());
        if (L <= end && text.compare(z(end - L), z(L), words[id]) == 0) here.emplace_back(-L, int(id));
      }
      std::sort(here.begin(), here.end());
      for (auto [negL, id] : here) e.emplace_back(end + negL, id);
    }
    auto got = A::AhoCorasick(words, 2).match(text);
    // 同じ長さの重複単語は順序が実装依存なので、終わる位置と長さごとに集合で比べる
    auto key = [&](std::vector<std::pair<int, int>> v) {
      std::vector<std::tuple<int, int, int>> r;
      for (auto [st, id] : v) r.emplace_back(st + int(words[z(id)].size()), -int(words[z(id)].size()), id);
      std::sort(r.begin(), r.end());
      return r;
    };
    assert(key(got) == key(e) && got.size() == e.size());
    auto cnt = ac.count(text);
    for (size_t id = 0; id < words.size(); id++) {
      ll c = 0;
      for (auto [st, j] : e) c += j == int(id);
      assert(cnt[id] == c);
    }
  }
  std::puts("strings: ok");
}
