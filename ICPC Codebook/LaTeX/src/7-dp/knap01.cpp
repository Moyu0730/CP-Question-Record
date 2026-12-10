// Time Complexity $O(NW)$
// Usage : int best = knapsack_01(n, W, w, val);
//   w[1..n], val[1..n] ( 1-based )
// j goes down so each item is used at most once
// Exactly W : init dp = -LLINF, dp[0] = 0
int knapsack_01( int n, int W, int *w, int *val ){
  vector<int> dp(W + 1, 0);
  for( int i = 1 ; i <= n ; ++i ){
    for( int j = W ; j >= w[i] ; --j ){
      dp[j] = max(dp[j], dp[j - w[i]] + val[i]);
    }
  }
  return dp[W];
}
