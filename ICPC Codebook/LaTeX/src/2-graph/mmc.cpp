// Time Complexity $O(VE)$, memory $O(V^2)$
// Usage : MMC mc; mc.init(n); mc.add_edge(u, v, w);
//         auto [num, den] = mc.run(); // num / den
// Minimum mean weight cycle of a directed graph,
//   returns {1, 0} if there is no cycle
// Karp : d[k][v] = min weight of a walk with exactly k
//   edges ending at v ( it may start anywhere )
// $\mu = \min_v \max_{0 \le k < n} (d_n(v) - d_k(v)) / (n - k)$
// Max mean cycle : negate all weights
// Mean <= x ? : also a negative cycle test on w - x
struct MMC {
  struct EDGE { int u, v, w; };
  int n;
  vector<EDGE> es;
  void init( int _n ){ n = _n, es.cr; }
  void add_edge( int u, int v, int w ){
    es.pb({u, v, w});
  }
  bool less_( pii a, pii b ){ // a.F / a.S < b.F / b.S
    return (__int128)a.F * b.S < (__int128)b.F * a.S;
  }
  pii run(){
    vector<vector<int>> d(n + 1, vector<int>(n + 1));
    for( auto &row : d ) fill(ALL(row), LLINF);
    for( int v = 1 ; v <= n ; ++v ) d[0][v] = 0;
    for( int k = 1 ; k <= n ; ++k ){
      for( auto &e : es ){
        if( d[k - 1][e.u] == LLINF ) continue;
        d[k][e.v] = min(d[k][e.v], d[k - 1][e.u] + e.w);
      }
    }
    pii best = {1, 0};
    for( int v = 1 ; v <= n ; ++v ){
      if( d[n][v] == LLINF ) continue;
      pii worst = {0, 0};
      for( int k = 0 ; k < n ; ++k ){
        if( d[k][v] == LLINF ) continue;
        pii cur = {d[n][v] - d[k][v], n - k};
        if( !worst.S || less_(worst, cur) ) worst = cur;
      }
      if( !best.S || less_(worst, best) ) best = worst;
    }
    return best;
  }
};
