#include "prelude.h"
#include "../src/5-math/exgcd.cpp"
#include "../src/5-math/modstruct.cpp"
#include "../src/5-math/ksm.cpp"
#include "../src/5-math/millerrabin.cpp"
#include "../src/5-math/pollard.cpp"
#include "../src/5-math/fft.cpp"
#include "../src/5-math/ntt.cpp"
#include "../src/5-math/fwt.cpp"
#include "../src/5-math/gauss.cpp"
#include "../src/5-math/bsgs.cpp"
#include "../src/5-math/bm.cpp"
#include "../src/5-math/simplex.cpp"
mt19937_64 rng(10);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
signed main(){
  // pollard rho
  for( int t = 0 ; t < 300 ; ++t ){
    int x = 1, lim = 1e18;
    vector<int> ps;
    while( true ){
      int p = rnd(2, rnd(0, 1) ? 100 : 1e9);
      while( !is_prime(p) ) p++;
      if( (__int128)x * p > lim ) break;
      x *= p; ps.pb(p);
    }
    sort(ALL(ps));
    assert(factorize(x) == ps);
  }
  assert(factorize(1000000007LL * 998244353) == vector<int>({998244353, 1000000007}));
  assert(factorize(1).empty() && factorize(1LL << 62) == vector<int>(62, 2));
  // fft / ntt
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 300), m = rnd(1, 300);
    vector<int> a(n), b(m), c(n + m - 1);
    for( auto &x : a ) x = rnd(-1000, 1000);
    for( auto &x : b ) x = rnd(-1000, 1000);
    for( int i = 0 ; i < n ; ++i ) for( int j = 0 ; j < m ; ++j ) c[i + j] += a[i] * b[j];
    assert(multiply(a, b) == c);
    for( auto &x : a ) x = rnd(0, NMOD - 1);
    for( auto &x : b ) x = rnd(0, NMOD - 1);
    fill(ALL(c), 0);
    for( int i = 0 ; i < n ; ++i ) for( int j = 0 ; j < m ; ++j ) c[i + j] = ( c[i + j] + a[i] * b[j] ) % NMOD;
    assert(ntt_mul(a, b) == c);
  }
  { vector<int> a(1 << 18, 1000), c = multiply(a, a); assert(c[( 1 << 18 ) - 1] == ( 1LL << 18 ) * 1000000); }
  // fwt
  for( int t = 0 ; t < 100 ; ++t ){
    int k = rnd(0, 6), n = 1 << k;
    for( int op = 0 ; op < 3 ; ++op ){
      vector<int> a(n), b(n), c(n);
      for( auto &x : a ) x = rnd(-50, 50);
      for( auto &x : b ) x = rnd(-50, 50);
      for( int i = 0 ; i < n ; ++i ) for( int j = 0 ; j < n ; ++j ) c[op == 0 ? i ^ j : op == 1 ? i & j : i | j] += a[i] * b[j];
      fwt(a, op, 0); fwt(b, op, 0);
      for( int i = 0 ; i < n ; ++i ) a[i] *= b[i];
      fwt(a, op, 1);
      assert(a == c);
    }
  }
  // gauss
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 6), m = rnd(1, 6);
    vector<double> x0(m);
    for( auto &x : x0 ) x = rnd(-5, 5);
    vector<vector<double>> a(n, vector<double>(m + 1));
    for( auto &r : a ){
      for( int j = 0 ; j < m ; ++j ) r[j] = rnd(-3, 3);
      for( int j = 0 ; j < m ; ++j ) r[m] += r[j] * x0[j];
    }
    vector<double> x;
    int res = gauss(a, x);
    assert(res >= 1);
    for( auto &r : a ){ double s = 0; for( int j = 0 ; j < m ; ++j ) s += r[j] * x[j]; assert(fabs(s - r[m]) < 1e-6); }
    for( int j = 0 ; j < m ; ++j ) a[0][j] = 0;
    a[0][m] = 1; assert(gauss(a, x) == 0);
  }
  // bsgs vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int m = rnd(2, 2000);
    while( !is_prime(m) ) m++;
    int a = rnd(1, m - 1), b = rnd(0, m - 1), br = -1, cur = 1 % m;
    for( int x = 0 ; x <= m ; ++x ){ if( cur == b ){ br = x; break; } cur = cur * a % m; }
    assert(bsgs(a, b, m) == br);
  }
  // berlekamp-massey + linear_rec
  for( int t = 0 ; t < 100 ; ++t ){
    int L = rnd(1, 8);
    vector<int> tr(L), s(L);
    for( auto &x : tr ) x = rnd(0, Mod - 1);
    for( auto &x : s ) x = rnd(0, Mod - 1);
    while( (int)s.sz < 300 ){ int v = 0; int i = s.sz; for( int j = 0 ; j < L ; ++j ) v = ( v + tr[j] * s[i - 1 - j] ) % Mod; s.pb(v); }
    auto got = bm(vector<int>(s.begin(), s.begin() + 2 * L + 4));
    assert((int)got.sz <= L);
    for( int k = 0 ; k < 300 ; k += 7 ) assert(linear_rec(s, got, k) == s[k]);
  }
  // simplex : 2 variables vs vertex enumeration
  for( int t = 0 ; t < 300 ; ++t ){
    int m = rnd(1, 5);
    vector<vector<double>> A; vector<double> b, c = {(double)rnd(-5, 5), (double)rnd(-5, 5)};
    for( int i = 0 ; i < m ; ++i ){ A.pb({(double)rnd(-5, 5), (double)rnd(-5, 5)}); b.pb(rnd(-10, 20)); }
    A.pb({1, 0}); b.pb(10); A.pb({0, 1}); b.pb(10);
    vector<vector<double>> L = A; vector<double> R = b;
    L.pb({-1, 0}); R.pb(0); L.pb({0, -1}); R.pb(0);
    double best = -1e18; bool feas = false;
    for( int i = 0 ; i < (int)L.sz ; ++i ) for( int j = i + 1 ; j < (int)L.sz ; ++j ){
      double det = L[i][0] * L[j][1] - L[i][1] * L[j][0];
      if( fabs(det) < 1e-12 ) continue;
      double x = ( R[i] * L[j][1] - L[i][1] * R[j] ) / det, y = ( L[i][0] * R[j] - R[i] * L[j][0] ) / det;
      bool ok = true;
      for( int k = 0 ; k < (int)L.sz ; ++k ) ok &= L[k][0] * x + L[k][1] * y <= R[k] + 1e-9;
      if( ok ){ feas = true; best = max(best, c[0] * x + c[1] * y); }
    }
    SIMPLEX lp(A, b, c); vector<double> x;
    double v = lp.solve(x);
    if( !feas ) assert(v == -1 / .0);
    else assert(fabs(v - best) < 1e-6);
  }
  cout << "OK\n";
}
