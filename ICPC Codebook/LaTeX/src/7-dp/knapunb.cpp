// Time Complexity $O(NW)$
// Usage : int best = knapsack_unbounded(n, W, w, val);
// Each item can be used unlimited times ( j goes up )
int knapsack_unbounded( int n, int W, int *w, int *val ){
  vector<int> dp(W + 1, 0);
  for( int i = 1 ; i <= n ; ++i ){
    for( int j = w[i] ; j <= W ; ++j ){
      dp[j] = max(dp[j], dp[j - w[i]] + val[i]);
    }
  }
  return dp[W];
}
