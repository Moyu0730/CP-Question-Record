// Time Complexity $O(N^3)$
// Usage : KM km; km.init(n); km.add_edge(i, j, w);
//         int best = km.run(); ( 1-based, n x n )
// Max weight PERFECT matching of a complete bipartite
//   graph, unset pairs have weight 0
// km.p[j] : the row matched to column j
// Hungarian with potentials u ( rows ), v ( columns ),
//   one row is added per round by a Dijkstra-like scan
// Min cost : add_edge(i, j, -cost), answer = -run()
// Forbidden pair : weight -1e12 ( check the answer )
// n rows < m columns : pad rows to m with weight 0
// Not perfect ( max weight any matching ) : weights
//   max(w, 0), zero pairs mean "unmatched"
struct KM {
  int n;
  vector<vector<int>> a; // a = cost = -weight
  vector<int> p;
  void init( int _n ){
    n = _n, a.as(n + 1, vector<int>(n + 1, 0));
  }
  void add_edge( int i, int j, int w ){ a[i][j] = -w; }
  int run(){
    vector<int> u(n + 1), v(n + 1), way(n + 1);
    p.as(n + 1, 0);
    for( int i = 1 ; i <= n ; ++i ){
      p[0] = i;
      int j0 = 0;
      vector<int> minv(n + 1, LLINF);
      vector<bool> used(n + 1, false);
      do{
        used[j0] = true;
        int i0 = p[j0], delta = LLINF, j1 = 0;
        for( int j = 1 ; j <= n ; ++j ){
          if( used[j] ) continue;
          int cur = a[i0][j] - u[i0] - v[j];
          if( cur < minv[j] ) minv[j] = cur, way[j] = j0;
          if( minv[j] < delta ) delta = minv[j], j1 = j;
        }
        for( int j = 0 ; j <= n ; ++j ){
          if( used[j] ) u[p[j]] += delta, v[j] -= delta;
          else minv[j] -= delta;
        }
        j0 = j1;
      }while( p[j0] != 0 );
      do{
        int j1 = way[j0];
        p[j0] = p[j1], j0 = j1;
      }while( j0 );
    }
    return v[0]; // = -( min cost ) = max weight
  }
};
