// Time Complexity $O(N)$
// Usage: FLATTEN ft; ft.init(n); ft.run(root);
// Subtree of u is [ pos[u], pos[u] + siz[u] - 1 ]
// pos[u]: dfs order of u (1-based)
// Subtree query / update ⮕ range on BIT / SEG
// v in subtree of u <=> pos[u] <= pos[v] and
//   pos[v] <= pos[u] + siz[u] - 1
struct FLATTEN {
  int n, timer, pos[MAXN], siz[MAXN];
  vector<vector<int>> edge;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v ){
    edge[u].pb(v), edge[v].pb(u);
  }
  void run( int root ){ timer = 0, dfs(root, 0); }
  void dfs( int u, int p ){
    pos[u] = ++timer;
    siz[u] = 1;
    for( int v : edge[u] ){
      if( v == p ) continue;
      dfs(v, u);
      siz[u] += siz[v];
    } } };
