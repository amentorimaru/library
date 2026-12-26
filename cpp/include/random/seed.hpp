#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/random/seed.hpp

// RNG-01 固定 seed・可変 seed の切替
// LOCAL_TEST が定義され RANDOMIZED_SEED が未定義なら固定 seed、それ以外は時計由来の seed。
// 参考: Nyaan's Library (https://github.com/NyaanNyaan/library, CC0)

#include <chrono>

namespace amentorimaru {
namespace internal {

inline unsigned long long non_deterministic_seed() {
  unsigned long long m = std::chrono::duration_cast<std::chrono::nanoseconds>(
                             std::chrono::system_clock::now().time_since_epoch())
                             .count();
  m ^= 9845834732710364265uLL;
  m ^= m << 24, m ^= m >> 31, m ^= m << 35;
  return m ? m : 88172645463325252uLL;  // xorshift の状態 0 を避ける
}

inline unsigned long long deterministic_seed() { return 88172645463325252uLL; }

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
