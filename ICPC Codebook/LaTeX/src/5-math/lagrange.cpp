// Time Complexity $O(N)$ (+ one inverse)
// Must be used with @{ksm} Digit Exponentiation
// Usage: int v = lagrange(y, x); // y[i] = f(i), i < N
// f has degree < N, returns f(x) mod Mod (prime)
// f(x) = sum y[i] * prod_{j != i} (x - j) / (i - j)
//   numerator: prefix * suffix products of (x - j),
//   denominator: i! * (N - 1 - i)! * (-1)^(N-1-i)
// Sum of powers: sum_{i=1..n} i^k has degree k + 1,
//   so y[0..k+1] are enough for any n
int lagrange( const vector<int> &y, int x ){
  int n = y.sz, res = 0;
  x = ( x % Mod + Mod ) % Mod;
  vector<int> pre(n + 1, 1), suf(n + 1, 1), fac(n, 1), ifac(n);
  for( int i = 0 ; i < n ; ++i ){
    pre[i + 1] = pre[i] * ( ( x - i % Mod + Mod ) % Mod ) % Mod;
  }
  for( int i = n - 1 ; i >= 0 ; --i ){
    suf[i] = suf[i + 1] * ( ( x - i % Mod + Mod ) % Mod ) % Mod;
  }
  for( int i = 1 ; i < n ; ++i ) fac[i] = fac[i - 1] * i % Mod;
  ifac[n - 1] = ksm(fac[n - 1], Mod - 2, Mod);
  for( int i = n - 1 ; i ; --i ) ifac[i - 1] = ifac[i] * i % Mod;
  for( int i = 0 ; i < n ; ++i ){
    int t = y[i] % Mod * pre[i] % Mod * suf[i + 1] % Mod
            * ifac[i] % Mod * ifac[n - 1 - i] % Mod;
    res = ( res + ( ( n - 1 - i ) & 1 ? Mod - t : t ) ) % Mod;
  }
  return res;
}
