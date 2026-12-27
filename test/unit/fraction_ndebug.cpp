// INT-13 Fraction：NDEBUG（assert 無効）でも、表せる答えは assert 有効時と同じになること
#define NDEBUG
#include <cstdio>

#include "fraction_extremes.hpp"

int main() {
  fraction_extremes::run_all();
  std::puts("fraction (NDEBUG) ok");
  return 0;
}
