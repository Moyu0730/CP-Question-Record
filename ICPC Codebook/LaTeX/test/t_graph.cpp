#include "prelude.h"
#include "../src/1-ds/seg.cpp"
#include "../src/2-graph/bellman.cpp"
#include "../src/2-graph/dijkstra.cpp"
#include "../src/2-graph/bfs01.cpp"
#include "../src/2-graph/topo.cpp"
#include "../src/2-graph/floyd.cpp"
#include "../src/2-graph/scc.cpp"
#include "../src/2-graph/hld.cpp"
mt19937_64 rng(2);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
BFS01 b01; TOPO tp; BELLMAN bf; DIJKSTRA dij; FLOYD fw; TARJAN tj; HLD hld;
int val[2005];
signed main(){
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(1, 30), m = rnd(0, 80);
    bool neg = rnd(0, 1);
    bf.init(n); dij.init(n); fw.init(n);
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n), w = neg ? rnd(-5, 30) : rnd(0, 30);
      bf.add_edge(u, v, w); fw.add_edge(u, v, w);
      if( !neg ) dij.add_edge(u, v, w);
    }
    fw.run();
    bool cyc = false;
    for( int i = 1 ; i <= n ; ++i ) if( fw.dis[i][i] < 0 && fw.dis[1][i] < MEMLLINF / 2 ) cyc = true;
    bool ok = bf.run(1);
    assert(ok == !cyc);
    if( !neg ) dij.run(1);
    if( ok ){
      for( int v = 1 ; v <= n ; ++v ){
        int d = fw.dis[1][v] >= MEMLLINF / 2 ? MEMLLINF : fw.dis[1][v];
        if( v == 1 ) d = min(d, 0LL);
        assert(bf.dis[v] == d || ( d == MEMLLINF && bf.dis[v] >= MEMLLINF / 2 ));
        if( !neg ) assert(dij.dis[v] == d);
      }
    }
  }
  // scc vs reachability
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(1, 15), m = rnd(0, 40);
    tj.init(n);
    vector<vector<bool>> r(n + 1, vector<bool>(n + 1));
    for( int i = 1 ; i <= n ; ++i ) r[i][i] = 1;
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n);
      tj.add_edge(u, v); r[u][v] = 1;
    }
    for( int k = 1 ; k <= n ; ++k ) for( int i = 1 ; i <= n ; ++i )
      for( int j = 1 ; j <= n ; ++j ) if( r[i][k] && r[k][j] ) r[i][j] = 1;
    tj.run();
    for( int i = 1 ; i <= n ; ++i ) for( int j = 1 ; j <= n ; ++j ){
      assert(( tj.scc[i] == tj.scc[j] ) == ( r[i][j] && r[j][i] ));
      // reverse topological : edge i -> j across SCCs has scc[i] > scc[j]
      if( r[i][j] && !r[j][i] ) assert(tj.scc[i] > tj.scc[j]);
    }
  }
  // hld path sum
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 60);
    hld.init(n);
    vector<int> par(n + 1);
    for( int i = 2 ; i <= n ; ++i ){ par[i] = rnd(1, i - 1); hld.add_edge(par[i], i); }
    for( int i = 1 ; i <= n ; ++i ) val[i] = rnd(-100, 100);
    hld.build(1, val);
    vector<int> dep(n + 1);
    for( int i = 2 ; i <= n ; ++i ) dep[i] = dep[par[i]] + 1;
    for( int q = 0 ; q < 100 ; ++q ){
      int u = rnd(1, n), v = rnd(1, n), s = 0, a = u, b = v;
      while( a != b ){
        if( dep[a] < dep[b] ) swap(a, b);
        s += val[a]; a = par[a];
      }
      s += val[a];
      assert(hld.path(u, v) == s);
    }
  }
  // 0-1 BFS vs Dijkstra
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 30), m = rnd(0, 80);
    b01.init(n); dij.init(n);
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 1);
      b01.add_edge(u, v, w); dij.add_edge(u, v, w);
    }
    b01.run(1); dij.run(1);
    for( int v = 1 ; v <= n ; ++v ) assert(b01.dis[v] == ( dij.dis[v] == MEMLLINF ? LLINF : dij.dis[v] ));
  }
  // topological sort : order respects edges, fails iff there is a cycle
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 12), m = rnd(0, 20);
    tp.init(n);
    vector<pii> es;
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n); tp.add_edge(u, v); es.pb({u, v}); }
    vector<int> c(n + 1, 0); bool cyc = false;
    function<void(int)> dfs = [&]( int u ){
      c[u] = 1;
      for( auto [a, b] : es ) if( a == u ){ if( c[b] == 1 ) cyc = true; else if( !c[b] ) dfs(b); }
      c[u] = 2;
    };
    for( int i = 1 ; i <= n ; ++i ) if( !c[i] ) dfs(i);
    bool ok = tp.run();
    assert(ok == !cyc);
    if( ok ){
      vector<int> pos(n + 1);
      for( int i = 0 ; i < n ; ++i ) pos[tp.ord[i]] = i;
      for( auto [u, v] : es ) assert(pos[u] < pos[v]);
    }
  }
  cout << "OK\n";
}
