// Time Complexity exponential worst, fast in practice
// Usage : SIMPLEX lp(A, b, c); vector<double> x;
//         double v = lp.solve(x);
// Maximize c^T x : A x <= b, x >= 0, A is m x n
// Returns -inf infeasible, inf unbounded, x = optimal point
// a x >= b : -a x <= -b ; a x = b : both ; min : -max(-c)
// Free variable x : replace by x1 - x2, both >= 0
// Two phase simplex with Bland's rule ( no cycling )
struct SIMPLEX {
  typedef vector<double> VD;
  typedef pair<double, int> PD;
  const double eps = 1e-8, inf = 1 / .0;
  int m, n;
  vector<int> N, B;
  vector<VD> D;
  SIMPLEX( const vector<VD> &A, const VD &b, const VD &c )
    : m(b.sz), n(c.sz), N(n + 1), B(m), D(m + 2, VD(n + 2)){
    for( int i = 0 ; i < m ; ++i ){
      for( int j = 0 ; j < n ; ++j ) D[i][j] = A[i][j];
      B[i] = n + i, D[i][n] = -1, D[i][n + 1] = b[i];
    }
    for( int j = 0 ; j < n ; ++j ) N[j] = j, D[m][j] = -c[j];
    N[n] = -1, D[m + 1][n] = 1;
  }
  void pivot( int r, int s ){
    double inv = 1 / D[r][s];
    for( int i = 0 ; i < m + 2 ; ++i ){
      if( i == r || fabs(D[i][s]) <= eps ) continue;
      double k = D[i][s] * inv;
      for( int j = 0 ; j < n + 2 ; ++j ){
        D[i][j] -= D[r][j] * k;
      }
      D[i][s] = D[r][s] * k;
    }
    for( int j = 0 ; j < n + 2 ; ++j ){
      if( j != s ) D[r][j] *= inv;
    }
    for( int i = 0 ; i < m + 2 ; ++i ){
      if( i != r ) D[i][s] *= -inv;
    }
    D[r][s] = inv;
    swap(B[r], N[s]);
  }
  bool simplex( int phase ){
    int x = m + phase - 1;
    while( true ){
      int s = -1;
      for( int j = 0 ; j <= n ; ++j ){
        if( N[j] == -phase ) continue;
        if( s == -1 || PD(D[x][j], N[j]) <
                       PD(D[x][s], N[s]) ) s = j;
      }
      if( D[x][s] >= -eps ) return true;
      int r = -1;
      for( int i = 0 ; i < m ; ++i ){
        if( D[i][s] <= eps ) continue;
        if( r == -1 ){ r = i; continue; }
        double u = D[i][n + 1] / D[i][s];
        double v = D[r][n + 1] / D[r][s];
        if( u < v || ( u == v && B[i] < B[r] ) ) r = i;
      }
      if( r == -1 ) return false;
      pivot(r, s);
    }
  }
  double solve( VD &x ){
    int r = 0;
    for( int i = 1 ; i < m ; ++i ){
      if( D[i][n + 1] < D[r][n + 1] ) r = i;
    }
    if( D[r][n + 1] < -eps ){
      pivot(r, n);
      bool ok = simplex(2);
      if( !ok || D[m + 1][n + 1] < -eps ) return -inf;
      for( int i = 0 ; i < m ; ++i ){
        if( B[i] != -1 ) continue;
        int s = 0;
        for( int j = 1 ; j <= n ; ++j ){
          if( PD(D[i][j], N[j]) < PD(D[i][s], N[s]) ) s = j;
        }
        pivot(i, s);
      }
    }
    bool ok = simplex(1);
    x = VD(n);
    for( int i = 0 ; i < m ; ++i ){
      if( B[i] < n ) x[B[i]] = D[i][n + 1];
    }
    return ok ? D[m][n + 1] : inf;
  }
};
