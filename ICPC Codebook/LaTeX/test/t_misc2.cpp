#include "prelude.h"
#include "../src/1-ds/dsu.cpp"
#include "../src/1-ds/hilbert.cpp"
#include "../src/4-tree/kruskal.cpp"
#include "../src/4-tree/manhattan.cpp"
#include "../src/8-string/minrot.cpp"
#include "../src/2-graph/ksp.cpp"
mt19937_64 rng(7);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
KRUSKAL kr;
signed main(){
  // hilbert: a bijection of the 2^k grid, consecutive cells adjacent
  for( int k = 1 ; k <= 5 ; ++k ){
    int N = 1LL << k;
    vector<pii> at(N * N, {-1, -1});
    for( int x = 0 ; x < N ; ++x ) for( int y = 0 ; y < N ; ++y ){
      int h = hilbert(x, y, k);
      assert(0 <= h && h < N * N && at[h].F == -1);
      at[h] = {x, y};
    }
    for( int i = 1 ; i < N * N ; ++i ) assert(abs(at[i].F - at[i - 1].F) + abs(at[i].S - at[i - 1].S) == 1);
  }
  // min_rot
  for( int t = 0 ; t < 5000 ; ++t ){
    int n = rnd(1, 12);
    string s;
    for( int i = 0 ; i < n ; ++i ) s += 'a' + rnd(0, 2);
    int best = 0;
    for( int i = 1 ; i < n ; ++i ){
      if( s.substr(i) + s.substr(0, i) < s.substr(best) + s.substr(0, best) ) best = i;
    }
    assert(min_rot(s) == best);
  }
  // manhattan_mst vs Prim
  for( int t = 0 ; t < 500 ; ++t ){
    int n = rnd(1, 60), c = rnd(1, 30);
    vector<pii> p(n);
    for( auto &[x, y] : p ) x = rnd(-c, c), y = rnd(-c, c);
    vector<int> d(n, LLINF);
    vector<bool> in(n, false);
    int brute = 0;
    d[0] = 0;
    for( int it = 0 ; it < n ; ++it ){
      int u = -1;
      for( int i = 0 ; i < n ; ++i ) if( !in[i] && ( u < 0 || d[i] < d[u] ) ) u = i;
      in[u] = true, brute += d[u];
      for( int i = 0 ; i < n ; ++i ) d[i] = min(d[i], abs(p[i].F - p[u].F) + abs(p[i].S - p[u].S));
    }
    kr.init(n);
    for( auto [w, u, v] : manhattan_mst(p) ) kr.add_edge(u + 1, v + 1, w);
    assert(kr.run() == brute);
  }
  // ksp vs popping each vertex k times
  for( int t = 0 ; t < 3000 ; ++t ){
    int n = rnd(1, 6), m = rnd(0, 12), k = rnd(1, 25), s = rnd(1, n), tt = rnd(1, n);
    KSP ks;
    ks.init(n);
    vector<vector<pii>> g(n + 1);
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 5);
      ks.add_edge(u, v, w), g[u].pb({v, w});
    }
    vector<int> want, cnt(n + 1, 0);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, s});
    while( !pq.empty() && (int)want.sz < k ){
      auto [d, u] = pq.top();
      pq.pop();
      if( cnt[u] >= k ) continue;
      ++cnt[u];
      if( u == tt ) want.pb(d);
      for( auto [v, w] : g[u] ) pq.push({d + w, v});
    }
    assert(ks.run(s, tt, k) == want);
  }
  cout << "OK\n";
}
