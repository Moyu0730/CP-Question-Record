// Time Complexity $O(N^2 2^N)$
// Must be used with @{fwt} FWT
// Usage: vector<int> c = subset_conv(a, b, n);
// c[S] = sum a[T] * b[S ^ T] over T subset of S, size 2^n
// SOS DP: fwt(f, 2, false) = sum over subsets,
//   fwt(f, 1, false) = sum over supersets
// Split by popcount: ranked zeta, multiply ranks
//   i + j = k, then inverse and keep rank == popcount
// Exact integers, mod p: take % in the products
vector<int> subset_conv( const vector<int> &a,
                         const vector<int> &b, int n ){
  int N = 1LL << n;
  vector<vector<int>> A(n + 1, vector<int>(N, 0));
  vector<vector<int>> B = A, C = A;
  for( int m = 0 ; m < N ; ++m ){
    int k = __builtin_popcountll(m);
    A[k][m] = a[m], B[k][m] = b[m];
  }
  for( int k = 0 ; k <= n ; ++k ){
    fwt(A[k], 2, false), fwt(B[k], 2, false);
  }
  for( int k = 0 ; k <= n ; ++k ){
    for( int i = 0 ; i <= k ; ++i ){
      for( int m = 0 ; m < N ; ++m ){
        C[k][m] += A[i][m] * B[k - i][m];
      } }
    fwt(C[k], 2, true);
  }
  vector<int> res(N);
  for( int m = 0 ; m < N ; ++m ){
    res[m] = C[__builtin_popcountll(m)][m];
  }
  return res;
}
