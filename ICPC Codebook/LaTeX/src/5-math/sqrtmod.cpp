// Time Complexity $O(\log^2 P)$
// Must be used with @{ksm} Digit Exponentiation
// Usage: int x = sqrt_mod(a, p); // x * x = a (mod p)
// p is an odd prime < 3e9, -1 if a is not a square,
//   the other root is p - x
// Euler: a is a square iff a^((p-1)/2) = 1 (a != 0)
// Tonelli-Shanks: p - 1 = q * 2^s, z a non-square,
//   fix r = a^((q+1)/2) until t = a^q becomes 1
int sqrt_mod( int a, int p ){
  a %= p;
  if( a == 0 || p == 2 ) return a;
  if( ksm(a, ( p - 1 ) / 2, p) != 1 ) return -1;
  int s = 0, q = p - 1, z = 2;
  while( q % 2 == 0 ) q /= 2, ++s;
  while( ksm(z, ( p - 1 ) / 2, p) != p - 1 ) ++z;
  int m = s, c = ksm(z, q, p), t = ksm(a, q, p);
  int r = ksm(a, ( q + 1 ) / 2, p);
  while( t != 1 ){
    int i = 0, b = c;
    for( int x = t ; x != 1 ; x = x * x % p ) ++i;
    for( int j = 0 ; j < m - i - 1 ; ++j ) b = b * b % p;
    m = i, c = b * b % p, t = t * c % p, r = r * b % p;
  }
  return r;
}
