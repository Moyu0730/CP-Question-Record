// Time Complexity $O(|M||N|)$
// Usage : int len = lcs(s1, s2);
// dp[i][j] : LCS of s1[0..i) and s2[0..j)
// Match : dp[i - 1][j - 1] + 1, else max of skips
// Recover : walk back from dp[l1][l2]
// Only length needed : keep 2 rows of dp
// LCS of 2 permutations : map to positions, LIS
int lcs( const string &s1, const string &s2 ){
  int l1 = s1.sz, l2 = s2.sz;
  vector<vector<int>> dp(l1 + 1, vector<int>(l2 + 1));
  for( int i = 1 ; i <= l1 ; ++i ){
    for( int j = 1 ; j <= l2 ; ++j ){
      if( s1[i - 1] == s2[j - 1] ){
        dp[i][j] = dp[i - 1][j - 1] + 1;
      }else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
    }
  }
  return dp[l1][l2];
}
