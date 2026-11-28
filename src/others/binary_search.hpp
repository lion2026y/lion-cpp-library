#pragma once
#include <bits/stdc++.h>
using namespace std;

// f が ok 側で true, ng 側で false となる単調な述語のとき, f(x) = true となる x のうち最も ng に近いものを返す.
// ok < ng でも ok > ng でもよく, |ok - ng| <= 1 なら ok を返す. f(ok), f(ng) は呼ばない.
// F&& で受けると const 左辺値を渡したときに同名の std::binary_search が選ばれるため, F const& で受け,
// 制約付きのこちらを優先させる (mutable ラムダは不可). この優先はテンプレートパラメータが std 側と同じ <I, F> の
// 順のときだけ働く (<F, I> にすると呼び出しが曖昧になる).
template<integral I, class F>
  requires predicate<F const&, I>
constexpr I binary_search(I ok, I ng, F const& f) {
  // midpoint は ok 側に丸め, オーバーフローしない. |ok - ng| <= 1 になると ok と一致して止まる.
  for(I x; (x = midpoint(ok, ng)) != ok;) (f(x) ? ok : ng) = x;
  return ok;
}
