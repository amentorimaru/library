// INT-13 Fraction の型の最小値・最大値付近。fraction.cpp（assert 有効）と fraction_ndebug.cpp（NDEBUG）の両方から読み、
// 同じ期待値を照合する。assert に頼らず FX_CHECK で確かめる
#pragma once
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <string>

#include "../../cpp/include/math/fraction.hpp"

#define FX_CHECK(c)                                                    \
  do {                                                                 \
    if (!(c)) {                                                        \
      std::fprintf(stderr, "%s:%d: FX_CHECK(%s)\n", __FILE__, __LINE__, #c); \
      std::abort();                                                    \
    }                                                                  \
  } while (0)

namespace fraction_extremes {
namespace A = amentorimaru;

template <typename T>
bool is(const A::Fraction<T>& a, T n, T d) {
  return a.num == n && a.den == d;
}
// ⌊(2n + d) / 2d⌋ を 128 bit で（n, d は int・long long の範囲）
inline __int128 ref_round(__int128 n, __int128 d) {
  __int128 a = 2 * n + d, b = 2 * d, q = a / b;
  return (a % b != 0 && a < 0) ? q - 1 : q;
}

template <typename T>
void minmax_suite() {
  using F = A::Fraction<T>;
  const T L = std::numeric_limits<T>::min(), H = std::numeric_limits<T>::max();
  const T quarter = static_cast<T>(-(L / 2));  // 2^(w−2)
  // 除算は逆数を T に格納せずに約分する
  FX_CHECK(is(F(L) / F(L), T(1), T(1)));
  FX_CHECK(is(F(0) / F(L), T(0), T(1)));
  FX_CHECK(is(F(2) / F(L), T(-1), quarter));
  FX_CHECK(is(F(-2) / F(L), T(1), quarter));
  FX_CHECK(is(F(L) / F(2), static_cast<T>(L / 2), T(1)));
  FX_CHECK(is(F(L) / F(-2), quarter, T(1)));
  FX_CHECK(is(F(L, 3) / F(L, 3), T(1), T(1)));
  // 正規化は約分してから符号を戻す
  FX_CHECK(is(F(L, T(-2)), quarter, T(1)));
  FX_CHECK(is(F(L, L), T(1), T(1)));
  FX_CHECK(is(F(L, T(2)), static_cast<T>(L / 2), T(1)));
  FX_CHECK(is(F(T(-4), L), T(1), static_cast<T>(quarter / 2)));
  // 乗算と加減算
  FX_CHECK(is(F(L) * F(1, 2), static_cast<T>(L / 2), T(1)));
  FX_CHECK(is(F(L, 3) * F(3, 2), static_cast<T>(L / 2), T(1)));
  FX_CHECK(is(F(L) + F(H), T(-1), T(1)));
  FX_CHECK(is(F(H) - F(H), T(0), T(1)));
  FX_CHECK(is(F(L + 1) - F(1), L, T(1)));
  FX_CHECK(is(F(H, 2) + F(H, 2), H, T(1)));
  {
    F x(L + 1);
    --x;
    FX_CHECK(is(x, L, T(1)));
    ++x;
    FX_CHECK(is(x, static_cast<T>(L + 1), T(1)));
  }
  // round_half_up：商と余りで丸め、途中であふれない
  FX_CHECK(F(H).round_half_up() == H);
  FX_CHECK(F(L).round_half_up() == L);
  FX_CHECK(F(1, H).round_half_up() == 0);
  FX_CHECK(F(-1, H).round_half_up() == 0);
  FX_CHECK(F(H - 1, H).round_half_up() == 1);
  FX_CHECK(F(H, 2).round_half_up() == static_cast<T>(H / 2 + 1));  // 2^(w−2) − 1/2 → 2^(w−2)
  FX_CHECK(F(L + 1, 2).round_half_up() == static_cast<T>(-(H / 2)));  // −(2^(w−2) − 1/2) → −2^(w−2) + 1
  FX_CHECK(F(L, H).round_half_up() == -1);
  FX_CHECK(F(H, H - 1).round_half_up() == 1);
  FX_CHECK(F(L / 2 * 2 + 1, 2).round_half_up() == static_cast<T>(L / 2 + 1));  // 負の半整数は正の無限大側
  FX_CHECK(F(H).floor() == H && F(H).ceil() == H && F(L).floor() == L && F(L).ceil() == L);
  FX_CHECK(F(L + 1, 2).floor() == static_cast<T>(L / 2) && F(L + 1, 2).ceil() == static_cast<T>(L / 2 + 1));
  // 文字列の往復（最小値も読める）
  for (T v : {L, H, T(0), static_cast<T>(L + 1)}) {
    std::ostringstream os;
    os << F(v);
    std::istringstream is(os.str());
    F r;
    is >> r;
    FX_CHECK(r == F(v));
  }
  {
    std::istringstream is(to_string(F(L, 3)));
    F r;
    is >> r;
    FX_CHECK(r == F(L, 3));
  }
  // 負の指数（最小値の指数も扱う）
  FX_CHECK(pow(F(1), LLONG_MIN) == 1 && pow(F(-1), LLONG_MIN) == 1 && pow(F(-1), LLONG_MIN + 1) == -1);
  FX_CHECK(is(pow(F(2), -3), T(1), T(8)) && is(pow(F(-2, 3), -3), T(-27), T(8)));
  FX_CHECK(is(pow(F(-2), 0), T(1), T(1)) && is(pow(F(0), 5), T(0), T(1)));
  // 収まる範囲の inv・単項マイナス・abs
  FX_CHECK(is(F(L + 1).inv(), T(-1), H) && is(-F(L + 1), H, T(1)) && is(abs(F(L + 1)), H, T(1)));
  FX_CHECK(is(F(-3, 7).inv(), T(-7), T(3)) && is(abs(F(-3, 7)), T(3), T(7)));
}

// 小さい分数の round_half_up を定義式と照合（半整数とその両隣を含む）
template <typename T>
void round_small() {
  using F = A::Fraction<T>;
  for (int n = -60; n <= 60; n++)
    for (int d = 1; d <= 12; d++) FX_CHECK(static_cast<__int128>(F(T(n), T(d)).round_half_up()) == ref_round(n, d));
  // k + 1/2 とその両隣（±1/(H/8)。通分後の分子 (2k+1)(H/8) と分母が T に収まる）
  const T H = std::numeric_limits<T>::max();
  for (T k : {T(-3), T(-1), T(0), T(2)}) {
    const F half = F(2 * k + 1, 2), eps = F(1, H / 8);
    FX_CHECK(half.round_half_up() == k + 1);
    FX_CHECK((half - eps).round_half_up() == k);
    FX_CHECK((half + eps).round_half_up() == k + 1);
  }
}

inline void run_all() {
  minmax_suite<int>();
  minmax_suite<long long>();
  minmax_suite<__int128>();
  round_small<int>();
  round_small<long long>();
  round_small<__int128>();
  // 128 bit の最小値の文字列
  {
    std::istringstream is("-170141183460469231731687303715884105728 -170141183460469231731687303715884105728/-2");
    A::Fraction<__int128> a, b;
    is >> a >> b;
    FX_CHECK(a.num == std::numeric_limits<__int128>::min() && a.den == 1);
    FX_CHECK(b.num == (static_cast<__int128>(1) << 126) && b.den == 1);
    FX_CHECK(to_string(a) == "-170141183460469231731687303715884105728/1");
  }
}
}  // namespace fraction_extremes
