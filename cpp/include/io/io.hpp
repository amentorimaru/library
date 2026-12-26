#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/io/io.hpp

// IO-03 128 bit 整数の入出力 / IO-05 配列・行列の入出力 / IO-06 複数列の読み分け
// IO-07 1-indexed 入力の変換 / IO-08 Yes/No 出力 / IO-04 pair・tuple の入出力 / IO-09 実数の精度指定
// IO-10 対話用の送信と flush（IO-01・IO-02 の高速版は io/fast_io.hpp）
//
// - to_string(i128 / u128)、parse_i128(s)、parse_u128(s)  十進文字列と相互変換。範囲外・不正は assert。桁数に線形
//   グローバル名前空間に __int128 / unsigned __int128 の << と >> を定義する
//   （不要なら AMENTORIMARU_NO_INT128_STREAM を定義）。
// - read<T>(is)、read_vec<T>(n)、read_mat<T>(h, w)  空白区切りで読む。T は >> で読める型と 128 bit 整数
// - print_vec(v, sep)、print_mat(m, sep)  要素を sep 区切りにし、各行末に改行
// - read_columns<Ts...>(n)  n 行の (t1, t2, ...) を列ごとの vector の tuple で返す
//   例 auto [U, V, W] = read_columns<int, int, long long>(m);
// - decrement(v, k = 1)  各要素から k を引く（1 始まりの頂点番号を 0 始まりにする）
// - yes_no(b, os)  "Yes" か "No" と改行。yesno(b) は文字列だけを返す
// - read / read_vec / read_columns は std::pair・std::tuple も読める（要素を順に）。
//   print(a, b, ...) は空白区切りで書いて改行。pair・tuple・vector は要素を空白区切りにする
// - fixed(x, digits)  小数点以下 digits 桁に丸めた文字列。例 fixed(3.14159, 3) == "3.142"
// - ask(a, b, ...)  対話用。print と同じ形式で書き、すぐ flush する
// 入出力は既定で std::cin / std::cout。高速化には ios::sync_with_stdio(false) と cin.tie(nullptr) を使う。
// 型の既定: read・read_vec・read_mat の T を省略すると long long（read() は long long を 1 つ読む）。

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <istream>
#include <iostream>
#include <ostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace amentorimaru {

/// unsigned __int128 を十進文字列にする。O(桁数)
inline std::string to_string(unsigned __int128 x) {
  if (x == 0) return "0";
  std::string s;
  while (x) {
    s += static_cast<char>('0' + static_cast<int>(x % 10));
    x /= 10;
  }
  return std::string(s.rbegin(), s.rend());
}

/// __int128 を十進文字列にする。O(桁数)
inline std::string to_string(__int128 x) {
  if (x >= 0) return to_string(static_cast<unsigned __int128>(x));
  return "-" + to_string(static_cast<unsigned __int128>(0) - static_cast<unsigned __int128>(x));
}

/// 十進文字列を unsigned __int128 にする（範囲外・不正は assert）。O(桁数)
inline unsigned __int128 parse_u128(const std::string& s) {
  std::size_t p = (!s.empty() && s[0] == '+') ? 1 : 0;
  assert(p < s.size());
  const unsigned __int128 MAX = ~static_cast<unsigned __int128>(0);
  unsigned __int128 x = 0;
  for (; p < s.size(); p++) {
    assert('0' <= s[p] && s[p] <= '9');
    unsigned d = static_cast<unsigned>(s[p] - '0');
    assert(x <= (MAX - d) / 10);
    x = x * 10 + d;
  }
  return x;
}

/// 十進文字列を __int128 にする（範囲外・不正は assert）。O(桁数)
inline __int128 parse_i128(const std::string& s) {
  bool neg = !s.empty() && s[0] == '-';
  unsigned __int128 m = parse_u128(neg ? s.substr(1) : s);
  const unsigned __int128 LIM = static_cast<unsigned __int128>(1) << 127;
  assert(neg ? m <= LIM : m < LIM);
  return neg ? static_cast<__int128>(static_cast<unsigned __int128>(0) - m) : static_cast<__int128>(m);
}

namespace detail {
inline void read_one(std::istream& is, __int128& x);
inline void read_one(std::istream& is, unsigned __int128& x);
template <typename A, typename B>
void read_one(std::istream& is, std::pair<A, B>& p);
template <typename... Ts>
void read_one(std::istream& is, std::tuple<Ts...>& t);
template <typename T>
void read_one(std::istream& is, T& x) {
  is >> x;
}
inline void read_one(std::istream& is, __int128& x) {
  std::string s;
  if (is >> s) x = parse_i128(s);
}
inline void read_one(std::istream& is, unsigned __int128& x) {
  std::string s;
  if (is >> s) x = parse_u128(s);
}
template <typename A, typename B>
void read_one(std::istream& is, std::pair<A, B>& p) {
  read_one(is, p.first);
  read_one(is, p.second);
}
template <typename... Ts>
void read_one(std::istream& is, std::tuple<Ts...>& t) {
  std::apply([&](auto&... e) { (read_one(is, e), ...); }, t);
}

inline void write_one(std::ostream& os, const __int128& x);
inline void write_one(std::ostream& os, const unsigned __int128& x);
template <typename A, typename B>
void write_one(std::ostream& os, const std::pair<A, B>& p);
template <typename... Ts>
void write_one(std::ostream& os, const std::tuple<Ts...>& t);
template <typename T>
void write_one(std::ostream& os, const std::vector<T>& v);
template <typename T>
void write_one(std::ostream& os, const T& x) {
  os << x;
}
inline void write_one(std::ostream& os, const __int128& x) { os << to_string(x); }
inline void write_one(std::ostream& os, const unsigned __int128& x) { os << to_string(x); }
template <typename A, typename B>
void write_one(std::ostream& os, const std::pair<A, B>& p) {
  write_one(os, p.first);
  os << ' ';
  write_one(os, p.second);
}
template <typename... Ts>
void write_one(std::ostream& os, const std::tuple<Ts...>& t) {
  std::apply(
      [&](const auto&... e) {
        std::size_t i = 0;
        ((os << (i++ ? " " : ""), write_one(os, e)), ...);
      },
      t);
}
template <typename T>
void write_one(std::ostream& os, const std::vector<T>& v) {
  for (std::size_t i = 0; i < v.size(); i++) {
    if (i) os << ' ';
    write_one(os, v[i]);
  }
}
}  // namespace detail

