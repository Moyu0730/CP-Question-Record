// Time Complexity $O(N)$
// Usage : FLATTEN ft; ft.init(n); ft.run(root);
// Subtree of u is [ pos[u], pos[u] + size[u] - 1 ]
// pos[u] : dfs order of u ( 1-based )
// Subtree query / update ⮕ range on BIT / SEG
// v in subtree of u <=> pos[u] <= pos[v] and
//   pos[v] <= pos[u] + size[u] - 1
struct FLATTEN {
  int n, timer, pos[MAXN], size[MAXN];
  vector<vector<int>> edge;
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v ){
    edge[u].pb(v);
    edge[v].pb(u);
  }
  void run( int root ){ timer = 0; dfs(root, 0); }
  void dfs( int root, int parent ){
    pos[root] = ++timer;
    size[root] = 1;
    for( auto i : edge[root] ){
      if( i == parent ) continue;
      dfs(i, root);
      size[root] += size[i];
    }
  }
};
