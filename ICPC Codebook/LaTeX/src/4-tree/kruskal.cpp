// Time Complexity $O(E\log E)$
// Must be used with @{dsu} DSU
// Usage : KRUSKAL mst; mst.init(n); mst.run();
// run() returns -1 if the graph is not connected
// Sort edges by weight, take if endpoints differ
// Max spanning tree : change operator< to >
struct KRUSKAL {
  struct EDGE {
    int u, v, w;
    bool operator<( const EDGE &E ) const {
      return w < E.w;
    }
  };
  int n;
  vector<EDGE> edge;
  DSU<int> dsu;
  void init( int _n ){ n = _n; edge.cr; }
  void add_edge( int u, int v, int w ){
    edge.pb({u, v, w});
  }
  int run(){
    dsu.init(n);
    sort(ALL(edge));
    int res = 0;
    for( auto [u, v, w] : edge ){
      if( dsu.query(u) == dsu.query(v) ) continue;
      dsu.comb(u, v);
      res += w;
    }
    return dsu.SZ(1) == n ? res : -1;
  }
};
