// Time Complexity $O(N^{1/4})$ expected per factor
// Must be used with @{millerrabin} Miller-Rabin
// Usage : vector<int> f = factorize(x); ( x < 2^63 )
//   prime factors sorted with repeats, 12 = {2, 2, 3}
// rho(n) : a non-trivial factor of composite n,
//   f(x) = x^2 + c walks into a cycle mod p ( birthday )
// 64 differences are multiplied before one gcd
// Divisor count / sum : group the equal primes
int rho( int n ){
  if( n % 2 == 0 ) return 2;
  static mt19937_64 gen(20260);
  while( true ){
    int c = gen() % ( n - 1 ) + 1, x = gen() % n;
    int y = x, d = 1;
    auto f = [&]( int v ){
      return (int)( ( (__int128)v * v + c ) % n );
    };
    while( d == 1 ){
      int q = 1, xs = x, ys = y;
      for( int i = 0 ; i < 64 ; ++i ){
        x = f(x), y = f(f(y));
        q = (__int128)q * abs(x - y) % n;
      }
      d = __gcd(q, n);
      if( d == n ){ // overshoot : redo one step at a time
        x = xs, y = ys, d = 1;
        while( d == 1 ){
          x = f(x), y = f(f(y)), d = __gcd(abs(x - y), n);
        }
      }
    }
    if( d != n ) return d;
  }
}
void factor( int n, vector<int> &res ){
  if( n == 1 ) return;
  if( is_prime(n) ){ res.pb(n); return; }
  int d = rho(n);
  factor(d, res), factor(n / d, res);
}
vector<int> factorize( int n ){
  vector<int> res;
  factor(n, res);
  sort(ALL(res));
  return res;
}
