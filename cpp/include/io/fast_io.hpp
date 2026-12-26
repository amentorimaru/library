#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/io/fast_io.hpp

// IO-01 高速入力 / IO-02 バッファ出力
//
// - FastInput in(stdin)  fread でまとめて読む。in.read<T>() / in(a, b, ...) は空白区切りで
//   整数（符号付き・符号なし・128 bit）、char（空白以外の 1 文字）、std::string（1 語）、double / long double を読む。
//   入力が尽きたら in.eof() が真で、値は 0 / 空。O(バイト数)
// - FastOutput out(stdout)  out.write(x) / out(a, b, ...)（空白区切り + 改行）。同じ型を出力。
//   double は既定で小数点以下 15 桁（out.precision = 桁数で変更）。flush() または破棄時に書き出す。
// - fast_in / fast_out  stdin / stdout 用の共有オブジェクト。std::cin / std::cout と混ぜて使わない
//   （混ぜる場合は fast_out.flush() してから）。

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <type_traits>

namespace amentorimaru {

/// fread でまとめて読む高速入力
struct FastInput {
  static constexpr std::size_t BUF = 1 << 16;
  std::FILE* fp;
  char buf[BUF];
  std::size_t pos = 0, len = 0;
  bool ended = false;

  /// ファイル f から読む入力を作る
  explicit FastInput(std::FILE* f = stdin) : fp(f) {}

  int peek() {
    if (pos == len) {
      len = std::fread(buf, 1, BUF, fp);
      pos = 0;
      if (len == 0) return -1;
    }
    return static_cast<unsigned char>(buf[pos]);
  }
  int get() {
    int c = peek();
    if (c >= 0) ++pos;
    return c;
  }
  // 空白を飛ばし、次の非空白文字を返す（尽きたら -1）
  int skip() {
    int c;
    while ((c = peek()) >= 0 && c <= ' ') ++pos;
    if (c < 0) ended = true;
    return c;
  }
  /// 入力が尽きたか。O(1)
  bool eof() const { return ended; }

  /// 空白区切りの 1 語を読む。O(長さ)
  std::string word() {
    std::string s;
    if (skip() < 0) return s;
    int c;
    while ((c = peek()) > ' ') s += static_cast<char>(c), ++pos;
    return s;
  }

  /// 整数（128 bit 可）・char・string・浮動小数点を 1 つ読む（尽きたら 0 か空）。O(長さ)
  template <typename T>
  T read() {
    if constexpr (std::is_same<T, char>::value) {
      return skip() < 0 ? '\0' : static_cast<char>(get());
    } else if constexpr (std::is_same<T, std::string>::value) {
      return word();
    } else if constexpr (std::is_floating_point<T>::value) {
      std::string s = word();
      if constexpr (std::is_same<T, long double>::value) {
        return s.empty() ? 0 : std::strtold(s.c_str(), nullptr);
      } else {
        return s.empty() ? 0 : static_cast<T>(std::strtod(s.c_str(), nullptr));
      }
    } else {
      static_assert(std::is_integral<T>::value || std::is_same<T, __int128>::value ||
                    std::is_same<T, unsigned __int128>::value);
      int c = skip();
      if (c < 0) return T(0);
      bool neg = false;
      if (c == '-' || c == '+') neg = c == '-', ++pos;
      // 符号なしで組み立て、最後に符号を付ける（最小値も読める）
      using U = std::conditional_t<(sizeof(T) > 8), unsigned __int128, unsigned long long>;
      U x = 0;
      while ((c = peek()) >= '0' && c <= '9') x = x * 10 + static_cast<U>(c - '0'), ++pos;
      return static_cast<T>(neg ? U(0) - x : x);
    }
  }

  /// in(a, b, ...) で順に読む
  template <typename... T>
  void operator()(T&... xs) {
    ((xs = read<T>()), ...);
  }
};

/// バッファにためて書く高速出力（破棄時か flush で書き出す）
struct FastOutput {
  static constexpr std::size_t BUF = 1 << 16;
  std::FILE* fp;
  char buf[BUF];
  std::size_t len = 0;
  /// 浮動小数点の小数点以下の桁数（既定 15）
  int precision = 15;

  /// ファイル f に書く出力を作る
  explicit FastOutput(std::FILE* f = stdout) : fp(f) {}
  ~FastOutput() { flush(); }
  FastOutput(const FastOutput&) = delete;
  FastOutput& operator=(const FastOutput&) = delete;

  /// ためた内容を書き出す
  void flush() {
    std::fwrite(buf, 1, len, fp);
    len = 0;
    std::fflush(fp);
  }
  /// 1 文字書く。O(1)
  void put(char c) {
    if (len == BUF) flush();
    buf[len++] = c;
  }
  void write_bytes(const char* s, std::size_t n) {
    for (std::size_t i = 0; i < n; i++) put(s[i]);
  }

  /// 値を 1 つ書く（整数・文字・文字列・浮動小数点）。O(長さ)
  template <typename T>
  void write(const T& x) {
    if constexpr (std::is_same<T, char>::value) {
      put(x);
    } else if constexpr (std::is_same<T, std::string>::value) {
      write_bytes(x.data(), x.size());
    } else if constexpr (std::is_convertible<const T&, const char*>::value) {
      const char* s = x;
      write_bytes(s, std::strlen(s));
    } else if constexpr (std::is_same<T, bool>::value) {
      put(x ? '1' : '0');
    } else if constexpr (std::is_floating_point<T>::value) {
      char tmp[512];
      int n = std::snprintf(tmp, sizeof(tmp), "%.*Lf", precision, static_cast<long double>(x));
      assert(0 <= n && n < static_cast<int>(sizeof(tmp)));
      write_bytes(tmp, static_cast<std::size_t>(n));
    } else {
      static_assert(std::is_integral<T>::value || std::is_same<T, __int128>::value ||
                    std::is_same<T, unsigned __int128>::value);
      using U = std::conditional_t<(sizeof(T) > 8), unsigned __int128, unsigned long long>;
      U m = static_cast<U>(x);
      if constexpr (std::is_signed<T>::value || std::is_same<T, __int128>::value) {
        if (x < 0) put('-'), m = U(0) - m;
      }
      char tmp[40];
      int n = 0;
      do tmp[n++] = static_cast<char>('0' + static_cast<int>(m % 10)), m /= 10;
      while (m);
      while (n) put(tmp[--n]);
    }
  }

  /// out(a, b, ...) で空白区切りに書いて改行する
  template <typename... T>
  void operator()(const T&... xs) {
    std::size_t i = 0;
    ((i++ ? put(' ') : void(), write(xs)), ...);
    put('\n');
  }
};

/// stdin 用の共有入力（std::cin と混ぜない）
inline FastInput fast_in;
/// stdout 用の共有出力（std::cout と混ぜるなら先に flush）
inline FastOutput fast_out;

}  // namespace amentorimaru
// END cpp/include/io/fast_io.hpp
