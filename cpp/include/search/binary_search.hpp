#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/search/binary_search.hpp

// SEARCH-01 整数二分探索 / SEARCH-02 実数二分探索
//
// - bin_search(ok, ng, pred)  pred(ok) が真、pred(ng) が偽で、その間で真偽が一度だけ切り替わるとき、
//   |ok - ng| = 1 となる境界の ok 側を返す。ok < ng でも ok > ng でもよい。ok と ng 自体では pred を呼ばない。
//   幅は符号なしで計算するので型の全域でもあふれない。pred を ⌈log2 |ok - ng|⌉ 回呼ぶ。
//   例 棒 [8,5] から 3 本取れる最大の長さ: bin_search(1LL, 9LL, [&](ll x){ return 8/x + 5/x >= 3; }) == 4
// - bin_search_real(ok, ng, pred, iter = 100)  実数版。区間を iter 回半分にし ok 側を返す。pred を iter 回呼ぶ

#include <cassert>
#include <type_traits>

namespace amentorimaru {

/// pred(ok) が真・pred(ng) が偽のとき、境界の ok 側を返す（ok > ng も可）。O(log |ok − ng|) 回の評価
template <typename T, typename F>
T bin_search(T ok, T ng, F pred) {
  static_assert(std::is_integral<T>::value);
  using U = std::make_unsigned_t<T>;
  assert(ok != ng);
  while (true) {
    const U diff = ok < ng ? static_cast<U>(static_cast<U>(ng) - static_cast<U>(ok))
                           : static_cast<U>(static_cast<U>(ok) - static_cast<U>(ng));
    if (diff <= 1) break;
    const U half = static_cast<U>(diff / 2);
    const T mid = ok < ng ? static_cast<T>(static_cast<U>(static_cast<U>(ok) + half))
                          : static_cast<T>(static_cast<U>(static_cast<U>(ok) - half));
    if (pred(mid)) {
      ok = mid;
    } else {
      ng = mid;
    }
  }
  return ok;
}

/// 実数の二分探索で境界の ok 側を返す。iter 回の評価
template <typename F>
double bin_search_real(double ok, double ng, F pred, int iter = 100) {
  for (int i = 0; i < iter; i++) {
    double mid = ok + (ng - ok) / 2;
    if (pred(mid)) {
      ok = mid;
    } else {
      ng = mid;
    }
  }
  return ok;
}

}  // namespace amentorimaru
// END cpp/include/search/binary_search.hpp
