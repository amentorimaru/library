#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/base/types.hpp

// 型引数の既定
//
// - 推論材料のない整数の値・重み・集計値・キーは long long を既定にする（default_value_t）。
// - default_sum_t<U>  U の列を集計するときの既定の集計型。組み込み整数は 64 bit に広げる
//   （符号付きと 32 bit 以下の符号なしは long long、64 bit の符号なしは unsigned long long、__int128 系はそのまま）。
//   整数以外（double、modint など）は U のまま。例 PrefixSum(vector<int>) は PrefixSum<long long>
// - default_coord_t<Ts...>  集成体（Point2 など）を初期値から推論するときの型。共通型に default_sum_t を適用
//   （整数だけなら long long、double を含めば double、float だけなら float、long double を含めば long double）

#include <type_traits>

namespace amentorimaru {

/// 型を省略したときの値の型（long long）
using default_value_t = long long;

namespace types_detail {
template <typename U, bool = std::is_integral_v<U>>
struct default_sum {
  using type = U;
};
template <typename U>
struct default_sum<U, true> {
  using type = std::conditional_t<(sizeof(U) > 8), U,
                                  std::conditional_t<(std::is_unsigned_v<U> && sizeof(U) == 8 && !std::is_same_v<U, bool>), unsigned long long, long long>>;
};
}  // namespace types_detail

/// U の列を集計するときの既定の型（整数は 64 bit に広げる、それ以外は U のまま）
template <typename U>
using default_sum_t = typename types_detail::default_sum<std::remove_cv_t<U>>::type;

/// 座標などの集成体を初期値から推論するときの型（共通型に default_sum_t をかける）
template <typename... Ts>
using default_coord_t = default_sum_t<std::common_type_t<Ts...>>;

}  // namespace amentorimaru

// END cpp/include/base/types.hpp
