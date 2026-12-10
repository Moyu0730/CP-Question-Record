// Time Complexity $O(NW\log M)$
// Usage : int best = knapsack_bounded(n, W, w, val, num);
// item i : w[i], val[i], num[i] copies
// num[i] ⮕ 1, 2, 4, ..., rest as 0/1 items
int knapsack_bounded( int n, int W, int *w,
                      int *val, int *num ){
  vector<int> dp(W + 1, 0);
  for( int i = 1 ; i <= n ; ++i ){
    int c = min(num[i], W / w[i]);
    for( int k = 1 ; c > 0 ; k <<= 1 ){
      k = min(k, c);
      c -= k;
      for( int j = W ; j >= w[i] * k ; --j ){
        dp[j] = max(dp[j],
                    dp[j - w[i] * k] + val[i] * k);
      }
    }
  }
  return dp[W];
}
