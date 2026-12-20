// interval_set ユニットテスト.
// 1 点ごとに値を持つ素朴な配列を正解とし, ランダムな操作列で区間の列・全クエリ・add / del の対応を検証する.
// 乱数では見えない点 (add / del の呼び出し回数, 座標が型の端の値, update の引数の形, 値の型が違う合成) は個別に確かめる.
// compile: g++ -std=c++23 -O2 -I<repo>/cpp_library unit_test.cpp
//   -D_GLIBCXX_DEBUG -fsanitize=address,undefined を付けると, 消した区間への参照を使っていないことまで検査できる.
// run: ./unit_test [seed]   (seed 省略時は既定値)
#include "lion/interval_set.hpp"
#include <bits/stdc++.h>
using namespace std;
using namespace lion;

int Fc = 0;
auto fail = [](char const* m) { cerr << "FAIL: " << m << "\n"; ++Fc; };
auto check = [](bool ok, char const* m) { if(!ok) fail(m); };

// ===== 正解側: 素朴な配列 =====
// 座標は 0..M, 値は 0..K-1 の番号で持ち, 型 T / V の実際の値には coord / val で直す.
constexpr int M = 24, K = 4;
using Model = array<int, M>; // a[i]: [i, i+1) の値の番号. 区間外は -1.

// ドキュメントが座標に要求する 4 つの比較演算子だけを持つ型.
struct Pt {
  int x;
  bool operator<(Pt const& o) const { return x < o.x; }
  bool operator<=(Pt const& o) const { return x <= o.x; }
  bool operator>=(Pt const& o) const { return x >= o.x; }
  bool operator==(Pt const& o) const { return x == o.x; }
};

// i について単調増加. 数値型では負の座標も使い, string はヒープに載る長さにする.
template<class T>
T coord(int i) {
  if constexpr(is_integral_v<T>) return i - 5;
  else if constexpr(is_floating_point_v<T>) return i * T(0.5) - 2;
  else if constexpr(is_same_v<T, string>) return string(30, 'x') + char('a' + i);
  else if constexpr(is_same_v<T, pair<int, int>>) return {i / 3, i % 3};
  else return T{i};
}
// x ごとに異なる値. 番号 0 は V{} にする.
template<class V>
V val(int x) {
  if constexpr(is_same_v<V, string>) return string(20 * x, 'a');
  else if constexpr(is_same_v<V, vector<int>>) return vector<int>(x, 7);
  else if constexpr(is_same_v<V, optional<int>>) return x ? optional(x) : nullopt;
  else return x;
}
template<class V, int x>
V const_val() { return val<V>(x); }
// val の逆.
template<class V>
int val_id(V const& v) {
  for(int x = 0; x < K; ++x)
    if(val<V>(x) == v) return x;
  fail("unknown value");
  return 0;
}

// interval_set が持つべき区間の列 {l, r, 値の番号}. 同じ値が続く極大な範囲を左から並べる.
vector<array<int, 3>> segs(Model const& a) {
  vector<array<int, 3>> res;
  for(int l = 0, r = 1; l < M; l = r++) {
    while(r < M && a[r] == a[l]) ++r;
    if(a[l] >= 0) res.push_back({l, r, a[l]});
  }
  return res;
}

// add されてまだ del されていない区間. 生きている全 interval_set の区間を合わせたものと常に一致するはず.
template<class T, class V>
multiset<tuple<T, T, V>> live;
template<class T, class V>
void on_add(T const& l, T const& r, V const& v) { live<T, V>.emplace(l, r, v); }
template<class T, class V>
void on_del(T const& l, T const& r, V const& v) {
  auto it = live<T, V>.find(tuple(l, r, v));
  if(it == live<T, V>.end()) fail("del without add");
  else live<T, V>.erase(it);
}

