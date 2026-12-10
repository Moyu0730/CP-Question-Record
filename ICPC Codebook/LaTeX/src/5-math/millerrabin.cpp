// Time Complexity $O(K\log N)$
// Must be used with @{modstruct} Mod Struct
//   ( M<int>::MOD is restored after the test )
// Usage : bool p = is_prime(x); ( x < 2^63 )
// 7 bases ( 2, 325, ... ) are enough for 64-bit
// Large factorization : @{pollard} Pollard Rho
// Deterministic for x < $2^{64}$
bool is_prime( int x ){
  if( x < 2 || x % 2 == 0 ) return x == 2;
  int tmp = M<int>::MOD;
  M<int>::MOD = x;
  int s = __builtin_ctzll(x - 1);
  bool res = true;
  for( int a : {2, 325, 9375, 28178, 450775,
                9780504, 1795265022} ){
    M<int> y = M<int>(a) ^ ( ( x - 1 ) >> s );
    int i = 0;
    while( i < s && ( y + 1 ).v > 2 ) y *= y, i++;
    if( i && y != -1 ){ res = false; break; }
  }
  M<int>::MOD = tmp;
  return res;
}
