// Time Complexity $O(V)$ max flows
// Must be used with @{dinic} Dinic
// Usage : GOMORYHU gh; gh.init(n); gh.add_edge(u, v, w);
//         gh.run(); ( declare as global, 1-based )
// Tree : edge ( i, par[i] ) with weight cut[i], i >= 2
// Min s-t cut ( undirected ) = min weight on the tree
//   path s - t, so all n^2 pairs need only n - 1 flows
// Gusfield : flow i ⮕ par[i] on the ORIGINAL graph,
//   nodes on i's side with the same par move under i
// All pairs table : dfs the tree from each node, $O(N^2)$
struct GOMORYHU {
  int n;
  vector<array<int, 3>> es;
  vector<int> par, cut;
  DINIC din;
  void init( int _n ){ n = _n, es.cr; }
  void add_edge( int u, int v, int w ){
    es.pb({u, v, w});
  }
  void run(){
    par.as(n + 1, 1), cut.as(n + 1, 0);
    for( int i = 2 ; i <= n ; ++i ){
      din.init(n, i, par[i]);
      for( auto [u, v, w] : es ){
        din.add_edge(u, v, w), din.add_edge(v, u, w);
      }
      cut[i] = din.flow();
      for( int j = i + 1 ; j <= n ; ++j ){
        if( din.level[j] != -1 && par[j] == par[i] ){
          par[j] = i;
        }
      }
    }
  }
};
