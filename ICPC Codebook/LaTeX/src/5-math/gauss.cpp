// Time Complexity $O(N^2 M)$
// Usage : vector<double> x; int r = gauss(a, x);
//   a : n rows of m + 1 numbers ( augmented [A | b] )
//   returns 0 no solution, 1 unique, 2 infinitely many
//   ( x is then one solution, free variables are 0 )
// Gauss-Jordan with partial pivoting ( largest |a| )
// wh[c] : row of the pivot of column c, -1 = free
// Rank = number of pivots, det = product of pivots
//   times -1 per row swap ( square A, no b column )
// Mod p : divide by multiplying the inverse, pivot is
//   any non-zero ; XOR system : bitset rows, ^= rows
int gauss( vector<vector<double>> a, vector<double> &x ){
  const double EPS = 1e-9;
  int n = a.sz, m = (int)a[0].sz - 1;
  vector<int> wh(m, -1);
  for( int c = 0, r = 0 ; c < m && r < n ; ++c ){
    int sel = r;
    for( int i = r ; i < n ; ++i ){
      if( fabs(a[i][c]) > fabs(a[sel][c]) ) sel = i;
    }
    if( fabs(a[sel][c]) < EPS ) continue;
    swap(a[sel], a[r]);
    wh[c] = r;
    for( int i = 0 ; i < n ; ++i ){
      if( i == r ) continue;
      double k = a[i][c] / a[r][c];
      for( int j = c ; j <= m ; ++j ){
        a[i][j] -= a[r][j] * k;
      }
    }
    ++r;
  }
  x.as(m, 0);
  for( int i = 0 ; i < m ; ++i ){
    if( wh[i] != -1 ) x[i] = a[wh[i]][m] / a[wh[i]][i];
  }
  for( int i = 0 ; i < n ; ++i ){
    double s = 0;
    for( int j = 0 ; j < m ; ++j ) s += x[j] * a[i][j];
    if( fabs(s - a[i][m]) > EPS ) return 0;
  }
  return count(ALL(wh), -1) ? 2 : 1;
}
