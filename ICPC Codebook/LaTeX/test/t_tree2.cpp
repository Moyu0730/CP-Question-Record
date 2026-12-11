#include "prelude.h"
#include "../src/4-tree/lca.cpp"
#include "../src/4-tree/centroid.cpp"
#include "../src/4-tree/virtualtree.cpp"
#include "../src/4-tree/lct.cpp"
mt19937_64 rng(9);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
CENTROID cd; VTREE vt; LCT lct;
signed main(){
  // centroid tree : each centroid subtree is connected and children have <= half size
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 200);
    cd.init(n);
    vector<vector<int>> g(n + 1); vector<int> par(n + 1), dep(n + 1);
    for( int i = 2 ; i <= n ; ++i ){ par[i] = rnd(1, i - 1); cd.add_edge(par[i], i); g[par[i]].pb(i); g[i].pb(par[i]); }
    cd.build();
    int roots = 0, maxd = 0;
    vector<int> csz(n + 1, 1);
    for( int v = 1 ; v <= n ; ++v ){ roots += cd.cpar[v] == 0; int d = 0; for( int x = v ; cd.cpar[x] ; x = cd.cpar[x] ){ d++; } maxd = max(maxd, d); }
    assert(roots == 1 && maxd <= __lg(n) + 1);
    for( int v = 1 ; v <= n ; ++v ) for( int x = cd.cpar[v] ; x ; x = cd.cpar[x] ) csz[x]++;
    for( int v = 1 ; v <= n ; ++v ) if( cd.cpar[v] ) assert(csz[v] * 2 <= csz[cd.cpar[v]]);
  }
  // virtual tree : parent = nearest proper ancestor inside the closure
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 100);
    vt.init(n);
    vector<int> par(n + 1);
    for( int i = 2 ; i <= n ; ++i ){ par[i] = rnd(1, i - 1); vt.add_edge(par[i], i); }
    vt.prepare(1);
    for( int q = 0 ; q < 20 ; ++q ){
      set<int> ks; int k = rnd(1, min(n, 10LL));
      while( (int)ks.sz < k ) ks.insert(rnd(1, n));
      auto vs = vt.build(vector<int>(ALL(ks)));
      set<int> cl(ALL(ks));
      for( int a : ks ) for( int b : ks ) cl.insert(vt.lca.query(a, b));
      assert(set<int>(ALL(vs)) == cl);
      map<int, int> vp;
      for( int u : vs ) for( int c : vt.edge[u] ) vp[c] = u;
      for( int u : vs ){
        int x = par[u];
        while( x && !cl.count(x) ) x = par[x];
        if( u == vs[0] ) assert(!vp.count(u) && x == 0);
        else assert(vp[u] == x);
      }
    }
  }
  // link-cut tree vs brute forest
  for( int t = 0 ; t < 50 ; ++t ){
    int n = rnd(1, 30);
    lct.init(n);
    vector<int> val(n + 1);
    set<pii> es;
    auto path = [&]( int u, int v ) -> vector<int> {
      vector<int> pre(n + 1, -1); queue<int> q; q.push(u); pre[u] = 0;
      while( q.sz ){ int x = q.front(); q.pop(); for( auto [a, b] : es ){ int y = a == x ? b : b == x ? a : 0; if( y && pre[y] < 0 ){ pre[y] = x; q.push(y); } } }
      if( pre[v] < 0 ) return {};
      vector<int> p; for( int x = v ; x ; x = pre[x] ) p.pb(x); return p;
    };
    for( int q = 0 ; q < 500 ; ++q ){
      int op = rnd(0, 3), u = rnd(1, n), v = rnd(1, n);
      if( op == 0 ){ int w = rnd(-100, 100); val[u] = w; lct.set_val(u, w); }
      else if( op == 1 ){ if( u != v && path(u, v).empty() ){ lct.link(u, v); es.insert({min(u, v), max(u, v)}); } }
      else if( op == 2 ){ if( es.count({min(u, v), max(u, v)}) ){ lct.cut(u, v); es.erase({min(u, v), max(u, v)}); } else lct.cut(u, v); }
      else{
        auto p = path(u, v);
        assert(lct.connected(u, v) == !p.empty());
        if( !p.empty() ){ int s = 0; for( int x : p ) s += val[x]; assert(lct.path_sum(u, v) == s); }
      }
    }
  }
  cout << "OK\n";
}
