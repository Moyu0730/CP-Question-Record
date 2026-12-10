// Time Complexity $O(N\log N)$
// Must be used with @{ksm} Digit Exponentiation
// Usage : vector<int> c = ntt_mul(a, b); ( mod NMOD )
// Exact convolution mod a prime p = c * 2^k + 1 :
//   998244353 = 119 * 2^23 + 1, root 3, length <= 2^23
//   167772161 = 5 * 2^25 + 1, 469762049 = 7 * 2^26 + 1,
//   both root 3 ( 3 mods + CRT for any mod / big values )
// Values must be in [0, NMOD)
// Polynomial inverse / ln / exp build on this ( Newton )
const int NMOD = 998244353, NG = 3;
void ntt( vector<int> &a, bool inv ){
  int n = a.sz;
  for( int i = 1, j = 0 ; i < n ; ++i ){
    int bit = n >> 1;
    for( ; j & bit ; bit >>= 1 ) j ^= bit;
    j ^= bit;
    if( i < j ) swap(a[i], a[j]);
  }
  for( int len = 2 ; len <= n ; len <<= 1 ){
    int h = len / 2;
    int w = ksm(NG, ( NMOD - 1 ) / len, NMOD);
    if( inv ) w = ksm(w, NMOD - 2, NMOD);
    for( int i = 0 ; i < n ; i += len ){
      int wn = 1;
      for( int j = 0 ; j < h ; ++j ){
        int u = a[i + j], v = a[i + j + h] * wn % NMOD;
        a[i + j] = u + v < NMOD ? u + v : u + v - NMOD;
        a[i + j + h] = u - v >= 0 ? u - v : u - v + NMOD;
        wn = wn * w % NMOD;
      }
    }
  }
  if( inv ){
    int ni = ksm(n, NMOD - 2, NMOD);
    for( auto &x : a ) x = x * ni % NMOD;
  }
}
vector<int> ntt_mul( vector<int> a, vector<int> b ){
  if( a.empty() || b.empty() ) return {};
  int need = a.sz + b.sz - 1, n = 1;
  while( n < need ) n <<= 1;
  a.rz(n), b.rz(n);
  ntt(a, false), ntt(b, false);
  for( int i = 0 ; i < n ; ++i ) ( a[i] *= b[i] ) %= NMOD;
  ntt(a, true);
  a.rz(need);
  return a;
}
