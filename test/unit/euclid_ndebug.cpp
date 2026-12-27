// INT-16〜24：NDEBUG（assert 無効）でも、表せる答えは assert 有効時と同じになること
#define NDEBUG
#include <cstdio>

#include "euclid_suite.hpp"

int main() {
  euclid_suite::run_all();
  std::puts("euclid (NDEBUG) ok");
  return 0;
}
