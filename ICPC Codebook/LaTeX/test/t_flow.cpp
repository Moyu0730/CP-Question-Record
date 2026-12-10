#include "prelude.h"
#include "../src/3-flow/dinic.cpp"
#include "../src/3-flow/mcmf.cpp"
#include "../src/3-flow/bimatch.cpp"
#include "../src/3-flow/km.cpp"
#include "../src/3-flow/genmatch.cpp"
#include "../src/3-flow/mincut.cpp"
#include "../src/3-flow/gomoryhu.cpp"
#include "../src/3-flow/matroid.cpp"
mt19937_64 rng(8);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
DINIC din; MCMF mf; HK hk; KM km; BLOSSOM bl; STOERWAGNER sw; GOMORYHU gh; MATROID mi;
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
  // stoer-wagner and gomory-hu vs brute
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(2, 8), m = rnd(0, 16);
    sw.init(n); gh.init(n);
    vector<array<int, 3>> es;
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 10); if( u == v ) continue; sw.add_edge(u, v, w); gh.add_edge(u, v, w); es.pb({u, v, w}); }
    auto cutv = [&]( int mask ){ int c = 0; for( auto [u, v, w] : es ) if( ( mask >> u & 1 ) != ( mask >> v & 1 ) ) c += w; return c; };
    int best = LLINF;
    for( int mask = 2 ; mask < ( 1 << ( n + 1 ) ) - 2 ; mask += 2 ) best = min(best, cutv(mask));
    assert(sw.run() == best);
    gh.run();
    vector<int> par = gh.par, cw = gh.cut;
    for( int s = 1 ; s <= n ; ++s ) for( int tt = s + 1 ; tt <= n ; ++tt ){
      int b = LLINF;
      for( int mask = 0 ; mask < ( 1 << ( n + 1 ) ) ; mask += 2 ) if( ( mask >> s & 1 ) && !( mask >> tt & 1 ) ) b = min(b, cutv(mask));
      // min edge on the tree path s - tt
      vector<int> dep(n + 1, -1); dep[1] = 0;
      function<int( int )> D = [&]( int x ){ return dep[x] >= 0 ? dep[x] : dep[x] = D(par[x]) + 1; };
      int x = s, y = tt, mn = LLINF;
      while( x != y ){ if( D(x) < D(y) ) swap(x, y); mn = min(mn, cw[x]); x = par[x]; }
      assert(mn == b);
    }
  }
  // matroid intersection : largest colorful forest vs brute
  for( int t = 0 ; t < 200 ; ++t ){
    int nodes = rnd(2, 6), n = rnd(1, 10);
    mi.items.cr; mi.nodes = nodes;
    for( int i = 0 ; i < n ; ++i ) mi.items.pb({rnd(1, nodes), rnd(1, nodes), rnd(1, 4)});
    int best = 0;
    for( int mask = 0 ; mask < ( 1 << n ) ; ++mask ){
      vector<bool> in(n); for( int i = 0 ; i < n ; ++i ) in[i] = mask >> i & 1;
      if( mi.indep1(in) && mi.indep2(in) ) best = max(best, (int)__builtin_popcountll(mask));
    }
    auto res = mi.run(n);
    vector<bool> in(n); for( int i : res ) in[i] = 1;
    assert((int)res.sz == best && mi.indep1(in) && mi.indep2(in));
  }
  cout << "OK\n";
}