template<class T, class V>
bool nodes_eq(auto const& s, Model const& a) {
  auto g = segs(a);
  if(s.size() != g.size()) return false;
  auto it = s.begin();
  for(auto [l, r, x]: g) {
    if(!(it->l == coord<T>(l) && it->r == coord<T>(r) && it->v == val<V>(x))) return false;
    ++it;
  }
  return true;
}

// ランダムな点 p, q で全クエリを照合する. 区間の列は照合済みであること.
template<class T, class V, int e>
void check_queries(auto const& s, Model const& a, mt19937& rng) {
  auto g = segs(a);
  int n = g.size(), p = rng() % (M + 1), q = rng() % (M + 1);
  auto find = [&](int x) -> int { // x を含む区間の番号. なければ n (= end() の位置).
    return ranges::find_if(g, [&](auto const& y) { return y[0] <= x && x < y[1]; }) - g.begin();
  };
  int ip = find(p), iq = find(q);
  int lb = ranges::find_if(g, [&](auto const& y) { return p < y[1]; }) - g.begin();
  int mex = p;
  while(mex < M && a[mex] >= 0) ++mex;
  T tp = coord<T>(p), tq = coord<T>(q);
  check(s.get(tp) == next(s.begin(), ip) && s.not_end(s.get(tp)) == (ip < n), "get");
  check(s.lower_bound(tp) == next(s.begin(), lb), "lower_bound");
  check(s.covered(tp) == (ip < n), "covered(p)");
  if(p <= q) check(s.covered(tp, tq) == (p == q || (ip < n && q <= g[ip][1])), "covered(l, r)");
  check(s.same(tp, tq) == (ip < n && ip == iq), "same");
  check(s.get_mex(tp) == coord<T>(mex), "get_mex");
  V const& v = s[tp];
  check(v == val<V>(ip < n ? g[ip][2] : e), "operator[]");
  check(&v == (ip < n ? &next(s.begin(), ip)->v : &s.e) && &v == &s.get_val(tp), "get_val returns a reference");
}

