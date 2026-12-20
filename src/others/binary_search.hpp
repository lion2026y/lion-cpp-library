#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace lion {
// f が ok 側で true, ng 側で false となる単調な述語のとき, f(x) = true となる x のうち最も ng に近いものを返す.
// ok < ng でも ok > ng でもよく, |ok - ng| <= 1 なら ok を返す. f(ok), f(ng) は呼ばない.
// F&& で受けると const 左辺値を渡したときに同名の std::binary_search が選ばれるため, F const& で受け,
// 制約付きのこちらを優先させる (mutable ラムダは不可). この優先はテンプレートパラメータが std 側と同じ <I, F> の
// 順のときだけ働く (<F, I> にすると呼び出しが曖昧になる).
template<integral I, class F>
  requires predicate<F const&, I>
constexpr I binary_search(I ok, I ng, F const& f) {
  // 幅 d = |ok - ng| を f の結果によらず毎回 d - d/2 に縮め, f(ok ± d/2) が true なら ok をそこへ進める.
  // ok ± d は常に false 側に残るので正しく, f の結果で変わるのが ok だけなので分岐なし (cmov) になる.
  // 幅と移動量は符号なしで計算するので, 型の最小値・最大値や unsigned でもオーバーフローしない.
  using U = make_unsigned_t<I>;
  bool up = ok < ng;
  for(U d = up ? U(ng) - U(ok) : U(ok) - U(ng), h; d > 1; d -= h) {
    h = d / 2;
    I x = I(up ? U(ok) + h : U(ok) - h);
#if __has_builtin(__builtin_unpredictable)
    // clang は放っておくと cmov を分岐に戻すため, 予測不能と伝える (この組み込み関数は定数評価では使えない).
    if !consteval {
      ok = __builtin_unpredictable(bool(f(x))) ? x : ok;
      continue;
    }
#endif
    ok = f(x) ? x : ok;
  }
  return ok;
}
} // namespace lion
