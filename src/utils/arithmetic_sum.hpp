#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace lion {
// 連続する整数の和. 偶数のほうの因数を先に 2 で割ってから掛け, (l+r-1)(r-l) のような積を作らないので,
// 結果が戻り値の型に収まれば基本的にはオーバーフローしない.
// 引数は符号付きの共通の型 Z (ふつうは long long. int や size_t を渡しても long long) に変換して計算する.
// 戻り値の型 R を省略すると Z で返す. R に modint や __int128 を指定すると, 2 で割った後の因数を R に変換してから掛ける.

// l + (l+1) + ... + (r-1) = (l+r-1)(r-l)/2. r < l なら -(r + (r+1) + ... + (l-1)).
template<class R = void, integral I, integral J>
constexpr auto range_sum(I l, J r) {
  using Z = make_signed_t<common_type_t<I, J, long long>>;
  using Res = conditional_t<is_void_v<R>, Z, R>;
  Z a = Z(l) + Z(r) - 1, b = Z(r) - Z(l);
  // a + b = 2r - 1 は奇数なので, ちょうど一方が偶数. それを b に寄せる (分岐なしにコンパイルされ, 偶奇が不規則でも速い).
  if(b % 2) swap(a, b);
  return Res(a) * Res(b / 2);
}
// 1 + 2 + ... + x = x(x+1)/2.
template<class R = void, integral I>
constexpr auto tri(I x) { return range_sum<R>(1, x + 1LL); } // int の x + 1 が溢れないよう 1LL を足す.
// 0 + 1 + ... + (x-1) = x(x-1)/2 (x 個から 2 個選ぶ組合せの数).
template<class R = void, integral I>
constexpr auto nc2(I x) { return range_sum<R>(0, x); }
} // namespace lion
