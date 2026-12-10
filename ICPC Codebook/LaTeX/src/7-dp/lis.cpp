// Time Complexity $O(|N|\log |N|)$
// Usage : int len = lis(n, a); ( a[1..n] )
// dp[k] : smallest tail of increasing subsequence
//   with length k + 1, dp is always sorted
// LB : strictly increasing, UB : non-decreasing
// Decreasing : negate values first
// dp itself is NOT an actual subsequence
// Recover : store position and predecessor
int lis( int n, int *a ){
  vector<int> dp;
  for( int i = 1 ; i <= n ; ++i ){
    auto it = LB(dp, a[i]);
    if( it == dp.end() ) dp.pb(a[i]);
    else *it = a[i];
  }
  return dp.sz;
}
