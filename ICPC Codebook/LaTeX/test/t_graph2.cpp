#include "prelude.h"
#include "../src/2-graph/scc.cpp"
#include "../src/2-graph/twosat.cpp"
#include "../src/2-graph/bcc.cpp"
#include "../src/2-graph/euler.cpp"
mt19937_64 rng(7);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
// connectivity avoiding node `ban`, optional undirected adjacency
bool conn( const vector<vector<int>> &g, int a, int b, int ban ){
  vector<bool> vis(g.sz); vector<int> st = {a}; vis[a] = 1;
  while( st.sz ){ int u = st.back(); st.pop_back(); if( u == b ) return true;
    for( int v : g[u] ) if( v != ban && !vis[v] ){ vis[v] = 1; st.pb(v); } }
  return false;
}
TWOSAT ts; BCC bc; EULER eu;
signed main(){
  // 2-SAT vs brute
  for( int t = 0 ; t < 500 ; ++t ){
    int n = rnd(1, 6), m = rnd(1, 12);
    ts.init(n);
    vector<array<int, 4>> cl;
    for( int i = 0 ; i < m ; ++i ){
      array<int, 4> c = {rnd(1, n), rnd(0, 1), rnd(1, n), rnd(0, 1)};
      cl.pb(c); ts.either(c[0], c[1], c[2], c[3]);
    }
    bool any = false;
    for( int mask = 0 ; mask < ( 1 << n ) && !any ; ++mask ){
      bool ok = true;
      for( auto c : cl ) ok &= ( ( mask >> ( c[0] - 1 ) & 1 ) == c[1] ) || ( ( mask >> ( c[2] - 1 ) & 1 ) == c[3] );
      any |= ok;
    }
    bool r = ts.run();
    assert(r == any);
    if( r ) for( auto c : cl ) assert(ts.val[c[0]] == c[1] || ts.val[c[2]] == c[3]);
  }
  // BCC vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 9), m = rnd(0, 14);
    bc.init(n);
    vector<vector<int>> g(n + 1); vector<pii> es; vector<vector<int>> adjm(n + 1, vector<int>(n + 1));
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n); if( u == v ) continue;
      bc.add_edge(u, v); g[u].pb(v); g[v].pb(u); es.pb({u, v}); adjm[u][v]++; adjm[v][u]++;
    }
    bc.run();
    for( int w = 1 ; w <= n ; ++w ){ // cut vertex
      bool cutb = false;
      for( int a = 1 ; a <= n ; ++a ) for( int b = 1 ; b <= n ; ++b )
        if( a != w && b != w && conn(g, a, b, 0) && !conn(g, a, b, w) ) cutb = true;
      assert(bc.cut[w] == cutb);
    }
    int nb = 0;
    for( auto [u, v] : es ) if( adjm[u][v] == 1 ){ // bridge iff removing disconnects
      vector<vector<int>> h(n + 1);
      for( auto [x, y] : es ) if( !( x == u && y == v ) ){ h[x].pb(y); h[y].pb(x); }
      if( !conn(h, u, v, 0) ) nb++;
    }
    assert((int)bc.bridges.sz == nb);
    vector<vector<bool>> share(n + 1, vector<bool>(n + 1));
    for( auto &c : bc.comps ) for( int a : c ) for( int b : c ) share[a][b] = 1;
    for( int a = 1 ; a <= n ; ++a ) for( int b = 1 ; b <= n ; ++b ){
      if( a == b ) continue;
      bool br = conn(g, a, b, 0) && ( adjm[a][b] > 0 );
      if( conn(g, a, b, 0) && !br ){
        br = true;
        for( int w = 1 ; w <= n ; ++w ) if( w != a && w != b && !conn(g, a, b, w) ) br = false;
      }
      assert(share[a][b] == br);
    }
  }
  // Euler : random walk graphs
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 8), m = rnd(0, 20); bool dir = rnd(0, 1);
    eu.init(n, dir);
    int s = rnd(1, n), cur = s; multiset<pii> es;
    vector<pii> list;
    for( int i = 0 ; i < m ; ++i ){ int v = rnd(1, n); list.pb({cur, v}); cur = v; }
    shuffle(ALL(list), rng);
    for( auto [u, v] : list ){ eu.add_edge(u, v); es.insert(dir ? pii(u, v) : pii(min(u, v), max(u, v))); }
    auto p = eu.run(s);
    assert((int)p.sz == m + 1 && p[0] == s);
    for( int i = 0 ; i < m ; ++i ){
      pii e = dir ? pii(p[i], p[i + 1]) : pii(min(p[i], p[i + 1]), max(p[i], p[i + 1]));
      auto it = es.find(e); assert(it != es.end()); es.erase(it);
    }
  }
  cout << "OK\n";
}
