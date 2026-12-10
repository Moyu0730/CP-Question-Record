// Time Complexity $O(N\log N)$
// Usage : vector<int> c = multiply(a, b);
//   c[k] = sum of a[i] * b[k - i], |c| = |a| + |b| - 1
// Exact while every |c[k]| < ~1e14 ( double rounding )
// Big numbers : digits as coefficients, then carry
// Mod 1e9 + 7 : split a = a1 * 2^15 + a0 ( 4 products )
//   or 3 NTT mods + CRT ( @{ntt} )
// Roots are computed directly ( not w *= wl ) so the
//   error does not grow with N
typedef complex<double> CD;
void fft( vector<CD> &a, bool inv ){
  int n = a.sz;
  for( int i = 1, j = 0 ; i < n ; ++i ){
    int bit = n >> 1;
    for( ; j & bit ; bit >>= 1 ) j ^= bit;
    j ^= bit;
    if( i < j ) swap(a[i], a[j]);
  }
  vector<CD> rt(n / 2);
  double ang = 2 * acos(-1.0) / n * ( inv ? -1 : 1 );
  for( int i = 0 ; i < n / 2 ; ++i ){
    rt[i] = polar(1.0, ang * i);
  }
  for( int len = 2 ; len <= n ; len <<= 1 ){
    int step = n / len, h = len / 2;
    for( int i = 0 ; i < n ; i += len ){
      for( int j = 0 ; j < h ; ++j ){
        CD u = a[i + j], v = a[i + j + h] * rt[j * step];
        a[i + j] = u + v, a[i + j + h] = u - v;
      }
    }
  }
  if( inv ) for( auto &x : a ) x /= n;
}
vector<int> multiply( const vector<int> &a,
                      const vector<int> &b ){
  if( a.empty() || b.empty() ) return {};
  int need = a.sz + b.sz - 1, n = 1;
  while( n < need ) n <<= 1;
  vector<CD> fa(ALL(a)), fb(ALL(b));
  fa.rz(n), fb.rz(n);
  fft(fa, false), fft(fb, false);
  for( int i = 0 ; i < n ; ++i ) fa[i] *= fb[i];
  fft(fa, true);
  vector<int> res(need);
  for( int i = 0 ; i < need ; ++i ){
    res[i] = llround(fa[i].real());
  }
  return res;
}