// 複数の interval_set に更新・構築・コピー・ムーブ・破棄をランダムに行い, 1 操作ごとに全体を照合する.
template<class T, class V, int e>
void random_test(mt19937& rng) {
  using S = interval_set<T, V, on_add<T, V>, on_del<T, V>, const_val<V, e>>;
  struct inst {
    S s;
    Model a;
  };
  Model none;
  none.fill(-1);
  int const fc0 = Fc; // 一度食い違うと以降の照合に意味がないので, この型のテストはそこで打ち切る.
  for(int iter = 0; iter < 1000 && Fc == fc0; ++iter) {
    vector<inst> v;
    v.reserve(5);
    v.push_back({S(), none});
    int len = 1 + rng() % M; // この回の操作で使う区間の長さの上限.
    for(int ops = 1 + rng() % 40; ops > 0 && Fc == fc0; --ops) {
      int i = rng() % v.size(), j = rng() % v.size(), t = rng() % 20;
      int l = rng() % (M + 1), r = min<int>(M, l + rng() % (len + 1)), x = rng() % K;
      if(rng() % 30 == 0) swap(l, r); // l > r なら何も起きないはず.
      auto& [s, a] = v[i];
      auto paint = [&](int from, int to, int c) { for(int k = from; k < to; ++k) a[k] = c; };
      if(t < 6) s.update(coord<T>(l), coord<T>(r), val<V>(x)), paint(l, r, x);
      else if(t < 7) s.update(coord<T>(l), coord<T>(r)), paint(l, r, e); // 値を省略.
      else if(t < 10) s.erase(coord<T>(l), coord<T>(r)), paint(l, r, -1);
      else if(t < 13) { // 集合内の区間への参照をそのまま引数に渡す.
        auto g = segs(a);
        if(g.empty()) continue;
        int p = rng() % g.size(), q = rng() % g.size(), c = rng() % g.size();
        if(p > q) swap(p, q);
        auto ip = next(s.begin(), p), iq = next(s.begin(), q), ic = next(s.begin(), c);
        if(t < 12) s.update(ip->l, iq->r, ic->v), paint(g[p][0], g[q][1], g[c][2]);
        else s.erase(ip->l, iq->r), paint(g[p][0], g[q][1], -1);
      } else if(t == 13) { // コピー代入 (i == j なら自己代入).
        v[j].s = s, v[j].a = a;
      } else if(t == 14) { // ムーブ代入. 移動元は空になる (i == j なら元のまま).
        Model b = a;
        v[j].s = move(s), a = none, v[j].a = b;
      } else if(t == 15) swap(v[i], v[j]);
      else if(t == 16) {
        if(v.size() > 1) v.erase(v.begin() + j);
      } else if(v.size() == 5) continue; // 以下は interval_set を 1 つ増やす操作.
      else if(t == 17) v.push_back({S(s), a});
      else if(t == 18) { // 2 つの合成. op は値の番号の表で決める.
        int tb[K][K];
        for(auto& row: tb)
          for(int& y: row) y = rng() % K;
        bool unpush_e = rng() % 2;
        Model b = none;
        for(int k = 0; k < M; ++k) {
          int y = a[k], z = v[j].a[k];
          if(y < 0 && z < 0) continue;
          int w = tb[y < 0 ? e : y][z < 0 ? e : z]; // 区間外の側は e.
          if(!unpush_e || w != e) b[k] = w;
        }
        v.push_back({S(s, v[j].s, [&](V const& y, V const& z) { return val<V>(tb[val_id(y)][val_id(z)]); }, unpush_e), b});
      } else if constexpr(is_convertible_v<int, T>) { // vector から構築. 点 0, 1, ... の値が w[0], w[1], ... になる.
        static_assert(is_convertible_v<T, int>, "現状このテストでは T->int の変換を要求する(ライブラリ側の制約ではない)");
        int n = rng() % (int(coord<T>(M)) + 1);
        vector<V> w(n);
        for(V& y: w) y = val<V>(rng() % 2 ? 1 : rng() % K); // 同じ値が続きやすくする.
        Model b = none;
        for(int k = 0; k < M; ++k)
          if(T c = coord<T>(k); 0 <= c && c < n) b[k] = val_id(w[int(c)]);
        v.push_back({S(w), b});
      }

      multiset<tuple<T, T, V>> all;
      for(auto& [s2, a2]: v) {
        check(nodes_eq<T, V>(s2, a2), "nodes");
        for(auto& [nl, nr, nv]: s2) all.emplace(nl, nr, nv);
      }
      check(live<T, V> == all, "add / del balance");
      for(int c = 0; c < 4 && Fc == fc0; ++c) {
        auto& [s2, a2] = v[rng() % v.size()];
        check_queries<T, V, e>(s2, a2, rng);
      }
    }
    v.clear();
    check(live<T, V>.empty(), "del on destruction");
  }
  if(Fc != fc0) cerr << "  in " << __PRETTY_FUNCTION__ << "\n";
}

