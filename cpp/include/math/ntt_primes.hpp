#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/ntt_primes.hpp

// CONV-01 NTT 用の法と原始根の定数表（C++17 の inline constexpr）
// （ACL の internal_math.hpp、maspy の NTT 設定、出題例から選定）を独立に再計算して確認したもの。
// P − 1 = q·2^k（q は奇数）、g は P の原始根、ω = g^q（位数 2^k の根）。定数はこの表にだけ書く。
//
// - ntt_prime_table[0..11]  NTT 用の 12 法、[12..13]  長い NTT に向かない既知の 2 法（1000000007、1000000009）
//   ntt_registered_count = 12。各要素は {p, g, k, root}（root = ω）
// - ntt_table_index(P)  表の添字（無ければ -1）
// - ntt_traits<P>  is_prime、primitive_root（g）、max_log（k）、root（ω）、supports_length(L)。
//   表の法は表の値をそのまま使い、素因数分解や原始根の探索をしない。表外の P はコンパイル時に
//   素数判定してから原始根を探す（合成数なら primitive_root = root = 0、max_log = -1）。
//   supports_length(L) は変換長 L が 2 冪（1 以上）で L <= 2^max_log のとき真。0・非 2 冪・上限超過は偽。
//   多項式の出力長（n + m − 1）ではなく、変換長であることに注意。
//   例 ntt_traits<998244353>::primitive_root == 3、max_log == 23、root == 15311432、supports_length(1u << 23)
// - ntt_max_log(P)、ntt_supports(P, L)  実行時の法にも使える同じ判定（表を先に引き、表外だけ素数判定）
// - ntt_detail::find_primitive_root(P)  素数 P の原始根（表外用。合成数を渡さない）

#include <cstddef>
#include <cstdint>

namespace amentorimaru {

/// NTT 用の法の情報 {p, 原始根 g, 2 の指数 k, 位数 2^k の根}
struct NttPrimeInfo {
  std::uint32_t p, g;
  int k;
  std::uint32_t root;
};
inline constexpr NttPrimeInfo ntt_prime_table[14] = {
    {998244353, 3, 23, 15311432},     // 既定、ACL、Library Checker
    {754974721, 11, 24, 739831874},   // ★ CRT、ACL
    {167772161, 3, 25, 243},          // ★ CRT、ACL
    {469762049, 3, 26, 2187},         // ★ CRT、ACL
    {924844033, 5, 21, 44009197},     // AtCoder AGC005 D・F
    {1012924417, 5, 21, 673144645},   // yukicoder No.963、maspy
    {1004535809, 3, 21, 702606812},   // maspy
    {880803841, 26, 23, 273508579},   // maspy
    {943718401, 7, 22, 754500478},    // maspy
    {120586241, 6, 20, 57539930},     // maspy
    {1224736769, 3, 24, 1098543633},  // 2^24 対応の別の法
    {2013265921, 31, 27, 440564289},  // 表で最長の 2^27 対応
    {1000000007, 5, 1, 1000000006},   // 既知の法（長さ 2 まで）
    {1000000009, 13, 3, 827747651},   // 既知の法（長さ 8 まで）
};
/// 表のうち NTT 用の法の個数（12）
inline constexpr int ntt_registered_count = 12;

/// 法 P の表の添字を返す（無ければ −1）。O(表の大きさ)
constexpr int ntt_table_index(std::uint32_t P) {
  for (int i = 0; i < 14; i++)
    if (ntt_prime_table[i].p == P) return i;
  return -1;
}

namespace ntt_detail {
constexpr std::uint32_t pow_mod(std::uint64_t a, std::uint64_t e, std::uint32_t m) {
  std::uint64_t r = 1 % m;
  a %= m;
  for (; e; e >>= 1, a = a * a % m)
    if (e & 1) r = r * a % m;
  return static_cast<std::uint32_t>(r);
}
// 32 bit の素数判定（試し割り、最大約 2.3 万回）
constexpr bool is_prime_u32(std::uint32_t n) {
  if (n < 2) return false;
  if (n % 2 == 0) return n == 2;
  for (std::uint32_t d = 3; static_cast<std::uint64_t>(d) * d <= n; d += 2)
    if (n % d == 0) return false;
  return true;
}
constexpr int two_exponent(std::uint32_t x) {  // x >= 1
  int k = 0;
  while ((x & 1) == 0) x >>= 1, k++;
  return k;
}
// 素数 P の最小の原始根（P − 1 の素因数分解で判定）。合成数を渡さないこと
constexpr std::uint32_t find_primitive_root(std::uint32_t P) {
  if (P == 2) return 1;
  std::uint32_t ps[32] = {};
  int c = 0;
  std::uint32_t x = P - 1;
  for (std::uint32_t d = 2; static_cast<std::uint64_t>(d) * d <= x; d++)
    if (x % d == 0) {
      ps[c++] = d;
      while (x % d == 0) x /= d;
    }
  if (x > 1) ps[c++] = x;
  for (std::uint32_t g = 2;; g++) {
    bool ok = true;
    for (int i = 0; i < c; i++)
      if (pow_mod(g, (P - 1) / ps[i], P) == 1) {
        ok = false;
        break;
      }
    if (ok) return g;
  }
}
}  // namespace ntt_detail

// 実行時にも使える判定（表を先に引く。表外は素数判定してから 2 の指数を数える）
/// 法 P で扱える最大の log2(変換長) を返す（素数でなければ −1）。O(√P)（表の法は O(1)）
constexpr int ntt_max_log(std::uint32_t P) {
  const int i = ntt_table_index(P);
  if (i >= 0) return ntt_prime_table[i].k;
  if (!ntt_detail::is_prime_u32(P)) return -1;
  return ntt_detail::two_exponent(P - 1);
}
/// 法 P で変換長 L の NTT ができるか。O(√P)（表の法は O(1)）
constexpr bool ntt_supports(std::uint32_t P, std::size_t L) {
  if (L == 0 || (L & (L - 1)) != 0) return false;
  const int k = ntt_max_log(P);
  return k >= 0 && k < 63 && L <= (std::size_t(1) << k);
}

/// コンパイル時の法 P の NTT 情報（is_prime・primitive_root・max_log・root）
template <std::uint32_t P>
struct ntt_traits {
  static constexpr int index = ntt_table_index(P);
  static constexpr bool known = index >= 0;
  /// P が素数か
  static constexpr bool is_prime = known || ntt_detail::is_prime_u32(P);
  /// 変換長の上限の log2（素数でなければ −1）
  static constexpr int max_log = known ? ntt_prime_table[index < 0 ? 0 : index].k : is_prime ? ntt_detail::two_exponent(P - 1) : -1;
  /// 原始根（素数でなければ 0）
  static constexpr std::uint32_t primitive_root =
      known ? ntt_prime_table[index < 0 ? 0 : index].g : is_prime ? ntt_detail::find_primitive_root(P) : 0;
  /// 位数 2^max_log の根
  static constexpr std::uint32_t root =
      known ? ntt_prime_table[index < 0 ? 0 : index].root : is_prime ? ntt_detail::pow_mod(primitive_root, (P - 1) >> max_log, P) : 0;
  /// 変換長 L（2 冪）に対応するか。O(1)
  static constexpr bool supports_length(std::size_t L) {
    return is_prime && L != 0 && (L & (L - 1)) == 0 && L <= (std::size_t(1) << (max_log < 0 ? 0 : max_log));
  }
};

}  // namespace amentorimaru
// END cpp/include/math/ntt_primes.hpp
