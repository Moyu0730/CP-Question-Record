#include "prelude.h"
#include "../src/5-math/exgcd.cpp"
#include "../src/5-math/sieve.cpp"
#include "../src/5-math/modstruct.cpp"
#include "../src/5-math/crt.cpp"
#include "../src/5-math/ksm.cpp"
#include "../src/5-math/mmi.cpp"
#include "../src/5-math/comb.cpp"
#include "../src/5-math/phi.cpp"
#include "../src/5-math/matmul.cpp"
#include "../src/5-math/matexp.cpp"
#include "../src/5-math/millerrabin.cpp"
mt19937_64 rng(4);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
SIEVE sv; COMB cb;
bool slow_prime( int x ){
  if( x < 2 ) return false;
  for( int i = 2 ; i * i <= x ; ++i ) if( x % i == 0 ) return false;
  return true;
}
signed main(){
  for( int t = 0 ; t < 10000 ; ++t ){
    int a = rnd(-1e9, 1e9), b = rnd(-1e9, 1e9);
    auto [s, u, g] = exgcd(a, b);
    assert(s * a + u * b == g && abs(g) == __gcd(abs(a), abs(b)));
  }
  int N = 100000;
  sv.init(N);
  for( int x = 1 ; x <= 2000 ; ++x ){
    auto f = sv.factor(x);
    sort(ALL(f));
    vector<int> g;
    for( int d = 1 ; d <= x ; ++d ) if( x % d == 0 ) g.pb(d);
    assert(f == g);
    assert(sv.phi[x] == get_phi(x));
    int ph = 0;
    for( int k = 1 ; k <= x ; ++k ) ph += __gcd(k, x) == 1;
    assert(ph == sv.phi[x]);
    assert(sv.is_prime[x] == slow_prime(x));
  }
  for( int t = 0 ; t < 3000 ; ++t ){
    int x = rnd(1, 1e6);
    assert(is_prime(x) == slow_prime(x));
  }
  assert(is_prime(1000000007) && is_prime(998244353) && is_prime(1000000000000000003LL));
  assert(!is_prime(1000000007LL * 998244353) && is_prime(2305843009213693951LL));
  // mod struct
  M<int> a = 5, b = 3;
  assert(( a / b * b ).v == 5 && ( a ^ 10 ).v == ksm(5, 10, Mod) && ( -a ).v == Mod - 5);
  M<int>::MOD = 12;
  assert(M<int>(5).inv().v == 5);
  M<int>::MOD = Mod;
  // crt
  assert(crt({2, 3, 2}, {3, 5, 7}) == 23);
  for( int t = 0 ; t < 1000 ; ++t ){
    vector<int> md = {3, 5, 7, 11, 13, 17, 19, 23};
    int x = rnd(0, 3 * 5 * 7 * 11 * 13 * 17 * 19 * 23 - 1);
    vector<int> r;
    for( int m : md ) r.pb(x % m);
    assert(crt(r, md) == x);
  }
  for( int t = 0 ; t < 1000 ; ++t ){
    int x = rnd(1, Mod - 1);
    assert(x * mmi(x, Mod) % Mod == 1);
  }
  cb.init(1000);
  for( int n = 0 ; n <= 30 ; ++n ){
    int c = 1;
    for( int k = 0 ; k <= n ; ++k ){
      assert(cb.C(n, k) == c % Mod);
      c = c * ( n - k ) / ( k + 1 );
    }
  }
  assert(cb.C(5, 7) == 0 && cb.P(5, 2) == 20 && cb.H(3, 2) == 6);
  // fibonacci by matrix power
  vector<vector<int>> x = {{1, 1}, {1, 0}};
  mpow(x, 90);
  int f0 = 0, f1 = 1;
  for( int i = 0 ; i < 90 ; ++i ){ int f2 = ( f0 + f1 ) % Mod; f0 = f1; f1 = f2; }
  assert(x[0][1] == f0);
  cout << "OK\n";
}
