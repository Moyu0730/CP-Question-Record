#include "prelude.h"
#include "../src/0-basic/fastio.cpp"
#include "../src/1-ds/sparse.cpp"
#include "../src/1-ds/treap.cpp"
#include "../src/1-ds/lichao.cpp"
#include "../src/1-ds/linecont.cpp"
#include "../src/1-ds/mo.cpp"
#include "../src/4-tree/lca.cpp"
#include "../src/1-ds/motree.cpp"
#include "../src/1-ds/wavelet.cpp"
mt19937_64 rng(6);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
TREAP tr; int arr[5005];
int sum_of( int t ){ return tr.sum[t]; }
void inorder( int t, vector<int> &out ){
  if( !t ) return;
  tr.push(t); inorder(tr.ls[t], out); out.pb(tr.val[t]); inorder(tr.rs[t], out);
}
signed main(){
  // fast io round trip
  { FILE *f = fopen("fastio.tmp", "w"); fprintf(f, "3\n-12 x 45  0\n"); fclose(f);
    freopen("fastio.tmp", "r", stdin);
    assert(rd() == 3 && rd() == -12 && rd() == 45 && rd() == 0);
    wt(-7, ' '); wt(0); assert(string(obuf, opos) == "-7 0\n"); opos = 0; }
  // sparse table
  for( int t = 0 ; t < 50 ; ++t ){
    int n = rnd(1, 100);
    for( int i = 1 ; i <= n ; ++i ) arr[i] = rnd(-50, 50);
    SPARSE<int> sp; sp.init(n, arr);
    for( int q = 0 ; q < 200 ; ++q ){
      int l = rnd(1, n), r = rnd(l, n);
      assert(sp.query(l, r) == *min_element(arr + l, arr + r + 1));
    }
  }
  // implicit treap : insert, reverse, range sum
  for( int t = 0 ; t < 30 ; ++t ){
    tr.init(); int rt = 0; vector<int> v;
    for( int q = 0 ; q < 400 ; ++q ){
      int op = rnd(0, 2);
      if( op == 0 || v.empty() ){
        int p = rnd(1, v.sz + 1), x = rnd(-100, 100), a, b;
        tr.split(rt, p - 1, a, b);
        rt = tr.merge(tr.merge(a, tr.new_node(x)), b);
        v.insert(v.begin() + p - 1, x);
      }else{
        int l = rnd(1, v.sz), r = rnd(l, v.sz), a, b, c;
        tr.split(rt, r, a, c); tr.split(a, l - 1, a, b);
        if( op == 1 ){ tr.rev[b] ^= 1; reverse(v.begin() + l - 1, v.begin() + r); }
        else assert(sum_of(b) == accumulate(v.begin() + l - 1, v.begin() + r, 0LL));
        rt = tr.merge(tr.merge(a, b), c);
      }
    }
    vector<int> out; inorder(rt, out); assert(out == v);
  }
  // li chao / line container vs brute
  for( int t = 0 ; t < 50 ; ++t ){
    LICHAO lc; lc.init(-1000, 1000); LINECONT ct;
    vector<pii> ls;
    for( int q = 0 ; q < 200 ; ++q ){
      if( ls.empty() || rnd(0, 1) ){
        int k = rnd(-1e6, 1e6), m = rnd(-1e12, 1e12);
        lc.insert({k, m}); ct.add(k, m); ls.pb({k, m});
      }else{
        int x = rnd(-1000, 1000), best = -LLINF;
        for( auto [k, m] : ls ) best = max(best, k * x + m);
        assert(lc.query(x) == best && ct.query(x) == best);
      }
    }
  }
  // mo : distinct values
  for( int t = 0 ; t < 30 ; ++t ){
    int n = rnd(1, 200), q = rnd(1, 200);
    for( int i = 1 ; i <= n ; ++i ) arr[i] = rnd(0, min(n, 10LL));
    MO mo; mo.init(n, q, arr);
    vector<pii> qq;
    for( int i = 0 ; i < q ; ++i ){ int l = rnd(1, n), r = rnd(l, n); mo.add_query(l, r, i); qq.pb({l, r}); }
    mo.run();
    for( int i = 0 ; i < q ; ++i ) assert(mo.res[i] == (int)set<int>(arr + qq[i].F, arr + qq[i].S + 1).sz);
  }
  // mo on tree : distinct colors on path
  for( int t = 0 ; t < 30 ; ++t ){
    int n = rnd(1, 80), q = rnd(1, 100);
    static MOTREE mt; vector<int> par(n + 1), dep(n + 1);
    for( int i = 1 ; i <= n ; ++i ) arr[i] = rnd(0, min(n, 6LL));
    mt.init(n, q, arr);
    for( int i = 2 ; i <= n ; ++i ){ par[i] = rnd(1, i - 1); dep[i] = dep[par[i]] + 1; mt.add_edge(par[i], i); }
    mt.build(1);
    vector<pii> qq;
    for( int i = 0 ; i < q ; ++i ){ int u = rnd(1, n), v = rnd(1, n); mt.add_query(u, v, i); qq.pb({u, v}); }
    mt.run();
    for( int i = 0 ; i < q ; ++i ){
      set<int> cs; int a = qq[i].F, b = qq[i].S;
      while( a != b ){ if( dep[a] < dep[b] ) swap(a, b); cs.insert(arr[a]); a = par[a]; }
      cs.insert(arr[a]);
      assert(mt.res[i] == (int)cs.sz);
    }
  }
  // wavelet
  for( int t = 0 ; t < 30 ; ++t ){
    int n = rnd(1, 100);
    vector<int> v(n);
    for( auto &x : v ) x = rnd(0, 50);
    WAVELET wm; wm.init(v);
    for( int q = 0 ; q < 200 ; ++q ){
      int l = rnd(0, n - 1), r = rnd(l + 1, n), x = rnd(0, 60);
      vector<int> s(v.begin() + l, v.begin() + r); sort(ALL(s));
      int k = rnd(0, r - l - 1);
      assert(wm.kth(l, r, k) == s[k]);
      assert(wm.count(l, r, x) == LB(s, x) - s.begin());
    }
  }
  cout << "OK\n";
}
