#include "prelude.h"
#include "../src/3-flow/dinic.cpp"
#include "../src/3-flow/mcmf.cpp"
#include "../src/3-flow/bimatch.cpp"
#include "../src/3-flow/km.cpp"
#include "../src/3-flow/genmatch.cpp"
mt19937_64 rng(8);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
DINIC din; MCMF mf; HK hk; KM km; BLOSSOM bl;
signed main(){
  // assignment : MCMF min cost and KM max weight vs permutations
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 6);
    vector<vector<int>> c(n + 1, vector<int>(n + 1));
    mf.init(2 * n + 1, 0, 2 * n + 1); km.init(n);
    for( int i = 1 ; i <= n ; ++i ){ mf.add_edge(0, i, 1, 0); mf.add_edge(n + i, 2 * n + 1, 1, 0); }
    for( int i = 1 ; i <= n ; ++i ) for( int j = 1 ; j <= n ; ++j ){
      c[i][j] = rnd(-20, 50); mf.add_edge(i, n + j, 1, c[i][j]); km.add_edge(i, j, c[i][j]);
    }
    vector<int> pm(n); iota(ALL(pm), 1);
    int mn = LLINF, mx = -LLINF;
    do{ int s = 0; for( int i = 0 ; i < n ; ++i ) s += c[i + 1][pm[i]]; mn = min(mn, s); mx = max(mx, s); }while( next_permutation(ALL(pm)) );
    auto [fl, co] = mf.run();
    assert(fl == n && co == mn);
    assert(km.run() == mx);
    int s = 0; for( int j = 1 ; j <= n ; ++j ) s += c[km.p[j]][j];
    assert(s == mx);
  }
  // MCMF max flow equals Dinic, HK equals Dinic matching
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(2, 10), m = rnd(0, 30);
    din.init(n, 1, n); mf.init(n, 1, n);
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 9), c = rnd(0, 9); din.add_edge(u, v, w); mf.add_edge(u, v, w, c); }
    assert(din.flow() == mf.run().F);
    int nl = rnd(1, 8), nr = rnd(1, 8);
    hk.init(nl, nr); din.init(nl + nr + 1, 0, nl + nr + 1);
    for( int l = 1 ; l <= nl ; ++l ) din.add_edge(0, l, 1);
    for( int r = 1 ; r <= nr ; ++r ) din.add_edge(nl + r, nl + nr + 1, 1);
    for( int l = 1 ; l <= nl ; ++l ) for( int r = 1 ; r <= nr ; ++r ) if( rnd(0, 2) == 0 ){ hk.add_edge(l, r); din.add_edge(l, nl + r, 1); }
    int res = hk.run();
    assert(res == din.flow());
    for( int l = 1 ; l <= nl ; ++l ) if( hk.ml[l] ) assert(hk.mr[hk.ml[l]] == l);
  }
  // blossom vs bitmask dp
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 12);
    bl.init(n);
    vector<vector<bool>> a(n + 1, vector<bool>(n + 1));
    for( int u = 1 ; u <= n ; ++u ) for( int v = u + 1 ; v <= n ; ++v ) if( rnd(0, 3) == 0 ){ bl.add_edge(u, v); a[u][v] = a[v][u] = 1; }
    vector<int> dp(1 << n, 0);
    for( int mask = 1 ; mask < ( 1 << n ) ; ++mask ){
      int u = __builtin_ctzll(mask);
      dp[mask] = dp[mask ^ ( 1 << u )];
      for( int v = u + 1 ; v < n ; ++v ) if( ( mask >> v & 1 ) && a[u + 1][v + 1] ) dp[mask] = max(dp[mask], dp[mask ^ ( 1 << u ) ^ ( 1 << v )] + 1);
    }
    assert(bl.run() == dp[( 1 << n ) - 1]);
    for( int v = 1 ; v <= n ; ++v ) if( bl.match[v] ) assert(bl.match[bl.match[v]] == v && a[v][bl.match[v]]);
  }
  cout << "OK\n";
}