/// 空白区切りで値を 1 つ読む（pair・tuple・128 bit 整数も可）。O(入力長)
template <typename T = long long>
T read(std::istream& is = std::cin) {
  T x{};
  detail::read_one(is, x);
  return x;
}

/// n 個読んで vector で返す。O(n)
template <typename T = long long>
std::vector<T> read_vec(std::size_t n, std::istream& is = std::cin) {
  std::vector<T> v(n);
  for (auto& x : v) detail::read_one(is, x);
  return v;
}

/// h 行 w 列を読んで二重 vector で返す。O(hw)
template <typename T = long long>
std::vector<std::vector<T>> read_mat(std::size_t h, std::size_t w, std::istream& is = std::cin) {
  std::vector<std::vector<T>> m(h);
  for (auto& row : m) row = read_vec<T>(w, is);
  return m;
}

/// 要素を sep 区切りで書き、最後に改行する。O(n)
template <typename T>
void print_vec(const std::vector<T>& v, const std::string& sep = " ", std::ostream& os = std::cout) {
  for (std::size_t i = 0; i < v.size(); i++) {
    if (i) os << sep;
    detail::write_one(os, v[i]);
  }
  os << '\n';
}

/// 各行を sep 区切りで書き、行ごとに改行する。O(hw)
template <typename T>
void print_mat(const std::vector<std::vector<T>>& m, const std::string& sep = " ", std::ostream& os = std::cout) {
  for (auto& row : m) print_vec(row, sep, os);
}

/// n 行の (t1, t2, ...) を読み、列ごとの vector の tuple で返す。O(n)
template <typename... Ts>
std::tuple<std::vector<Ts>...> read_columns(std::size_t n, std::istream& is = std::cin) {
  std::tuple<std::vector<Ts>...> cols;
  std::apply([&](auto&... c) { (c.resize(n), ...); }, cols);
  for (std::size_t i = 0; i < n; i++) {
    std::apply([&](auto&... c) { (detail::read_one(is, c[i]), ...); }, cols);
  }
  return cols;
}

/// 各要素から k を引く（1 始まりを 0 始まりにする）。O(n)
template <typename T>
void decrement(std::vector<T>& v, T k = 1) {
  for (auto& x : v) x -= k;
}

/// "Yes" か "No" を返す。O(1)
inline const char* yesno(bool b) { return b ? "Yes" : "No"; }
/// "Yes" か "No" と改行を書く。O(1)
inline void yes_no(bool b, std::ostream& os = std::cout) { os << yesno(b) << '\n'; }

/// 空白区切りで書いて改行する（pair・tuple・vector は要素を空白区切り）
template <typename... Ts>
void print(const Ts&... xs) {
  std::size_t i = 0;
  ((std::cout << (i++ ? " " : ""), detail::write_one(std::cout, xs)), ...);
  std::cout << '\n';
}

/// print と同じ形式で書き、すぐ flush する（対話用）
template <typename... Ts>
void ask(const Ts&... xs) {
  print(xs...);
  std::cout.flush();
}

/// 小数点以下 digits 桁に丸めた文字列を返す
inline std::string fixed(long double x, int digits) {
  assert(0 <= digits && digits <= 100);
  int n = std::snprintf(nullptr, 0, "%.*Lf", digits, x);
  std::string s(static_cast<std::size_t>(n) + 1, '\0');
  std::snprintf(s.data(), s.size(), "%.*Lf", digits, x);
  s.pop_back();
  return s;
}

}  // namespace amentorimaru

#ifndef AMENTORIMARU_NO_INT128_STREAM
inline std::ostream& operator<<(std::ostream& os, __int128 x) { return os << amentorimaru::to_string(x); }
inline std::ostream& operator<<(std::ostream& os, unsigned __int128 x) { return os << amentorimaru::to_string(x); }
inline std::istream& operator>>(std::istream& is, __int128& x) {
  amentorimaru::detail::read_one(is, x);
  return is;
}
inline std::istream& operator>>(std::istream& is, unsigned __int128& x) {
  amentorimaru::detail::read_one(is, x);
  return is;
}
#endif
// END cpp/include/io/io.hpp
