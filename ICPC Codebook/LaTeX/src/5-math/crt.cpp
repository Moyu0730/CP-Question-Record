// Time Complexity $O(N\log M)$
// Must be used with @{exgcd} Extended GCD
// Usage : int x = crt({2, 3, 2}, {3, 5, 7}); // 23
// md[i] pairwise coprime, prod(md) fits in long long
// Returns smallest x >= 0 with x % md[i] == r[i]
// Non-coprime moduli : merge pairs with exgcd
int crt( const vector<int> &r, const vector<int> &md ){
  int prod = 1;
  for( int x : md ) prod *= x;
  int res = 0;
  for( int i = 0 ; i < (int)r.sz ; ++i ){
    int w = prod / md[i];
    auto [x, y, g] = exgcd(w, md[i]); // x*w = 1 (md[i])
    res = ( res + (__int128)r[i] * w % prod * x )
          % prod;
  }
  return ( res + prod ) % prod;
}
