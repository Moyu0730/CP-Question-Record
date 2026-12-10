// Time Complexity $O(V^3)$
// Usage : STOERWAGNER sw; sw.init(n); add_edge(u, v, w);
//         int c = sw.run(); ( n >= 2, undirected )
// Global min cut : min total weight of edges to remove
//   so that the graph splits into 2 parts ( no s, t )
// Each phase : add nodes in maximum adjacency order
//   ( most connected to the added set first ), last two
//   are s, t : w[t] = min s-t cut, then merge t into s
// Faster than n^2 max flows, weights must be >= 0
// Need the partition : track merged groups per phase
struct STOERWAGNER {
  int n;
  vector<vector<int>> g;
  void init( int _n ){
    n = _n, g.as(n + 1, vector<int>(n + 1, 0));
  }
  void add_edge( int u, int v, int w ){
    g[u][v] += w, g[v][u] += w;
  }
  int run(){
    int best = LLINF;
    vector<bool> merged(n + 1, false);
    for( int ph = 1 ; ph < n ; ++ph ){
      vector<int> w(n + 1, 0);
      vector<bool> in(n + 1, false);
      int s = 0, t = 0;
      for( int k = 0 ; k <= n - ph ; ++k ){
        int u = 0;
        for( int v = 1 ; v <= n ; ++v ){
          if( merged[v] || in[v] ) continue;
          if( !u || w[v] > w[u] ) u = v;
        }
        in[u] = true, s = t, t = u;
        for( int v = 1 ; v <= n ; ++v ){
          if( !merged[v] && !in[v] ) w[v] += g[u][v];
        }
      }
      best = min(best, w[t]);
      merged[t] = true;
      for( int v = 1 ; v <= n ; ++v ){
        g[s][v] += g[t][v], g[v][s] += g[v][t];
      }
    }
    return best;
  }
};
