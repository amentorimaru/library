// INT-16〜24・INT-01・02・07〜09（math/euclid.hpp・euclid_bigint.hpp）。本体は euclid_suite.hpp
#undef NDEBUG
#include <cassert>
#include <climits>
#include <csignal>
#include <cstdio>
#include <sys/wait.h>
#include <unistd.h>

#include "euclid_suite.hpp"

// 型に収まらない結果や前提違反は assert で止まる（子プロセスで確かめる）
template <typename Fn>
static void expect_abort(Fn fn) {
  std::fflush(stdout);
  pid_t pid = fork();
  if (pid == 0) {
    alarm(5);
    if (!std::freopen("/dev/null", "w", stderr)) _exit(1);  // 想定どおりの assert の表示を抑える
    fn();
    _exit(0);
  }
  int st = 0;
  waitpid(pid, &st, 0);
  assert(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT);
}

int main() {
  euclid_suite::run_all();
  namespace E = amentorimaru::euclid;
  expect_abort([] { (void)E::lcm(LLONG_MIN, 3); });                // 3 · 2^63 は unsigned long long に収まらない
  expect_abort([] { (void)E::divmod(LLONG_MIN, -1); });            // 最小値 ÷ (−1)
  expect_abort([] { (void)E::floor_div(LLONG_MIN, -1); });
  expect_abort([] { (void)E::divmod(5, 0); });
  expect_abort([] { (void)E::inv_mod(3, 0); });                    // 法は正
  expect_abort([] { (void)E::pow_mod(3, -1, 7); });                // 指数は非負
  expect_abort([] { (void)E::count_congruent(LLONG_MIN, LLONG_MAX, 1, 2); });  // 個数 2^63 は long long に収まらない
  expect_abort([] { (void)E::crt({0, 0}, {LLONG_MAX, LLONG_MAX - 1}); });    // 周期が long long に収まらない
  expect_abort([] { (void)E::linear_diophantine(-3, 5, 1); });     // 正係数のみ
  expect_abort([] { (void)E::checked_lcm(4, 6, -1); });            // 上限は非負
  std::puts("euclid ok");
  return 0;
}
