// Time Complexity $O(\sqrt{N})$
// Usage : int p = get_phi(x);
// phi(n) = # of 1 <= k <= n with gcd(k, n) == 1
// phi(n) = n * prod ( 1 - 1 / p ) over primes p | n
// $\varphi (p)=p-1$, $\varphi (p^k)=p^k-p^{k-1}$
// phi is multiplicative : phi(ab) = phi(a)phi(b)
//   when gcd(a, b) == 1
// Sum of phi(d) over all d | n equals n
// Phi of 1..n at once : @{sieve} Linear Sieve
int get_phi( int x ){
  int res = x;
  for( int i = 2 ; i * i <= x ; ++i ){
    if( x % i == 0 ){
      res = res / i * ( i - 1 );
      while( x % i == 0 ) x /= i;
    }
  }
  if( x > 1 ) res = res / x * ( x - 1 );
  return res;
}
