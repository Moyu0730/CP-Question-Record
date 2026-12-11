// Time Complexity $O(K\log N)$ per query, K key nodes
// Must be used with @{lca} LCA
// Usage: VTREE vt; vt.init(n); vt.add_edge(u, v);
//         vt.prepare(root); (once)
//         auto vs = vt.build(keys); (per query)
//         vs[0] is the root, children in vt.edge[u]
// Keeps the key nodes and their pairwise LCAs only,
//   at most 2K - 1 nodes, so a tree DP costs O(K)
//   instead of O(N) per query (sum of K is small)
// Sorted by dfs order, the parent of vs[i] is
//   lca(vs[i - 1], vs[i])
// Edge length u ⮕ v: lca.dep[v] - lca.dep[u]
// edge[] is cleared for the returned nodes on each build
struct VTREE {
  LCA lca;
  int timer;
  vector<int> tin;
  vector<vector<int>> edge;
  void init( int n ){
    lca.init(n), tin.as(n + 1, 0), edge.as(n + 1, {});
  }
  void add_edge( int u, int v ){ lca.add_edge(u, v); }
  void dfs( int u, int p ){
    tin[u] = ++timer;
    for( int v : lca.edge[u] ) if( v != p ) dfs(v, u);
  }
  void prepare( int root ){
    timer = 0, dfs(root, 0), lca.build(root);
  }
  vector<int> build( vector<int> ks ){
    auto cmp = [&]( int a, int b ){
      return tin[a] < tin[b];
    };
    sort(ALL(ks), cmp);
    int k = ks.sz;
    for( int i = 0 ; i + 1 < k ; ++i ){
      ks.pb(lca.query(ks[i], ks[i + 1]));
    }
    sort(ALL(ks), cmp);
    ks.erase(unique(ALL(ks)), ks.end());
    for( int v : ks ) edge[v].cr;
    for( int i = 1 ; i < (int)ks.sz ; ++i ){
      edge[lca.query(ks[i - 1], ks[i])].pb(ks[i]);
    }
    return ks;
  } };
