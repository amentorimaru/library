#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/base/debug.hpp

// BASE-04 範囲出力付きデバッグ
//
// - debug_print(os, x)  整数・文字列・pair・tuple・範囲 for できるコンテナ（入れ子可）を {a, b, ...} 形式で書く
// - debug_range(v, l, r, os = std::cerr)  v[l..r) を添字付きで書く。l, r は範囲内に切り詰める
// - AM_DEBUG(x, ...)  LOCAL が定義されていれば "x = 値" を標準エラーへ書き、未定義なら何もしない

#include <cstddef>
#include <iostream>
#include <iterator>
#include <ostream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

namespace amentorimaru {
namespace detail {
template <typename T, typename = void>
struct is_range : std::false_type {};
template <typename T>
struct is_range<T, std::void_t<decltype(std::begin(std::declval<const T&>()))>> : std::true_type {};
template <typename T, typename = void>
struct is_tuple_like : std::false_type {};
template <typename T>
struct is_tuple_like<T, std::void_t<decltype(std::tuple_size<T>::value)>> : std::true_type {};
}  // namespace detail

/// 整数・文字列・pair・tuple・コンテナ（入れ子可）を {a, b, ...} 形式で os に書く。O(要素数)
template <typename T>
void debug_print(std::ostream& os, const T& x) {
  if constexpr (std::is_same<T, std::string>::value || std::is_convertible<const T&, const char*>::value) {
    os << '"' << x << '"';
  } else if constexpr (std::is_same<T, __int128>::value || std::is_same<T, unsigned __int128>::value) {
    unsigned __int128 m = x < 0 ? static_cast<unsigned __int128>(0) - static_cast<unsigned __int128>(x)
                                : static_cast<unsigned __int128>(x);
    std::string s;
    do s += static_cast<char>('0' + static_cast<int>(m % 10)), m /= 10;
    while (m);
    os << (x < 0 ? "-" : "") << std::string(s.rbegin(), s.rend());
  } else if constexpr (detail::is_tuple_like<T>::value && !detail::is_range<T>::value) {
    os << '(';
    std::apply(
        [&](const auto&... e) {
          std::size_t i = 0;
          ((os << (i++ ? ", " : ""), debug_print(os, e)), ...);
        },
        x);
    os << ')';
  } else if constexpr (detail::is_range<T>::value) {
    os << '{';
    bool first = true;
    for (const auto& e : x) {
      if (!first) os << ", ";
      first = false;
      debug_print(os, e);
    }
    os << '}';
  } else {
    os << x;
  }
}

/// v[l..r) を添字付きで書く（l, r は範囲内に切り詰める）。O(r − l)
template <typename C>
void debug_range(const C& v, long long l, long long r, std::ostream& os = std::cerr) {
  const long long n = static_cast<long long>(std::size(v));
  if (l < 0) l = 0;
  if (r > n) r = n;
  os << "[" << l << ", " << r << "):";
  auto it = std::begin(v);
  std::advance(it, l < r ? l : 0);
  for (long long i = l; i < r; i++, ++it) {
    os << ' ' << i << ':';
    debug_print(os, *it);
  }
  os << '\n';
}

namespace detail {
inline void debug_names(std::ostream& os, const char*) { os << '\n'; }
template <typename T, typename... Rest>
void debug_names(std::ostream& os, const char* names, const T& x, const Rest&... rest) {
  // names はマクロ引数の文字列。括弧の外のカンマで区切る
  int depth = 0;
  const char* p = names;
  for (; *p && !(*p == ',' && depth == 0); p++) {
    if (*p == '(' || *p == '{' || *p == '[' || *p == '<') depth++;
    if (*p == ')' || *p == '}' || *p == ']' || *p == '>') depth--;
  }
  os.write(names, p - names);
  os << " = ";
  debug_print(os, x);
  if constexpr (sizeof...(Rest) > 0) {
    os << ",";
    debug_names(os, *p ? p + 1 : p, rest...);
  } else {
    os << '\n';
  }
}
}  // namespace detail

}  // namespace amentorimaru

#ifdef LOCAL
/// LOCAL 定義時だけ「x = 値」を標準エラーに書く（未定義なら何もしない）
#define AM_DEBUG(...) ::amentorimaru::detail::debug_names(std::cerr, #__VA_ARGS__, __VA_ARGS__)
#else
#define AM_DEBUG(...) ((void)0)
#endif
// END cpp/include/base/debug.hpp
