#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

#include <csignal>
#include <sys/wait.h>
#include <unistd.h>

#include "../../cpp/include/math/combinatorics.hpp"
#include "../../cpp/include/math/convolution.hpp"
#include "../../cpp/include/math/ntt.hpp"
#include "../../cpp/include/math/ntt_primes.hpp"
#include "../../cpp/include/math/fps.hpp"
#include "../../cpp/include/math/gf2.hpp"
#include "../../cpp/include/math/matrix.hpp"
#include "../../cpp/include/math/modint.hpp"
#include "../../cpp/include/math/numeric.hpp"
#include "../../cpp/include/math/set_function.hpp"

namespace A = amentorimaru;
using mint = A::modint998244353;
using M7 = A::modint1000000007;
static std::mt19937_64 mt(5);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(long long x) { return static_cast<std::size_t>(x); }

template <typename T>
static std::vector<T> naive_mul(const std::vector<T>& a, const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  std::vector<T> c(a.size() + b.size() - 1, T());
  for (std::size_t i = 0; i < a.size(); i++) for (std::size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
  return c;
}
template <typename T>
static std::vector<T> rnd_vec(std::size_t n) {
  std::vector<T> v(n);
  for (auto& x : v) x = T(static_cast<long long>(mt() % 1000000007));
  return v;
}
template <typename T>
static std::vector<T> trunc(std::vector<T> a, std::size_t n) {
  a.resize(n, T());
  return a;
}

// ===== NEXT.md 第2回 7：NTT 専用ヘッダと法の表 =====
// テスト側で独立に計算する（本体の表から期待値をコピーしない）
static bool t_is_prime(std::uint64_t n) {
  if (n < 2) return false;
  for (std::uint64_t d = 2; d * d <= n; d++)
    if (n % d == 0) return false;
  return true;
}
static std::uint64_t t_pow(std::uint64_t a, std::uint64_t e, std::uint64_t m) {
  std::uint64_t r = 1 % m;
  a %= m;
  for (; e; e >>= 1, a = a * a % m)
    if (e & 1) r = r * a % m;
  return r;
}
static std::vector<long long> naive_mod(const std::vector<long long>& a, const std::vector<long long>& b, long long m) {
  if (a.empty() || b.empty()) return {};
  std::vector<long long> c(a.size() + b.size() - 1, 0);
  for (std::size_t i = 0; i < a.size(); i++)
    for (std::size_t j = 0; j < b.size(); j++) {
      long long x = ((a[i] % m) + m) % m, y = ((b[j] % m) + m) % m;
      c[i + j] = static_cast<long long>((static_cast<unsigned __int128>(x) * static_cast<unsigned long long>(y) + static_cast<unsigned long long>(c[i + j])) %
                                        static_cast<unsigned long long>(m));
    }
  return c;
}
static std::vector<long long> rnd_ll(std::size_t n) {
  std::vector<long long> v(n);
  for (auto& x : v) x = static_cast<long long>(mt() % 2000000001ULL) - 1000000000LL;  // 負数を含む
  return v;
}

template <std::uint32_t P>
static void check_one_prime() {
  using tr = A::ntt_traits<P>;
  using mt_ = A::StaticModInt<P>;
  // 定数の独立検証：素数、P−1 = q·2^k（q 奇数）、g は原始根、ω = g^((P−1)/2^k)、ω^(2^(k−1)) = −1
  assert(t_is_prime(P));
  const std::uint64_t pm = P - 1;
  int k = 0;
  while (((pm >> k) & 1) == 0) k++;
  assert(tr::max_log == k && ((pm >> k) & 1) == 1);
  std::uint64_t x = pm;
  for (std::uint64_t r = 2; r * r <= x; r++)
    if (x % r == 0) {
      assert(t_pow(tr::primitive_root, pm / r, P) != 1);
      while (x % r == 0) x /= r;
    }
  if (x > 1) assert(t_pow(tr::primitive_root, pm / x, P) != 1);
  assert(t_pow(tr::primitive_root, pm, P) == 1);
  assert(tr::root == t_pow(tr::primitive_root, pm >> k, P));
  if (k >= 1) assert(t_pow(tr::root, 1ULL << (k - 1), P) == P - 1);
  assert(tr::supports_length(std::size_t(1) << k) && !tr::supports_length(std::size_t(1) << (k + 1)));
  assert(!tr::supports_length(0) && !tr::supports_length(3) && tr::supports_length(1));
  if (k < 7) return;  // 1000000007・1000000009 は長い NTT をしない
  // NTT の往復（長さ 1024 か対応上限の小さい方）
  {
    const std::size_t L = std::min<std::size_t>(1024, std::size_t(1) << k);
    std::vector<mt_> v(L);
    for (auto& e : v) e = mt_(static_cast<long long>(mt() % P));
    auto w = v;
    A::ntt(w, false);
    A::ntt(w, true);
    assert(w == v);
  }
  // 単一法・自動選択・愚直解（負数、短い側 40 と 41、両方長い）
  for (auto [n, m] : std::vector<std::pair<int, int>>{{40, 100}, {41, 45}, {41, 41}, {63, 67}, {127, 131}, {256, 260}}) {
    auto a = rnd_ll(z(n)), b = rnd_ll(z(m));
    auto want = naive_mod(a, b, P);
    assert(A::convolution_ntt<P>(a, b) == want);
    assert(A::convolution_mod(a, b, P) == want);
    assert(A::convolution_mod_route(z(n), z(m), P) == (std::min(n, m) <= 40 ? A::ConvRoute::naive : A::ConvRoute::single));
  }
  assert(A::convolution_ntt<P>({}, {1, 2}).empty() && A::convolution_mod({1}, {}, P).empty());
}
template <int I = 0>
static void check_all_primes() {
  if constexpr (I < 14) {
    check_one_prime<A::ntt_prime_table[I].p>();
    check_all_primes<I + 1>();
  }
}

static void ntt_suite() {
  // 公開例
  static_assert(A::ntt_traits<998244353>::primitive_root == 3);
  static_assert(A::ntt_traits<998244353>::max_log == 23);
  static_assert(A::ntt_traits<998244353>::root == 15311432);
  static_assert(A::ntt_traits<998244353>::supports_length(1u << 23));
  static_assert(!A::ntt_traits<998244353>::supports_length(1u << 24));
  static_assert(std::is_same_v<A::modint924844033, A::StaticModInt<924844033>>);
  static_assert(std::is_same_v<A::modint1000000009, A::StaticModInt<1000000009>>);
  // 表外：合成数 1048577 = 17·61681 と素数 257
  static_assert(!A::ntt_traits<1048577>::is_prime && A::ntt_traits<1048577>::max_log == -1);
  static_assert(!A::ntt_traits<1048577>::supports_length(1 << 20) && !A::ntt_supports(1048577, 1 << 20));
  static_assert(A::ntt_traits<257>::is_prime && A::ntt_traits<257>::max_log == 8 && A::ntt_traits<257>::primitive_root == 3);
  check_all_primes();
  // 表外の素数 257：L = 128 で直接変換
  {
    using m257 = A::StaticModInt<257>;
    std::vector<m257> v(128);
    for (auto& e : v) e = m257(static_cast<long long>(mt() % 257));
    auto w = v;
    A::ntt(w, false);
    A::ntt(w, true);
    assert(w == v);
    std::vector<m257> a(41), b(50);  // 結果長 90 → L = 128
    for (auto& e : a) e = m257(static_cast<long long>(mt() % 257));
    for (auto& e : b) e = m257(static_cast<long long>(mt() % 257));
    assert(A::ntt_length(41, 50) == 128);
    assert(A::convolution(a, b) == naive_mul(a, b));
    assert(A::poly_mul(a, b) == naive_mul(a, b));
  }
  // 既定法：省略と明示が一致
  {
    auto a = rnd_ll(300), b = rnd_ll(200);
    auto c = A::convolution_ntt(a, b);
    assert(c == A::convolution_ntt<998244353>(a, b) && c == A::convolution_mod(a, b) && c == A::convolution_mod(a, b, 998244353));
    assert(c == naive_mod(a, b, 998244353));
  }
  // 法 1・1000000007・1000000009・1048577・表外の法（短い側 40 と 41）
  for (long long m : {1LL, 1000000007LL, 1000000009LL, 1048577LL, 2147483647LL, 2LL, 3LL})
    for (auto [n, k] : std::vector<std::pair<int, int>>{{0, 5}, {1, 1}, {40, 90}, {41, 41}, {41, 200}, {150, 170}}) {
      auto a = rnd_ll(z(n)), b = rnd_ll(z(k));
      assert(A::convolution_mod(a, b, m) == naive_mod(a, b, m));
      auto r = A::convolution_mod_route(z(n), z(k), m);
      if (n == 0) assert(r == A::ConvRoute::empty);
      else if (m == 1) assert(r == A::ConvRoute::zero);
      else if (std::min(n, k) <= 40) assert(r == A::ConvRoute::naive);
      else assert(r == A::ConvRoute::crt);
    }
  // FPS：1048577 は直接 NTT に送らない（convolution_mod の CRT 経由）
  {
    using mc = A::StaticModInt<1048577>;
    std::vector<mc> a(100), b(77);
    for (auto& e : a) e = mc(static_cast<long long>(mt() % 1048577));
    for (auto& e : b) e = mc(static_cast<long long>(mt() % 1048577));
    assert(!A::ntt_supports_mint<mc>(A::ntt_length(100, 77)));
    assert(A::poly_mul(a, b) == naive_mul(a, b));
  }
  // 境界：入力サイズだけで経路を検査（巨大な配列は作らない）
  {
    const std::size_t e22 = std::size_t(1) << 22, e23 = std::size_t(1) << 23, e26 = std::size_t(1) << 26;
    assert(A::ntt_length(e22, e22) == e23 && A::ntt_length(e22 + 1, e22) == e23 && A::ntt_length(e22 + 1, e22 + 1) == (e23 << 1));
    assert(A::convolution_mod_route(e22, e22, 998244353) == A::ConvRoute::single);         // L = 2^23
    assert(A::convolution_mod_route(e22 + 1, e22 + 1, 998244353) == A::ConvRoute::crt);    // L = 2^24
    assert(A::convolution_mod_route(e23 + 1, e23 + 1, 998244353) == A::ConvRoute::unsupported);  // L = 2^25
    assert(A::convolution_mod_route(e26, e26, 2013265921) == A::ConvRoute::single);        // L = 2^27
    assert(A::convolution_mod_route(e22 + 1, e22 + 1, 1000000007) == A::ConvRoute::crt);
    assert(A::convolution_mod_route(e23 + 1, e23 + 1, 2013265921) == A::ConvRoute::single);  // L = 2^25 <= 2^27
    assert(A::convolution_mod_route(e22 + 1, e22 + 1, 469762049) == A::ConvRoute::single);  // 2^24 <= 2^26
    assert(A::convolution_mod_route(e22 + 1, e22 + 1, 120586241) == A::ConvRoute::crt);    // 2^24 > 2^20
    assert(A::convolution_ntt_supported<998244353>(e22, e22) && !A::convolution_ntt_supported<998244353>(e22 + 1, e22 + 1));
    assert(A::convolution_ntt_supported<998244353>(40, std::size_t(1) << 30));  // 短い側 40 は素朴法
    // review-round2：長さだけの判定で表せない長さ（配列は作らない）
    const std::size_t big = std::size_t(1) << 63, mx = SIZE_MAX;
    assert(A::ntt_length(big, 41) == 0 && A::ntt_length(mx, 41) == 0 && A::ntt_length(mx, 1) == 0);
    assert(A::ntt_length(big, 1) == big && A::ntt_length(big - 1, 2) == big && A::ntt_length(big, 2) == 0);
    assert(A::ntt_length(0, mx) == 0 && A::ntt_length(1, 1) == 1);
    assert(!A::convolution_ntt_supported<998244353>(big, 41) && !A::convolution_ntt_supported<998244353>(mx, 41));
    assert(!A::convolution_ntt_supported<998244353>(mx, 2) && A::convolution_ntt_supported<998244353>(0, mx));
    assert(A::convolution_mod_route(big, 41, 998244353) == A::ConvRoute::unsupported);
    assert(A::convolution_mod_route(mx, 41, 998244353) == A::ConvRoute::unsupported);
    assert(A::convolution_mod_route(mx, 2, 998244353) == A::ConvRoute::unsupported);
    assert(A::convolution_mod_route(mx, 0, 998244353) == A::ConvRoute::empty);
    assert(!A::ntt_traits<998244353>::supports_length(0) && !A::ntt_supports_mint<mint>(0));
  }
  // 動的な法：法を変えると根の表を作り直す（古い根を使い回さない）
  {
    using dm = A::modint;
    const long long saved = dm::mod();
    for (long long m : {998244353LL, 469762049LL, 257LL, 998244353LL}) {
      dm::set_mod(m);
      std::vector<dm> v(128);
      for (auto& e : v) e = dm(static_cast<long long>(mt() % static_cast<unsigned long long>(m)));
      auto w = v;
      A::ntt(w, false);
      A::ntt(w, true);
      assert(w == v);
      std::vector<dm> a(60), b(61);
      for (auto& e : a) e = dm(static_cast<long long>(mt() % static_cast<unsigned long long>(m)));
      for (auto& e : b) e = dm(static_cast<long long>(mt() % static_cast<unsigned long long>(m)));
      assert(A::ntt_supports_mint<dm>(128));
      assert(A::poly_mul(a, b) == naive_mul(a, b));
    }
    dm::set_mod(1048577);
    assert(!A::ntt_supports_mint<dm>(128));
    std::vector<dm> a(60), b(61);
    for (auto& e : a) e = dm(static_cast<long long>(mt() % 1048577));
    for (auto& e : b) e = dm(static_cast<long long>(mt() % 1048577));
    assert(A::poly_mul(a, b) == naive_mul(a, b));
    dm::set_mod(saved);
  }
}

// guide/fps-performance.md 手順 1〜3：高速版・疎な漸化式と汎用版の一致、定義式による独立検算
template <typename T>
static void fps_fast_suite(bool small_vals) {
  auto rnd = [&](std::size_t n) {
    std::vector<T> v(n);
    for (auto& x : v) x = T(small_vals ? ri(-3, 3) : static_cast<long long>(mt() % 1000000007));
    return v;
  };
  auto D = [](const std::vector<T>& f) {  // x f'
    std::vector<T> r(f.size());
    for (std::size_t i = 0; i < f.size(); i++) r[i] = f[i] * T(static_cast<long long>(i));
    return r;
  };
  for (std::size_t n : {0, 1, 2, 3, 4, 5, 7, 8, 9, 31, 32, 33, 63, 64, 65, 100, 255, 256, 257, 1000}) {
    for (int sparse = 0; sparse < 3; sparse++) {
      // sparse 0: 密、1: 定数項以外の非零項 10 個、2: 11 個（疎な分岐の打ち切り）
      std::size_t len = n + static_cast<std::size_t>(ri(0, 3));
      auto f = rnd(len);
      if (sparse) {
        std::fill(f.begin(), f.end(), T());
        const int K = sparse == 1 ? 10 : 11;
        // 位置を重複させない（len − 1 >= K なら定数項以外の非零項はちょうど K 個）
        std::vector<std::size_t> pos(len > 1 ? len - 1 : 0);
        std::iota(pos.begin(), pos.end(), std::size_t(1));
        std::shuffle(pos.begin(), pos.end(), mt);
        for (std::size_t t = 0; t < std::min<std::size_t>(static_cast<std::size_t>(K), pos.size()); t++)
          f[pos[t]] = T(static_cast<long long>(mt() % 1000) + 1);
      }
      f.resize(std::max<std::size_t>(len, 1));
      f[0] = T(static_cast<long long>(mt() % 1000) + 1);
      auto g = A::fps_inv(f, n);
      assert(g.size() == n);
      assert(g == A::fps_detail::inv_generic(f, n));
      auto fg = trunc(naive_mul(trunc(f, n), g), n);
      for (std::size_t i = 0; i < n; i++) assert(fg[i] == (i == 0 ? T(1) : T()));
      // log：f[0] = 1
      auto f1 = f;
      f1[0] = T(1);
      auto lg = A::fps_log(f1, n);
      assert(lg.size() == n && lg == A::fps_detail::log_generic(f1, n));
      if (n) {  // f · D(log f) = D f（x^n を法として）
        auto lhs = trunc(naive_mul(trunc(f1, n), D(lg)), n), rhs = D(trunc(f1, n));
        assert(lhs == rhs && lg[0] == T());
      }
      // exp：f[0] = 0
      auto f0 = f;
      f0[0] = T();
      auto ex = A::fps_exp(f0, n);
      assert(ex.size() == n && ex == A::fps_detail::exp_generic(f0, n));
      if (n) {  // D(exp f) = (D f) exp f（x^n を法として）
        auto lhs = D(ex), rhs = trunc(naive_mul(D(trunc(f0, n)), ex), n);
        assert(lhs == rhs && ex[0] == T(1));
      }
    }
  }
}

// guide/fps-performance.md 手順 4：AVX2 版の内部変換（998244353 のみ）。オン・オフで結果が一致し、公開 ntt は変わらない
static void avx2_suite() {
  const bool has = A::ntt_use_avx2(true);
  std::printf("avx2 active: %d\n", has ? 1 : 0);
  for (std::size_t n : {1, 15, 16, 17, 40, 41, 64, 100, 127, 128, 129, 1000, 4096, 5000, 65536, 70000})
    for (std::size_t m : {41, 64, 333, 2048}) {
      auto a = rnd_vec<mint>(n), b = rnd_vec<mint>(m);
      A::ntt_use_avx2(true);
      auto c1 = A::convolution(a, b);
      A::ntt_use_avx2(false);
      auto c0 = A::convolution(a, b);
      assert(c1 == c0);
      if (n * m <= 2000000) assert(c0 == naive_mul(a, b));
    }
  // 公開 ntt の並び・往復はどちらの設定でも通常版（AVX2 の内部表現が漏れない）
  for (std::size_t L : {16, 32, 1024}) {
    auto v = rnd_vec<mint>(L);
    A::ntt_use_avx2(true);
    auto w1 = v;
    A::ntt(w1, false);
    A::ntt_use_avx2(false);
    auto w0 = v;
    A::ntt(w0, false);
    assert(w1 == w0);
    A::ntt(w0, true);
    assert(w0 == v);
  }
  // FPS の高速版もオン・オフで一致
  for (std::size_t n : {17, 100, 1000, 3000}) {
    auto f = rnd_vec<mint>(n);
    f[0] = 1;
    A::ntt_use_avx2(true);
    auto i1 = A::fps_inv(f, n), l1 = A::fps_log(f, n);
    f[0] = 0;
    auto e1 = A::fps_exp(f, n);
    A::ntt_use_avx2(false);
    auto e0 = A::fps_exp(f, n);
    f[0] = 1;
    auto i0 = A::fps_inv(f, n), l0 = A::fps_log(f, n);
    assert(i1 == i0 && l1 == l0 && e1 == e0);
  }
  // 他の法は AVX2 の対象外（設定によらず同じ経路）
  auto x = rnd_vec<A::modint469762049>(300), y = rnd_vec<A::modint469762049>(200);
  A::ntt_use_avx2(true);
  assert(A::convolution(x, y) == naive_mul(x, y));
  A::ntt_use_avx2(has);
}

// review-round2 MAT-02：modint の行列積（剰余をまとめて取る）と素朴な定義の一致。K を超える内側の長さ・最大値・0 を含む
template <typename T>
static void matmul_suite(std::uint64_t M) {
  for (int it = 0; it < 40; it++) {
    const std::size_t n = z(ri(0, 6)), k = z(ri(0, 60)), m = z(ri(0, 6));
    A::Matrix<T> a(n, k), b(k, m);
    const int mode = it % 3;  // 0: 乱数、1: 全要素 M − 1、2: 疎
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < k; j++) a[i][j] = mode == 1 ? T(static_cast<long long>(M - 1)) : (mode == 2 && mt() % 4) ? T(0) : T(static_cast<long long>(mt() % M));
    for (std::size_t i = 0; i < k; i++)
      for (std::size_t j = 0; j < m; j++) b[i][j] = mode == 1 ? T(static_cast<long long>(M - 1)) : T(static_cast<long long>(mt() % M));
    auto c = a * b;
    assert(c.rows() == n && c.cols() == m);
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < m; j++) {
        T want = 0;
        for (std::size_t t = 0; t < k; t++) want += a[i][t] * b[t][j];
        assert(c[i][j] == want);
      }
  }
}

