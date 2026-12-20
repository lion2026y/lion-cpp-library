# binary_search

[Source](../src/others/binary_search.hpp)

## 概要

整数の範囲で、単調な述語 $f$ の境界を求める二分探索。$f$ が `ok` 側で `true`、`ng` 側で `false` になるとき、`f(x)` が `true` となる $x$ のうち最も `ng` に近いものを返す。`ok < ng` なら条件を満たす最大値、`ok > ng` なら最小値が求まる。

「条件を満たす最大（最小）の $x$」を求める答えの二分探索や、ソート済み配列での境界探しに使う。

**注意点**

- `f(ok)`, `f(ng)` は呼ばれず、`f` には `ok` と `ng` の間（両端を除く）の値しか渡らない。そのため `ok`, `ng` には `-1` や `n` のような範囲外の番兵を置ける。
  - unsigned 型では `-1` が最大値になり、`ok` と `ng` の大小が逆転して探索の向きが変わる。たとえば `binary_search<size_t>(-1, v.size(), f)` は下向きの探索になり、`f` に $2^{63}$ 付近の値が渡る。番兵に `-1` を使うときは `I` を符号付きにする。
- 幅 $|\mathrm{ok} - \mathrm{ng}|$ と移動量は符号なし整数で計算する。`ok + ng` があふれるような大きな値や、型の最小値・最大値を渡してもオーバーフローしない。unsigned 型でも両方向に使える。
- `f` の結果で変わるのは `ok` だけなので、更新は分岐なし（cmov）になる。配列参照のような安い述語をランダムな値で引いても、分岐予測ミスで遅くならない（clang では `__builtin_unpredictable` で cmov を保つ）。
- `ok` と `ng` は同じ型にする。`long long n` に対して `binary_search(0, n, f)` と書くと型が合わずコンパイルエラーになるので、`binary_search(0LL, n, f)` や `binary_search<long long>(-1, v.size(), f)` のようにそろえる。
- `std::binary_search` と同名なので、`using namespace std;` と `using namespace lion;` を両方書くと、修飾なしの呼び出しでは両方が候補になる。述語を `F const&` で受け、制約付きのこちらが優先されるようにしてある。ラムダ（一時オブジェクト・左辺値・const 左辺値）、関数、関数ポインタ、`std::function` のどれを渡してもこちらが呼ばれ、イテレータを渡す `binary_search(v.begin(), v.end(), x)` は従来どおり `std::binary_search` になる。
  - `f` は const のまま呼ぶので、`mutable` ラムダは渡せない（`[&]` でキャプチャした外側の変数を書き換えるのはよい）。
  - この優先は、テンプレートパラメータが `std::binary_search` と同じ `<I, F>` の順のときだけ働く。`<F, I>` にすると呼び出しが曖昧になる（仮引数の型をテンプレートパラメータの番号で書くと、`std::binary_search` の `(#1, #1, #2 const&)` に対しこちらは `(#2, #2, #1 const&)` となり、位置ごとの型が一致しないので制約の強さで比較されない）。
- `I = bool` と、GNU 拡張なしの `-std=c++23` での `__int128` はコンパイルエラーになる（`-std=gnu++23` なら `__int128` も使える）。

## テンプレートパラメータ

| パラメータ | デフォルト | 説明 |
|---|---|---|
| `I` | — | 探索する整数の型。`ok`, `ng` から推論される。`integral` を満たすこと（`bool` は不可） |
| `F` | — | 述語の型。`F const&` を `I` の値で呼び出せて、結果を `bool` として扱えること（`predicate<F const&, I>`） |

## 関数

### binary_search

```cpp
I binary_search(I ok, I ng, F const& f)
```

`f(x)` が `true` となる $x$ のうち最も `ng` に近いものを返す。$|\mathrm{ok} - \mathrm{ng}| \leq 1$ なら `f` を呼ばずに `ok` を返す。

**制約**

- `ok` と `ng` の間で `f` が単調であること。すなわちある境界があり、それより `ok` 側では `true`、`ng` 側では `false` を返す（`f(ok) = true`, `f(ng) = false` とみなす。両端で実際に呼ばれることはない）

**計算量**

- `f` の呼び出しはちょうど $\lceil \log_2 |\mathrm{ok} - \mathrm{ng}| \rceil$ 回（`ok == ng` なら 0 回）

**使用例**

```cpp
// x * x <= 50 を満たす最大の x（ok < ng）
long long a = binary_search(0LL, 100LL, [](long long x) { return x * x <= 50; }); // 7
// x * x >= 50 を満たす最小の x（ok > ng）
long long b = binary_search(100LL, 0LL, [](long long x) { return x * x >= 50; }); // 8
```

```cpp
// 答えの二分探索: 機械 i が a[i] 秒ごとに 1 個作るとき, 合計 k 個作れる最短時間
vector<long long> a = {2, 3, 7};
long long k = 10;
long long ans = binary_search(1LL << 60, 0LL, [&](long long t) {
  long long s = 0;
  for(long long x: a)
    if((s += t / x) >= k) return true; // k 個に達したら打ち切る（s のオーバーフロー防止）
  return false;
}); // 12
```

```cpp
// ソート済み配列で v[i] >= 6 となる最小の添字（なければ n）. 番兵の n, -1 で f が呼ばれることはない
vector<int> v = {1, 3, 5, 7, 9};
int n = v.size();
int i = binary_search(n, -1, [&](int k) { return v[k] >= 6; }); // 3
// ok と ng の型が違うときは I を明示する（-1 は int, v.size() は size_t）. 番兵 -1 を使うので I は符号付きにする.
long long j = binary_search<long long>(-1, v.size(), [&](long long k) { return v[k] < 6; }); // 2
```
