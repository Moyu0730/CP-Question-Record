// Time Complexity $O(N)$ build, $O(1)$ query
// Must be used with @{ksm} Digit Exponentiation
// Usage : COMB cb; cb.init(n); ( n < MAXC )
// Declare as global, Memory : 2 arrays of MAXC
// Mod must be prime and > n ( Fermat inverse )
// $C(n,k)=n!/\left(k!(n-k)!\right)$, 0 if k < 0 or k > n
// $P(n,k)=n!/(n-k)!$, $H(n,k)=C(n+k-1,k)$
// Lucas ( n >= p ) : C(n, k) = C(n % p, k % p)
//                   * C(n / p, k / p) % p
// No prime mod : Pascal $O(N^2)$
//   C[i][j] = C[i - 1][j - 1] + C[i - 1][j]
struct COMB {
  static const int MAXC = 2e6 + 5;
  int fac[MAXC], inv[MAXC];
  void init( int n ){
    fac[0] = 1;
    for( int i = 1 ; i <= n ; ++i ){
      fac[i] = fac[i - 1] * i % Mod;
    }
    inv[n] = ksm(fac[n], Mod - 2, Mod);
    for( int i = n ; i > 0 ; --i ){
      inv[i - 1] = inv[i] * i % Mod;
    }
  }
  int C( int n, int k ){
    if( k < 0 || k > n ) return 0;
    return fac[n] * inv[k] % Mod * inv[n - k] % Mod;
  }
  int P( int n, int k ){
    if( k < 0 || k > n ) return 0;
    return fac[n] * inv[n - k] % Mod;
  }
  int H( int n, int k ){ return C(n + k - 1, k); }
};