// review-round3 指摘 1：modint 以外（double）では専用経路を実体化しない。小さい法の exp。長さの上限
static void fps_round3_suite() {
  auto near = [](const std::vector<double>& a, const std::vector<double>& b) {
    assert(a.size() == b.size());
    for (std::size_t i = 0; i < a.size(); i++) assert(std::abs(a[i] - b[i]) < 1e-9);
  };
  near(A::fps_inv<double>({1, 1}, 4), {1, -1, 1, -1});
  near(A::fps_log<double>({1, 1}, 4), {0, 1, -0.5, 1.0 / 3});
  near(A::fps_exp<double>({0, 1}, 4), {1, 1, 0.5, 1.0 / 6});
  {  // 長めの double：exp(log f) = f、f · inv f = 1
    std::vector<double> f(40);
    f[0] = 1;
    for (std::size_t i = 1; i < f.size(); i++) f[i] = static_cast<double>(ri(-3, 3)) / 8;
    auto l = A::fps_log(f, 40);
    near(A::fps_exp(l, 40), f);
    auto iv = A::fps_inv(f, 40);
    auto one = trunc(naive_mul(f, iv), 40);
    for (std::size_t i = 0; i < 40; i++) assert(std::abs(one[i] - (i == 0 ? 1.0 : 0.0)) < 1e-6);
  }
  {  // poly_divmod<double>（内部で double の逆数を使う）
    for (int t = 0; t < 20; t++) {
      std::vector<double> a(z(ri(0, 60))), b(z(ri(1, 30)));
      for (auto& x : a) x = ri(-5, 5);
      for (auto& x : b) x = ri(-1, 1);
      b.back() = ri(0, 1) ? 16 : -32;  // 先頭係数を大きくして商の係数の増大（数値誤差）を抑える
      auto [q, r] = A::poly_divmod(a, b);
      assert(r.size() < b.size());
      auto back = A::poly_add(A::poly_mul(q, b), r);
      back.resize(std::max(back.size(), a.size()));
      for (std::size_t i = 0; i < back.size(); i++) assert(std::abs(back[i] - (i < a.size() ? a[i] : 0.0)) < 1e-6);
    }
  }
  {  // 小さい法：出力に要る次数までの逆元だけを使う
    using S7 = A::StaticModInt<7>;
    auto e = A::fps_exp<S7>({0, 1}, 5);
    assert((e == std::vector<S7>{1, 1, 4, 6, 5}));
    for (std::size_t n = 0; n <= 7; n++) {  // exp(f) を逐次式 n g_n = Σ j f_j g_{n−j} と比べる
      std::vector<S7> f{0, 3, 2, 5, 1, 6, 4};
      auto g = A::fps_exp(f, n);
      assert(g.size() == n);
      for (std::size_t i = 1; i < n; i++) {
        S7 s = 0;
        for (std::size_t j = 1; j <= i && j < f.size(); j++) s += S7(static_cast<long long>(j)) * f[j] * g[i - j];
        assert(S7(static_cast<long long>(i)) * g[i] == s);
      }
    }
  }
  {  // 表現できない長さは速やかに停止する（子プロセスで SIZE_MAX を要求）
    for (int op = 0; op < 3; op++) {
      std::fflush(stdout);
      pid_t pid = fork();
      if (pid == 0) {
        alarm(5);
        std::vector<mint> f(12, mint(1));
        if (op == 1) f[0] = 1;
        if (op == 2) f[0] = 0;
        if (op == 0) (void)A::fps_inv(f, SIZE_MAX);
        if (op == 1) (void)A::fps_log(f, SIZE_MAX);
        if (op == 2) (void)A::fps_exp(f, SIZE_MAX);
        _exit(0);
      }
      int st = 0;
      waitpid(pid, &st, 0);
      assert(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT);
    }
    std::vector<double> fd(12, 1.0);
    std::fflush(stdout);
    pid_t pid = fork();
    if (pid == 0) {
      alarm(5);
      (void)A::fps_inv(fd, SIZE_MAX);
      _exit(0);
    }
    int st = 0;
    waitpid(pid, &st, 0);
    assert(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT);
  }
}

