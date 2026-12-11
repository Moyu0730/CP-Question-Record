// Time Complexity $O(V+E)$
// Usage: TOPO tp; tp.init(n); tp.add_edge(u, v); tp.run();
// Kahn's algorithm, run() is false if there is a cycle
// Smallest lexicographic order: min-heap instead of queue
// DP on DAG: go through ord, push values along u -> v
struct TOPO {
  int n;
  vector<vector<int>> edge;
  vector<int> indeg, ord;
  void init( int _n ){
    n = _n, edge.as(n + 1, {}), indeg.as(n + 1, 0), ord.cr;
  }
  void add_edge( int u, int v ){ edge[u].pb(v), ++indeg[v]; }
  bool run(){
    queue<int> q;
    for( int i = 1 ; i <= n ; ++i ) if( !indeg[i] ) q.push(i);
    while( !q.empty() ){
      int u = q.front(); q.pop();
      ord.pb(u);
      for( int v : edge[u] ) if( !--indeg[v] ) q.push(v);
    }
    return (int)ord.sz == n;
  } };
