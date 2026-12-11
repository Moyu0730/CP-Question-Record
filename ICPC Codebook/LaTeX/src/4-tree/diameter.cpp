// Time Complexity $O(N)$
// Usage: DIAMETER dm; dm.init(n); dm.run();
// DFS: the farthest node from 1 is an endpoint,
//   the farthest from it gives the diameter
// DP: dp[u][0] / dp[u][1] = longest / second
//   longest downward path, works with weights
struct DIAMETER {
  int n, end_pt, max_dep, res, dp[MAXN][2];
  vector<vector<int>> edge;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v ){
    edge[u].pb(v), edge[v].pb(u);
  }
  // Solved by DFS
  void dfs( int u, int p, int d ){
    if( d > max_dep ){
      end_pt = u;
      max_dep = d;
    }
    for( int v : edge[u] ){
      if( v != p ) dfs(v, u, d + 1);
    } }
  int run(){
    max_dep = -1; dfs(1, 0, 0);
    max_dep = -1; dfs(end_pt, 0, 0);
    return max_dep;
  }
  // Solved by DP (res = 0, then diameter(1, 0))
  void diameter( int u, int p ){
    dp[u][0] = dp[u][1] = 0;
    for( int v : edge[u] ){
      if( v == p ) continue;
      diameter(v, u);
      int w = dp[v][0] + 1;
      if( w > dp[u][0] ){
        dp[u][1] = dp[u][0];
        dp[u][0] = w;
      }else if( w > dp[u][1] ) dp[u][1] = w;
    }
    res = max(res, dp[u][0] + dp[u][1]);
  } };