int main() {
  fps_round3_suite();
  matmul_suite<mint>(998244353);
  matmul_suite<M7>(1000000007);
  matmul_suite<A::StaticModInt<2>>(2);
  matmul_suite<A::StaticModInt<2147483647>>(2147483647);
  {
    using dm = A::modint;
    const long long saved = dm::mod();
    dm::set_mod(1);
    matmul_suite<dm>(1);
    dm::set_mod(2147483629);
    matmul_suite<dm>(2147483629);
    dm::set_mod(saved);
  }
  avx2_suite();
  ntt_suite();
  fps_fast_suite<mint>(false);
  fps_fast_suite<mint>(true);
  fps_fast_suite<A::modint469762049>(false);
  fps_fast_suite<M7>(false);  // NTT 非対応の法：汎用版（1..n は可逆）
  {
    // 疎な分岐の境界：定数項以外がちょうど 10 個なら疎、11 個なら通常（どちらも同じ結果）
    std::vector<std::pair<std::size_t, std::uint32_t>> terms;
    std::vector<mint> f(30);
    f[0] = 1;
    for (int i = 1; i <= 10; i++) f[z(i * 2)] = mint(i);
    assert(A::fps_detail::sparse_terms(f, 30, false, terms) && terms.size() == 10);
    f[25] = 7;
    assert(!A::fps_detail::sparse_terms(f, 30, false, terms));
    assert(A::fps_detail::sparse_terms(f, 25, false, terms));  // 先頭 n 項だけを見る
    // 定数項だけ、1 次式
    std::vector<mint> c{5};
    auto ic = A::fps_inv(c, 6);
    for (std::size_t i = 0; i < 6; i++) assert(ic[i] == (i ? mint(0) : mint(5).inv()));
    auto e1 = A::fps_exp(std::vector<mint>{0, 1}, 6);  // e^x
    A::Factorials<mint> fa(10);
    for (int i = 0; i < 6; i++) assert(e1[z(i)] == fa.inv_fact(i));
  }
  // CONV-01..05
  for (int t = 0; t < 30; t++) {
    std::size_t n = z(ri(0, 150)), m = z(ri(0, 150));
    auto a = rnd_vec<mint>(n), b = rnd_vec<mint>(m);
    assert(A::convolution(a, b) == naive_mul(a, b));
    std::vector<long long> x(n), y(m);
    for (auto& v : x) v = static_cast<long long>(mt() % 400000001) - 200000000;
    for (auto& v : y) v = static_cast<long long>(mt() % 400000001) - 200000000;
    assert(A::convolution_ll(x, y) == naive_mul(x, y));
    long long md = ri(1, 2000000000);
    auto cm = A::convolution_mod(x, y, md);
    auto nv = naive_mul(x, y);
    for (std::size_t i = 0; i < nv.size(); i++) {
      __int128 s = 0;
      for (std::size_t j = 0; j <= i; j++)
        if (j < n && i - j < m) s += static_cast<__int128>((x[j] % md + md) % md) * ((y[i - j] % md + md) % md);
      assert(cm[i] == static_cast<long long>(s % md));
    }
    std::vector<double> dx(n), dy(m);
    for (std::size_t i = 0; i < n; i++) dx[i] = static_cast<double>(ri(-100, 100));
    for (std::size_t i = 0; i < m; i++) dy[i] = static_cast<double>(ri(-100, 100));
    auto cd = A::convolution_double(dx, dy);
    auto nd = naive_mul(dx, dy);
    for (std::size_t i = 0; i < nd.size(); i++) assert(std::abs(cd[i] - nd[i]) < 1e-6);
    if (n > 0) {
      auto a2 = rnd_vec<mint>(n), b2 = rnd_vec<mint>(n);
      auto cy = A::cyclic_convolution(a2, b2);
      for (std::size_t k = 0; k < n; k++) {
        mint s = 0;
        for (std::size_t i = 0; i < n; i++) s += a2[i] * b2[(k + n - i) % n];
        assert(cy[k] == s);
      }
    }
  }
  {  // CONV-06
    for (int t = 0; t < 5; t++) {
      std::size_t n = z(ri(1, 300));
      auto a = rnd_vec<mint>(n), b = rnd_vec<mint>(n);
      auto c = naive_mul(a, b);
      A::OnlineConvolution<mint> oc;
      for (std::size_t i = 0; i < n; i++) assert(oc.push(a[i], b[i]) == c[i]);
    }
  }
  for (int t = 0; t < 20; t++) {  // CONV-07..12
    int k = ri(0, 6);
    std::size_t n = std::size_t(1) << k;
    std::vector<long long> a(n), b(n);
    for (auto& x : a) x = ri(-5, 5);
    for (auto& x : b) x = ri(-5, 5);
    std::vector<long long> o(n, 0), an(n, 0), xo(n, 0), sc(n, 0), zt(n, 0), sz(n, 0);
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < n; j++) {
        o[i | j] += a[i] * b[j], an[i & j] += a[i] * b[j], xo[i ^ j] += a[i] * b[j];
        if ((i & j) == 0) sc[i | j] += a[i] * b[j];
        if ((i & j) == i) zt[j] += a[i], sz[i] += a[j];
      }
    assert(A::or_convolution(a, b) == o && A::and_convolution(a, b) == an && A::xor_convolution(a, b) == xo);
    assert(A::subset_convolution(a, b) == sc);
    assert(A::subset_zeta(a) == zt && A::subset_mobius(zt) == a && A::superset_zeta(a) == sz && A::superset_mobius(sz) == a);
    std::vector<mint> ma(n), mb(n);
    for (std::size_t i = 0; i < n; i++) ma[i] = a[i], mb[i] = b[i];
    auto mx = A::xor_convolution(ma, mb);
    for (std::size_t i = 0; i < n; i++) assert(mx[i] == mint(xo[i]));
    int N = ri(0, 40);
    std::vector<long long> f(z(N) + 1), g(z(N) + 1), dz(z(N) + 1, 0), mz(z(N) + 1, 0), gc(z(N) + 1, 0), lc(z(N) + 1, 0);
    for (int i = 1; i <= N; i++) f[z(i)] = ri(-5, 5), g[z(i)] = ri(-5, 5);
    for (int i = 1; i <= N; i++)
      for (int j = 1; j <= N; j++) {
        if (j % i == 0) dz[z(j)] += f[z(i)], mz[z(i)] += f[z(j)];
        gc[z(std::gcd(i, j))] += f[z(i)] * g[z(j)];
        long long l = std::lcm(i, j);
        if (l <= N) lc[z(l)] += f[z(i)] * g[z(j)];
      }
    if (N >= 0) f[0] = 0;
    assert(A::divisor_zeta(f) == dz && A::divisor_mobius(dz) == f && A::multiple_zeta(f) == mz && A::multiple_mobius(mz) == f);
    assert(A::gcd_convolution(f, g) == gc && A::lcm_convolution(f, g) == lc);
  }
  // FPS
  for (int t = 0; t < 20; t++) {
    std::size_t n = z(ri(1, 100));
    auto f = rnd_vec<mint>(n);
    if (f[0] == mint(0)) f[0] = 1;
    auto inv = A::fps_inv(f, n);
    auto one = trunc(naive_mul(f, inv), n);
    for (std::size_t i = 0; i < n; i++) assert(one[i] == mint(i == 0 ? 1 : 0));
    auto g = f;
    g[0] = 1;
    auto lg = A::fps_log(g, n);
    auto ex = A::fps_exp(lg, n);
    assert(ex == trunc(g, n));
    // 微分: (log g)' g = g'
    auto lhs = trunc(naive_mul(A::fps_derivative(lg), g), n - 1), rhs = trunc(A::fps_derivative(g), n - 1);
    assert(lhs == rhs);
    std::uint64_t k = mt() % 5;
    auto h = f;
    std::size_t lead = z(ri(0, 3));
    h.insert(h.begin(), lead, mint(0));
    std::vector<mint> pw{1};
    for (std::uint64_t i = 0; i < k; i++) pw = trunc(naive_mul(pw, h), n);
    assert(A::fps_pow(h, k, n) == trunc(pw, n));
    assert(A::fps_pow(h, 1000000000000000000ULL, n) == std::vector<mint>(n, 0) || lead == 0);
    auto sq = naive_mul(f, f);
    auto rt = A::fps_sqrt(sq, n, f[0]);
    assert(rt == trunc(f, n));
    // 合成と合成逆元
    auto gg = rnd_vec<mint>(n);
    gg[0] = 0;
    auto comp = A::fps_compose(f, gg, n);
    std::vector<mint> naive_c(n, 0), p{1};
    for (std::size_t i = 0; i < f.size(); i++) {
      for (std::size_t j = 0; j < std::min(p.size(), n); j++) naive_c[j] += f[i] * p[j];
      p = trunc(naive_mul(p, gg), n);
    }
    assert(comp == naive_c);
    auto ff = rnd_vec<mint>(n + 1);
    ff[0] = 0;
    if (ff[1] == mint(0)) ff[1] = 1;
    auto ci = A::fps_compositional_inverse(ff, n);
    auto back = A::fps_compose(ff, ci, n);
    for (std::size_t i = 0; i < n; i++) assert(back[i] == mint(i == 1 ? 1 : 0));
    // 多項式除算
    auto a = rnd_vec<mint>(z(ri(0, 120))), b = rnd_vec<mint>(z(ri(1, 60)));
    if (b.back() == mint(0)) b.back() = 1;
    auto [q, r] = A::poly_divmod(a, b);
    assert(r.size() < b.size());
    assert(A::poly_add(A::poly_mul(q, b), r) == [&] { auto c = a; while (!c.empty() && c.back() == mint(0)) c.pop_back(); return c; }());
    // Taylor shift
    mint c = static_cast<long long>(mt() % 100);
    auto ts = A::taylor_shift(f, c);
    for (int e = 0; e < 5; e++) {
      mint x = static_cast<long long>(mt() % 100), v1 = 0, v2 = 0;
      for (std::size_t i = f.size(); i-- > 0;) v1 = v1 * (x + c) + f[i];
      for (std::size_t i = ts.size(); i-- > 0;) v2 = v2 * x + ts[i];
      assert(v1 == v2);
    }
    // 多点評価と補間
    std::vector<mint> xs;
    for (std::size_t i = 0; i < n; i++) xs.push_back(mint(static_cast<long long>(i * 7 + 3)));
    auto ys = A::multipoint_eval(f, xs);
    for (std::size_t i = 0; i < n; i++) {
      mint v = 0;
      for (std::size_t j = f.size(); j-- > 0;) v = v * xs[i] + f[j];
      assert(ys[i] == v);
    }
    auto ip = A::interpolate(xs, ys);
    auto ftr = f;
    while (!ftr.empty() && ftr.back() == mint(0)) ftr.pop_back();
    assert(ip == ftr);
    // 等間隔補間
    std::vector<mint> e0;
    for (std::size_t i = 0; i < n; i++) {
      mint v = 0;
      for (std::size_t j = f.size(); j-- > 0;) v = v * mint(static_cast<long long>(i)) + f[j];
      e0.push_back(v);
    }
    mint X = static_cast<long long>(mt() % 1000000), vx = 0;
    for (std::size_t j = f.size(); j-- > 0;) vx = vx * X + f[j];
    assert(A::lagrange_equally_spaced(e0, X) == vx);
    auto fd = A::finite_differences(e0);
    assert(fd.size() == n && fd[n - 1].size() == 1);
  }
  {  // 大きめの多点評価（高速剰余の経路）
    auto f = rnd_vec<mint>(500);
    std::vector<mint> xs = rnd_vec<mint>(400);
    auto ys = A::multipoint_eval(f, xs);
    for (std::size_t i = 0; i < 400; i += 37) {
      mint v = 0;
      for (std::size_t j = f.size(); j-- > 0;) v = v * xs[i] + f[j];
      assert(ys[i] == v);
    }
    // 任意 mod の積
    auto a7 = rnd_vec<M7>(200), b7 = rnd_vec<M7>(150);
    assert(A::poly_mul(a7, b7) == naive_mul(a7, b7));
    auto inv7 = A::fps_inv(a7, 200);
    auto one = trunc(naive_mul(a7, inv7), 200);
    for (std::size_t i = 0; i < 200; i++) assert(one[i] == M7(i == 0 ? 1 : 0));
  }
  for (int t = 0; t < 30; t++) {  // FPS-14..16
    std::size_t k = z(ri(1, 6));
    auto c = rnd_vec<mint>(k), a = rnd_vec<mint>(k);
    std::vector<mint> seq = a;
    for (std::size_t i = k; i < 60; i++) {
      mint v = 0;
      for (std::size_t j = 0; j < k; j++) v += c[j] * seq[i - 1 - j];
      seq.push_back(v);
    }
    for (std::uint64_t n = 0; n < 60; n++) assert(A::kitamasa(c, a, n) == seq[z(static_cast<long long>(n))]);
    // P / Q: Q = 1 - c0 x - …、P = (seq * Q) mod x^k
    std::vector<mint> Q{1};
    for (auto x : c) Q.push_back(-x);
    auto P = trunc(naive_mul(seq, Q), k);
    for (std::uint64_t n = 0; n < 60; n++) assert(A::bostan_mori(P, Q, n) == seq[z(static_cast<long long>(n))]);
    auto bm = A::berlekamp_massey(seq);
    assert(bm.size() <= k);
    for (std::size_t i = bm.size(); i < seq.size(); i++) {
      mint v = 0;
      for (std::size_t j = 0; j < bm.size(); j++) v += bm[j] * seq[i - 1 - j];
      assert(v == seq[i]);
    }
  }
  // MAT
  for (int t = 0; t < 60; t++) {
    std::size_t n = z(ri(1, 6)), m = z(ri(1, 6));
    A::Matrix<mint> a(n, m);
    for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < m; j++) a[i][j] = ri(0, 2) ? ri(0, 3) : 0;
    std::vector<mint> b(n);
    for (auto& x : b) x = ri(0, 3);
    auto sol = A::solve_linear(a, b);
    auto rk = A::matrix_rank(a);
    // 解の存在は拡大係数行列の階数と一致
    A::Matrix<mint> aug(n, m + 1);
    for (std::size_t i = 0; i < n; i++) { for (std::size_t j = 0; j < m; j++) aug[i][j] = a[i][j]; aug[i][m] = b[i]; }
    assert(sol.has_value() == (A::matrix_rank(aug) == rk));
    if (sol) {
      assert(a.mul_vec(sol->first) == b);
      assert(sol->second.size() == m - rk);
      for (auto& v : sol->second) assert(a.mul_vec(v) == std::vector<mint>(n, 0));
    }
    // 正方
    A::Matrix<mint> s(n, n);
    for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < n; j++) s[i][j] = ri(-3, 3);
    std::vector<std::size_t> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    mint det = 0;
    do {
      int inv = 0;
      for (std::size_t i = 0; i < n; i++) for (std::size_t j = i + 1; j < n; j++) inv += perm[i] > perm[j];
      mint p = inv % 2 ? -1 : 1;
      for (std::size_t i = 0; i < n; i++) p *= s[i][perm[i]];
      det += p;
    } while (std::next_permutation(perm.begin(), perm.end()));
    assert(A::determinant(s) == det);
    auto iv = A::inverse(s);
    assert(iv.has_value() == (det != mint(0)));
    if (iv) {
      auto e = s * *iv;
      for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < n; j++) assert(e[i][j] == mint(i == j ? 1 : 0));
    }
    auto cp = A::characteristic_polynomial(s);
    // Cayley-Hamilton: Σ cp[k] s^k = 0、また cp[0] = (-1)^n det
    A::Matrix<mint> acc(n, n), pw = A::Matrix<mint>::identity(n);
    for (std::size_t kk = 0; kk <= n; kk++) {
      for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < n; j++) acc[i][j] += cp[kk] * pw[i][j];
      pw = pw * s;
    }
    for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < n; j++) assert(acc[i][j] == mint(0));
    assert(cp[n] == mint(1) && cp[0] == (n % 2 ? -det : det));
    auto p3 = s.pow(3);
    assert(p3.a == (s * s * s).a);
    // 疎行列
    A::SparseMatrix<mint> sp(n, m);
    for (std::size_t i = 0; i < n; i++) for (std::size_t j = 0; j < m; j++) if (a[i][j] != mint(0)) sp.add(i, j, a[i][j]);
    auto v = rnd_vec<mint>(m);
    assert(sp.mul(v) == a.mul_vec(v));
    // GF(2)
    A::BitMatrix bm(n, m);
    std::vector<int> bb(n);
    for (std::size_t i = 0; i < n; i++) { for (std::size_t j = 0; j < m; j++) bm.set(i, j, ri(0, 1)); bb[i] = ri(0, 1); }
    auto gs = bm.solve(bb);
    std::vector<int> found;
    bool any = false;
    for (int mask = 0; mask < (1 << m); mask++) {
      bool ok = true;
      for (std::size_t i = 0; i < n; i++) {
        int s2 = 0;
        for (std::size_t j = 0; j < m; j++) s2 ^= (bm.get(i, j) && (mask >> j & 1));
        if (s2 != bb[i]) ok = false;
      }
      any |= ok;
    }
    assert(gs.has_value() == any);
    if (gs) {
      for (std::size_t i = 0; i < n; i++) {
        int s2 = 0;
        for (std::size_t j = 0; j < m; j++) s2 ^= bm.get(i, j) && gs->first[j];
        assert(s2 == bb[i]);
      }
      assert(gs->second.size() == m - bm.rank());
    }
  }
  {  // MAT-01 / 12 / 13
    A::FixedMatrix<long long, 2> fm;
    fm[0] = {1, 1}, fm[1] = {1, 0};
    assert(fm.pow(10)[0][1] == 55);
    A::FixedMatrix<long long, 3> m3;
    m3[0] = {2, 0, 1}, m3[1] = {1, 3, 2}, m3[2] = {1, 1, 1};
    assert(A::det3(m3) == 2 * (3 - 2) - 0 + 1 * (1 - 3) && A::det2(1, 2, 3, 4) == -2);
    std::vector<std::vector<long long>> g{{0, 3, std::numeric_limits<long long>::max()}, {std::numeric_limits<long long>::max(), 0, 1}, {1, std::numeric_limits<long long>::max(), 0}};
    auto g2 = A::min_plus_mul(g, g);
    assert(g2[0][2] == 4 && g2[1][0] == 2 && g2[2][1] == 4);
    auto tr = A::Affine2D<long long>::translate(1, 2).then(A::Affine2D<long long>::rotate90()).then(A::Affine2D<long long>::scale(2, 3));
    auto [x, y] = tr.apply(1, 0);  // (2,2) → (-2,2) → (-4,6)
    assert(x == -4 && y == 6);
    auto rt = A::Affine2D<double>::rotate(std::acos(-1.0) / 2);
    auto [rx, ry] = rt.apply(1, 0);
    assert(std::abs(rx) < 1e-12 && std::abs(ry - 1) < 1e-12);
  }
  for (int t = 0; t < 200; t++) {  // MAT-09
    A::XorBasis<10> xb;
    std::vector<unsigned long long> v;
    for (int i = 0; i < ri(0, 6); i++) v.push_back(mt() % 1024);
    for (auto x : v) xb.insert(x);
    std::vector<unsigned long long> span{0};
    for (auto x : v) {
      auto cur = span;
      for (auto s : cur) span.push_back(s ^ x);
    }
    std::sort(span.begin(), span.end());
    span.erase(std::unique(span.begin(), span.end()), span.end());
    assert(xb.count() == span.size());
    unsigned long long q = mt() % 1024;
    assert(xb.contains(q) == std::binary_search(span.begin(), span.end(), q));
    unsigned long long mx = 0, mn = ~0ULL;
    for (auto s : span) mx = std::max(mx, s ^ q), mn = std::min(mn, s ^ q);
    assert(xb.max_xor(q) == mx && xb.min_xor(q) == mn);
    for (std::size_t k = 0; k < span.size(); k++) assert(*xb.kth(k) == span[k]);
    assert(!xb.kth(span.size()).has_value());
  }
  {  // NUM
    assert(A::approx_equal(1.0, 1.0 + 1e-12) && !A::approx_equal(1.0, 1.1) && A::sign(-1e-12) == 0);
    std::vector<double> v(1000000, 0.1);
    assert(std::abs(A::kahan_sum(v) - 100000.0) < 1e-6);
    assert(std::abs(A::simpson([](double x) { return x * x * x; }, 0, 2, 2) - 4.0) < 1e-12);
    assert(std::abs(A::simpson([](double x) { return std::sin(x); }, 0, std::acos(-1.0), 100) - 2.0) < 1e-6);
    auto r = A::newton([](double x) { return x * x - 2; }, [](double x) { return 2 * x; }, 1.0);
    assert(r && std::abs(*r - std::sqrt(2.0)) < 1e-10);
    assert(!A::newton([](double x) { return x * x + 1; }, [](double) { return 0.0; }, 1.0));
    A::RunningStats st;
    for (double x : {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0}) st.add(x);
    assert(std::abs(st.mean() - 5) < 1e-12 && std::abs(st.variance() - 4) < 1e-12 && std::abs(st.sample_variance() - 32.0 / 7) < 1e-12);
    auto [sl, ic] = A::linear_regression({0, 1, 2}, {1, 3, 5});
    assert(std::abs(sl - 2) < 1e-12 && std::abs(ic - 1) < 1e-12);
    auto c = A::least_squares({{1, 0}, {1, 1}, {1, 2}, {1, 3}}, {1, 3, 5, 7.5});
    auto [s2, i2] = A::linear_regression({0, 1, 2, 3}, {1, 3, 5, 7.5});
    assert(std::abs(c[0] - i2) < 1e-9 && std::abs(c[1] - s2) < 1e-9);
    auto d = A::convolve_distribution({0.5, 0.5}, {0.25, 0.75});
    assert(std::abs(d[0] - 0.125) < 1e-12 && std::abs(d[1] - 0.5) < 1e-12 && std::abs(d[2] - 0.375) < 1e-12);
  }
  return 0;
}
