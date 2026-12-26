#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/random/seed.hpp

// RNG-01 固定 seed・可変 seed の切替
// LOCAL_TEST が定義され RANDOMIZED_SEED が未定義なら固定 seed、それ以外は時計由来の seed。
// 参考: Nyaan's Library (https://github.com/NyaanNyaan/library, CC0)

#include <chrono>

namespace amentorimaru {
namespace internal {

/// 時計などから作った seed を返す
inline unsigned long long non_deterministic_seed() {
  unsigned long long m = std::chrono::duration_cast<std::chrono::nanoseconds>(
                             std::chrono::system_clock::now().time_since_epoch())
                             .count();
  m ^= 9845834732710364265uLL;
  m ^= m << 24, m ^= m >> 31, m ^= m << 35;
  return m ? m : 88172645463325252uLL;  // xorshift の状態 0 を避ける
}

/// 固定の seed を返す
inline unsigned long long deterministic_seed() { return 88172645463325252uLL; }

/// LOCAL_TEST なら固定、それ以外は時計由来の seed を返す（RANDOMIZED_SEED で常に時計由来）
inline unsigned long long seed() {
#if defined(LOCAL_TEST) && !defined(RANDOMIZED_SEED)
  return deterministic_seed();
#else
  return non_deterministic_seed();
#endif
}

}  // namespace internal
}  // namespace amentorimaru
// END cpp/include/random/seed.hpp
