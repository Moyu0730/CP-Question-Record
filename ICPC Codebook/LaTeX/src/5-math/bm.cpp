// Time Complexity $O(N^2)$ BM, $O(L^2\log K)$ k-th term
// Must be used with @{ksm} Digit Exponentiation
// Usage : vector<int> tr = bm(s); ( s[i] in [0, Mod) )
//         int v = linear_rec(s, tr, k); ( 0-based s[k] )
// bm : shortest recurrence of the given terms,
//   s[i] = sum_j tr[j] * s[i - 1 - j], Mod is prime
// Give at least 2L terms ( L = recurrence length ),
//   e.g. 2 * ( matrix size or dp states ) + 10 terms
// linear_rec : x^k mod the characteristic polynomial
//   ( Kitamasa ), uses the first tr.sz terms of s
vector<int> bm( const vector<int> &s ){
  int n = s.sz, L = 0, m = 0, b = 1;
  vector<int> C(n), B(n), T;
  C[0] = B[0] = 1;
  for( int i = 0 ; i < n ; ++i ){
    ++m;
    int d = s[i] % Mod;
    for( int j = 1 ; j <= L ; ++j ){
      d = ( d + C[j] * s[i - j] ) % Mod;
    }
    if( !d ) continue;
    T = C;
    int coef = d * ksm(b, Mod - 2, Mod) % Mod;
    for( int j = m ; j < n ; ++j ){
      C[j] = ( C[j] + Mod - coef * B[j - m] % Mod ) % Mod;
    }
    if( 2 * L > i ) continue;
    L = i + 1 - L, B = T, b = d, m = 0;
  }
  C.rz(L + 1), C.erase(C.begin());
  for( auto &x : C ) x = ( Mod - x ) % Mod;
  return C;
}
int linear_rec( const vector<int> &s,
                const vector<int> &tr, int k ){
  int n = tr.sz;
  auto combine = [&]( const vector<int> &a,
                      const vector<int> &b ){
    vector<int> res(n * 2 + 1);
    for( int i = 0 ; i <= n ; ++i ){
      for( int j = 0 ; j <= n ; ++j ){
        res[i + j] = ( res[i + j] + a[i] * b[j] ) % Mod;
      }
    }
    for( int i = 2 * n ; i > n ; --i ){
      for( int j = 0 ; j < n ; ++j ){
        int &v = res[i - 1 - j];
        v = ( v + res[i] * tr[j] ) % Mod;
      }
    }
    res.rz(n + 1);
    return res;
  };
  vector<int> pol(n + 1), e(n + 1);
  pol[0] = e[1] = 1;
  for( ++k ; k ; k /= 2 ){
    if( k % 2 ) pol = combine(pol, e);
    e = combine(e, e);
  }
  int res = 0;
  for( int i = 0 ; i < n ; ++i ){
    res = ( res + pol[i + 1] * s[i] ) % Mod;
  }
  return res;
}
