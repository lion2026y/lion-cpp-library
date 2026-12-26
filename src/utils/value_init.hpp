#pragma once

namespace lion {
// 値初期化した T (= T{}) を返す関数.
template<class T>
constexpr T value_init() { return T{}; }
} // namespace lion
