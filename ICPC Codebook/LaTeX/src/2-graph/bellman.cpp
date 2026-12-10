// Time Complexity $O(VE)$
// Usage : BELLMAN bf; bf.init(n); bf.run(root);
// run() returns false if a negative cycle is reachable
// Works with negative weights
// Each round relaxes every edge, at most n - 1
//   rounds are needed without negative cycles
// If round n still relaxes, a negative cycle is
//   reachable from root
// Early exit when a round relaxes nothing
// Skip dis[u] == MEMLLINF to avoid INF + w
// Undirected negative edge is a negative cycle
struct BELLMAN {
  struct EDGE { int u, v, w; };
  int n, dis[MAXN];
  vector<EDGE> edge;
  void init( int _n ){ n = _n; edge.cr; }
  void add_edge( int u, int v, int w ){
    edge.pb({u, v, w});
  }
  bool run( int root ){
    MEM(dis, 0x3f);
    dis[root] = 0;
    for( int i = 1 ; i <= n ; ++i ){
      bool flag = false;
      for( auto [u, v, w] : edge ){
        if( dis[u] == MEMLLINF ) continue;
        if( dis[u] + w < dis[v] ){
          dis[v] = dis[u] + w;
          flag = true;
        }
      }
      if( !flag ) return true;
      if( i == n ) return false;
    }
    return true;
  }
};
