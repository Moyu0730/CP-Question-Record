#include "prelude.h"
#include "../src/1-ds/dsu.cpp"
#include "../src/3-flow/dinic.cpp"
#include "../src/4-tree/diameter.cpp"
#include "../src/4-tree/flatten.cpp"
#include "../src/4-tree/kruskal.cpp"
#include "../src/4-tree/lca.cpp"
mt19937_64 rng(3);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
DINIC din; DIAMETER dm; FLATTEN ft; KRUSKAL mst; LCA lca;
signed main(){
  // dinic vs brute min cut
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(2, 8), m = rnd(0, 20), s = 0, tt = n - 1;
    din.init(n, s, tt);
    vector<array<int, 3>> es;
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(0, 10);
      din.add_edge(u, v, w); es.pb({u, v, w});
    }
    int best = LLINF;
    for( int mask = 0 ; mask < ( 1 << n ) ; ++mask ){
      if( !( mask >> s & 1 ) || ( mask >> tt & 1 ) ) continue;
      int c = 0;
      for( auto [u, v, w] : es ) if( ( mask >> u & 1 ) && !( mask >> v & 1 ) ) c += w;
      best = min(best, c);
    }
    assert(din.flow() == best);
  }
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 60);
    dm.init(n); ft.init(n); lca.init(n);
    vector<int> par(n + 1), dep(n + 1);
    vector<vector<int>> g(n + 1);
    for( int i = 2 ; i <= n ; ++i ){
      par[i] = rnd(1, i - 1); dep[i] = dep[par[i]] + 1;
      dm.add_edge(par[i], i); ft.add_edge(par[i], i); lca.add_edge(par[i], i);
      g[par[i]].pb(i); g[i].pb(par[i]);
    }
    // brute diameter
    int brute = 0;
    for( int s = 1 ; s <= n ; ++s ){
      vector<int> d(n + 1, -1); queue<int> q; q.push(s); d[s] = 0;
      while( q.size() ){ int u = q.front(); q.pop(); for( int v : g[u] ) if( d[v] < 0 ){ d[v] = d[u] + 1; q.push(v); } }
      brute = max(brute, *max_element(ALL(d)));
    }
    assert(dm.run() == brute);
    dm.res = 0; dm.diameter(1, 0);
    assert(dm.res == brute);
    ft.run(1);
    lca.build(1);
    for( int q = 0 ; q < 100 ; ++q ){
      int a = rnd(1, n), b = rnd(1, n), x = a, y = b;
      while( x != y ){ if( dep[x] < dep[y] ) swap(x, y); x = par[x]; }
      assert(lca.query(a, b) == x);
      bool anc = ( x == a );   // b in subtree of a
      assert(anc == ( ft.pos[a] <= ft.pos[b] && ft.pos[b] <= ft.pos[a] + ft.size[a] - 1 ));
    }
  }
  // kruskal vs prim O(n^2)
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(1, 20), m = rnd(0, 50);
    mst.init(n);
    vector<vector<int>> w(n + 1, vector<int>(n + 1, LLINF));
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n), c = rnd(1, 100);
      mst.add_edge(u, v, c); w[u][v] = w[v][u] = min(w[u][v], c);
    }
    vector<int> d(n + 1, LLINF); vector<bool> in(n + 1);
    d[1] = 0; int tot = 0; bool conn = true;
    for( int k = 0 ; k < n ; ++k ){
      int u = -1;
      for( int i = 1 ; i <= n ; ++i ) if( !in[i] && ( u < 0 || d[i] < d[u] ) ) u = i;
      if( d[u] >= LLINF ){ conn = false; break; }
      in[u] = 1; tot += d[u];
      for( int v = 1 ; v <= n ; ++v ) if( !in[v] ) d[v] = min(d[v], w[u][v]);
    }
    assert(mst.run() == ( conn ? tot : -1 ));
  }
  cout << "OK\n";
}