// add / del の呼び出し回数. random_test は差し引きしか見ないので, 余計な del と add の組はここで検出する.
int n_add = 0, n_del = 0;
void callback_count_test() {
  using S = interval_set<int, int, [](int, int, int) { ++n_add; }, [](int, int, int) { ++n_del; }>;
  // 前回の確認から add が a 回, del が d 回呼ばれたこと.
  auto called = [](int a, int d, char const* m) { check(n_add == a && n_del == d, m), n_add = n_del = 0; };
  {
    S s(vector<int>{1, 1, 2, 2, 1}); // [0,2):1 [2,4):2 [4,5):1
    called(3, 0, "count: vector constructor");
    s.update(2, 4, 2), s.update(0, 1, 1), s.erase(5, 9), s.erase(-3, 0);
    called(0, 0, "count: no change");
    s.update(5, 6, 3); // 接しているだけの [4,5):1 は変わらない.
    called(1, 0, "count: update next to another value");
    s.update(1, 3, 3); // [0,1):1 [1,3):3 [3,4):2 [4,5):1 [5,6):3
    called(3, 2, "count: update");
    s.erase(1, 3);
    called(0, 1, "count: erase");
    S a(s);
    called(4, 0, "count: copy");
    S b(move(a));
    called(0, 0, "count: move");
    check(a.size() == 0 && b.size() == 4, "moved-from set is empty");
    b.erase(3, 9); // b: [0,1):1
    called(0, 3, "count: erase");
    b = s;
    called(4, 1, "count: copy assignment");
    a.update(0, 9);
    called(1, 0, "count: update on a moved-from set");
    b = move(a);
    called(0, 4, "count: move assignment");
  } // s に 4 個, a に 0 個, b に 1 個残っている.
  called(0, 5, "count: destruction");
}

string str(auto const& s) {
  ostringstream o;
  o << s;
  return o.str();
}

// 座標が型の端の値になる場合.
void extreme_test() {
  constexpr int lo = INT_MIN, hi = INT_MAX;
  interval_set<int> s;
  s.erase(lo, hi);
  check(s.size() == 0 && !s.not_end(s.lower_bound(lo)) && s.get_mex() == 0, "extreme: empty");
  s.update(lo, hi, 1);
  check(s.covered(lo, hi) && s.same(lo, hi - 1) && !s.covered(hi) && s.get_mex(lo) == hi, "extreme: whole range");
  s.update(lo, lo + 1, 2), s.update(hi - 1, hi, 2);
  check(s.size() == 3 && s[lo] == 2 && s[lo + 1] == 1 && s[hi - 2] == 1 && s[hi - 1] == 2, "extreme: both ends");
  interval_set<int> t(s, s, minus<int>{});
  check(t.size() == 1 && t.covered(lo, hi) && t[lo] == 0, "extreme: merge");
  s.erase(lo + 1, hi);
  check(s.size() == 1 && s.covered(lo, lo + 1) && !s.covered(lo + 1), "extreme: erase");
}

// update(l, r, args...) と波括弧の初期化子.
void update_args_test() {
  interval_set<int, string> s;
  s.update(0, 3, 3, 'a');            // string(3, 'a')
  s.update(3, 5, string_view("bc")); // string への変換が explicit な型.
  check(str(s) == "([0, 3): aaa)([3, 5): bc)", "update(l, r, args...)");
  interval_set<int, pair<int, int>> p;
  p.update(0, 5, {1, 2}), p.update(5, 8, 3, 4);
  check(p.size() == 2 && p[4] == pair(1, 2) && p[5] == pair(3, 4), "update with a braced initializer");
}

// 値の型も e も異なる 2 つの合成.
void merge_types_test() {
  interval_set<int, char, noop, noop, [] { return '-'; }> a(vector<char>{'a', 'a', 'b'}); // [0,2):a [2,3):b
  interval_set<int> b;
  b.update(1, 5, 7);
  interval_set<int, string> c(a, b, [](char x, int y) { return x + to_string(y); });
  check(str(c) == "([0, 1): a0)([1, 2): a7)([2, 3): b7)([3, 5): -7)", "merge sets of different types");
}

int main(int argc, char** argv) {
  unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 0u;
  cerr << "seed=" << seed << "\n";
  mt19937 rng(seed);
  random_test<int, int, 0>(rng);
  random_test<Pt, int, 2>(rng);
  random_test<long double, vector<int>, 1>(rng);
  random_test<string, optional<int>, 0>(rng);
  random_test<pair<int, int>, string, 3>(rng);
  callback_count_test();
  extreme_test();
  update_args_test();
  merge_types_test();
  cerr << (Fc ? to_string(Fc) + " FAILURES\n" : "ALL OK\n");
  return Fc ? 1 : 0;
}
