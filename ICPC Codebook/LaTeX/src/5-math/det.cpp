// Time Complexity $O(N^3)$
// Must be used with @{ksm} Digit Exponentiation
// Usage: int d = det(a); bool ok = mat_inv(a);
// a is N x N with entries in [0, Mod), Mod is a prime
// det: elimination mod p, a row swap flips the sign
// mat_inv: Gauss-Jordan on [ a | I ], a becomes a^-1,
//   false if a is singular (det == 0)
// Kirchhoff (@{graphthm}): det of the reduced Laplacian
// Non-prime mod: Euclid on two rows instead of inverse
int det( vector<vector<int>> a ){
  int n = a.sz, res = 1;
  for( int c = 0 ; c < n ; ++c ){
    int p = c;
    while( p < n && !a[p][c] ) ++p;
    if( p == n ) return 0;
    if( p != c ) swap(a[p], a[c]), res = Mod - res;
    res = res * a[c][c] % Mod;
    int inv = ksm(a[c][c], Mod - 2, Mod);
    for( int i = c + 1 ; i < n ; ++i ){
      int k = a[i][c] * inv % Mod;
      for( int j = c ; j < n ; ++j ){
        a[i][j] = ( a[i][j] - k * a[c][j] % Mod + Mod ) % Mod;
      } } }
  return res;
}
bool mat_inv( vector<vector<int>> &a ){
  int n = a.sz;
  vector<vector<int>> b(n, vector<int>(n, 0));
  for( int i = 0 ; i < n ; ++i ) b[i][i] = 1;
  for( int c = 0 ; c < n ; ++c ){
    int p = c;
    while( p < n && !a[p][c] ) ++p;
    if( p == n ) return false;
    swap(a[p], a[c]), swap(b[p], b[c]);
    int inv = ksm(a[c][c], Mod - 2, Mod);
    for( int j = 0 ; j < n ; ++j ){
      a[c][j] = a[c][j] * inv % Mod;
      b[c][j] = b[c][j] * inv % Mod;
    }
    for( int i = 0 ; i < n ; ++i ){
      if( i == c || !a[i][c] ) continue;
      int k = a[i][c];
      for( int j = 0 ; j < n ; ++j ){
        a[i][j] = ( a[i][j] - k * a[c][j] % Mod + Mod ) % Mod;
        b[i][j] = ( b[i][j] - k * b[c][j] % Mod + Mod ) % Mod;
      } } }
  a = b;
  return true;
}
