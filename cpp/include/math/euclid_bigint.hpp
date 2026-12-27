#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/euclid_bigint.hpp

// INT-16〜24・INT-01・02・07〜09 の多倍長版：math/euclid.hpp の関数を BigInt でも使えるようにする。
// このヘッダ 1 本で euclid.hpp と bigint.hpp の両方を読む。引数に BigInt を含むか <BigInt> を明示すると、
// 整数値の結果はすべて BigInt（通常の整数リテラルと混ぜてよい。符号なし 64 bit・128 bit も long long を経由せずに変換する）。
//
//   namespace E = amentorimaru::euclid;
//   BigInt n("1000000000000000000000000000000");  // 10^30
//   E::gcd(n, 96) == 32、E::lcm(n, 96) == 3 × 10^30、E::lcm<BigInt>(4000000000LL, 4000000001LL)
//   auto [h, u, v] = E::ext_gcd(n, 96);  // n·u + 96·v = h = 32
//
// 計算量は n, m を 10^9 進ブロック数として、除算 1 回 O(n + m(n − m + 1)) の各段の和（ext_gcd は商と余りを 1 回の除算で求める）。

#include "bigint.hpp"
#include "euclid.hpp"
// END cpp/include/math/euclid_bigint.hpp
