// Time Complexity $O(N)$
// Usage : DIAMETER dm; dm.init(n); dm.run();
// DFS : the farthest node from 1 is an endpoint,
//   the farthest from it gives the diameter
// DP  : dp[u][0] / dp[u][1] = longest / second
//   longest downward path, works with weights
struct DIAMETER {
  int n, endPoint, maxDepth, res, dp[MAXN][2];
  vector<vector<int>> edge;
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v ){
    edge[u].pb(v);
    edge[v].pb(u);
  }
  // Solved by DFS
  void dfs( int root, int parent, int depth ){
    if( depth > maxDepth ){
      endPoint = root;
      maxDepth = depth;
    }
    for( auto i : edge[root] ){
      if( i != parent ) dfs(i, root, depth + 1);
    }
  }
  int run(){
    maxDepth = -1; dfs(1, 0, 0);
    maxDepth = -1; dfs(endPoint, 0, 0);
    return maxDepth;
  }
  // Solved by DP ( res = 0, then diameter(1, 0) )
  void diameter( int root, int parent ){
    dp[root][0] = dp[root][1] = 0;
    for( auto i : edge[root] ){
      if( i == parent ) continue;
      diameter(i, root);
      int w = dp[i][0] + 1;
      if( w > dp[root][0] ){
        dp[root][1] = dp[root][0];
        dp[root][0] = w;
      }else if( w > dp[root][1] ) dp[root][1] = w;
    }
    res = max(res, dp[root][0] + dp[root][1]);
  }
};
