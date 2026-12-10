// Time Complexity $O(N\log N)$ build, $O(\log N)$ per query
// Usage : LCA lca; lca.init(n); lca.build(root);
// fa[u][i] : $2^i$-th ancestor of u, 0 above root
// Lift the deeper node, then lift both together
// dist(u, v) = dep[u] + dep[v] - 2 * dep[lca]
struct LCA {
  static const int LOG = __lg(MAXN) + 1;
  int n, dep[MAXN];
  vector<array<int, LOG>> fa;
  vector<vector<int>> edge;
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
    fa.as(n + 5, {});
  }
  void add_edge( int u, int v ){
    edge[u].pb(v);
    edge[v].pb(u);
  }
  void build( int root ){ dep[0] = 0; dfs(root, 0); }
  void dfs( int root, int parent ){
    dep[root] = dep[parent] + 1;
    fa[root][0] = parent;
    for( int i = 1 ; i < LOG ; ++i ){
      fa[root][i] = fa[fa[root][i - 1]][i - 1];
    }
    for( auto i : edge[root] ){
      if( i != parent ) dfs(i, root);
    }
  }
  int query( int a, int b ){
    if( dep[a] < dep[b] ) swap(a, b);
    for( int i = LOG - 1 ; i >= 0 ; --i ){
      if( dep[fa[a][i]] >= dep[b] ) a = fa[a][i];
    }
    if( a == b ) return a;
    for( int i = LOG - 1 ; i >= 0 ; --i ){
      if( fa[a][i] != fa[b][i] ){
        a = fa[a][i], b = fa[b][i];
      }
    }
    return fa[a][0];
  }
};
