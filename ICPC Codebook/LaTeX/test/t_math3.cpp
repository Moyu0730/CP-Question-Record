#include "prelude.h"
#include "../src/5-math/ksm.cpp"
#include "../src/5-math/ntt.cpp"
#include "../src/5-math/fwt.cpp"
#include "../src/5-math/det.cpp"
#include "../src/5-math/lagrange.cpp"
#include "../src/5-math/sqrtmod.cpp"
#include "../src/5-math/subconv.cpp"
#include "../src/5-math/poly.cpp"
mt19937_64 rng(3);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
int brute_det( vector<vector<int>> a ){
  int n = a.sz, res = 0;
  vector<int> p(n);
  iota(ALL(p), 0);
  do{
    int v = 1, inv = 0;
    for( int i = 0 ; i < n ; ++i ){
      v = v * a[i][p[i]] % Mod;
      for( int j = i + 1 ; j < n ; ++j ) inv += p[i] > p[j];
    }
    res = ( res + ( inv & 1 ? Mod - v : v ) ) % Mod;
  }while( next_permutation(ALL(p)) );
  return res;
}
vector<int> naive_mul( const vector<int> &a, const vector<int> &b, int n ){
  vector<int> c(n, 0);
  for( int i = 0 ; i < n && i < (int)a.sz ; ++i )
    for( int j = 0 ; i + j < n && j < (int)b.sz ; ++j ) c[i + j] = ( c[i + j] + a[i] * b[j] ) % NMOD;
  return c;
}
signed main(){
  // det / mat_inv
  for( int t = 0 ; t < 400 ; ++t ){
    int n = rnd(1, 6);
    vector<vector<int>> a(n, vector<int>(n));
    for( auto &r : a ) for( auto &x : r ) x = rnd(0, 2) ? rnd(0, Mod - 1) : rnd(0, 2);
    if( n > 1 && rnd(0, 3) == 0 ) a[rnd(0, n - 1)] = a[0];
    int d = det(a);
    assert(d == brute_det(a));
    auto b = a;
    bool ok = mat_inv(b);
    assert(ok == ( d != 0 ));
    if( ok ){
      for( int i = 0 ; i < n ; ++i ) for( int j = 0 ; j < n ; ++j ){
        int s = 0;
        for( int k = 0 ; k < n ; ++k ) s = ( s + a[i][k] * b[k][j] ) % Mod;
        assert(s == ( i == j ));
      }
    }
  }
  // lagrange
  for( int t = 0 ; t < 400 ; ++t ){
    int n = rnd(1, 30);
    vector<int> c(n), y(n);
    for( auto &x : c ) x = rnd(0, Mod - 1);
    auto f = [&]( int x ){
      int v = 0;
      for( int i = n - 1 ; i >= 0 ; --i ) v = ( v * ( ( x % Mod + Mod ) % Mod ) + c[i] ) % Mod;
      return v;
    };
    for( int i = 0 ; i < n ; ++i ) y[i] = f(i);
    int x = rnd(0, 3) ? rnd(-1e18, 1e18) : rnd(0, n + 3);
    assert(lagrange(y, x) == f(x));
  }
  // sqrt_mod
  for( int p : {3LL, 5LL, 7LL, 13LL, 17LL, 97LL, 998244353LL, 1000000007LL, 1000000009LL, 2013265921LL} ){
    for( int t = 0 ; t < 300 ; ++t ){
      int a = rnd(0, p - 1), x = sqrt_mod(a, p);
      if( x == -1 ) assert(a != 0 && ksm(a, ( p - 1 ) / 2, p) == p - 1);
      else assert(x * x % p == a);
      int y = rnd(0, p - 1), r = sqrt_mod(y * y % p, p);
      assert(r != -1 && r * r % p == y * y % p);
    }
  }
  // subset convolution
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(0, 6), N = 1LL << n;
    vector<int> a(N), b(N);
    for( auto &x : a ) x = rnd(-50, 50);
    for( auto &x : b ) x = rnd(-50, 50);
    auto c = subset_conv(a, b, n);
    for( int S = 0 ; S < N ; ++S ){
      int s = 0;
      for( int T = S ; ; T = ( T - 1 ) & S ){
        s += a[T] * b[S ^ T];
        if( !T ) break;
      }
      assert(c[S] == s);
    }
  }
  // poly inv / ln / exp
  for( int t = 0 ; t < 100 ; ++t ){
    int n = rnd(1, 70);
    vector<int> a(rnd(1, 80));
    for( auto &x : a ) x = rnd(0, NMOD - 1);
    if( !a[0] ) a[0] = 1;
    auto b = poly_inv(a, n);
    assert((int)b.sz == n);
    auto c = naive_mul(a, b, n);
    for( int i = 0 ; i < n ; ++i ) assert(c[i] == ( i == 0 ));
    a[0] = 1;
    auto l = poly_ln(a, n);
    assert((int)l.sz == n && l[0] == 0);
    vector<int> dl(n, 0), da(n, 0);
    for( int i = 1 ; i < n ; ++i ) dl[i - 1] = l[i] * i % NMOD;
    for( int i = 1 ; i < (int)a.sz && i <= n ; ++i ) da[i - 1] = a[i] * i % NMOD;
    auto lhs = naive_mul(dl, a, n - 1);
    for( int i = 0 ; i < n - 1 ; ++i ) assert(lhs[i] == da[i]);
    a[0] = 0;
    auto e = poly_exp(a, n);
    vector<int> be(n, 0);
    be[0] = 1;
    for( int i = 1 ; i < n ; ++i ){
      int s = 0;
      for( int j = 1 ; j <= i && j < (int)a.sz ; ++j ) s = ( s + j * a[j] % NMOD * be[i - j] ) % NMOD;
      be[i] = s * ksm(i, NMOD - 2, NMOD) % NMOD;
    }
    assert(e == be);
  }
  cout << "OK\n";
}
