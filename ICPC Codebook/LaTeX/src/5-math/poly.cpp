// Time Complexity $O(N\log N)$ each (mod 998244353)
// Must be used with @{ntt} NTT
// Usage: vector<int> b = poly_inv(a, n); // first n terms
// poly_inv: a * b = 1 mod x^n, needs a[0] != 0,
//   Newton: b = b * (2 - a * b), doubling the length
// poly_ln: ln a = integral of a' / a, needs a[0] = 1
// poly_exp: needs a[0] = 0, b = b * (1 - ln b + a)
// Power a^k (a[0] = 1): exp(k * ln a)
vector<int> poly_inv( const vector<int> &a, int n ){
  vector<int> b = {ksm(a[0], NMOD - 2, NMOD)};
  for( int k = 1 ; k < n ; k <<= 1 ){
    vector<int> f(a.begin(), a.begin() + min((int)a.sz, 2 * k));
    vector<int> t = ntt_mul(ntt_mul(b, b), f);
    b.rz(2 * k);
    for( int i = 0 ; i < 2 * k ; ++i ){
      int v = i < (int)t.sz ? t[i] : 0;
      b[i] = ( 2 * b[i] - v + NMOD ) % NMOD;
    } }
  b.rz(n);
  return b;
}
vector<int> poly_ln( const vector<int> &a, int n ){
  vector<int> d(n, 0), res(n, 0);
  for( int i = 1 ; i < min((int)a.sz, n + 1) ; ++i ){
    d[i - 1] = a[i] * i % NMOD;
  }
  vector<int> t = ntt_mul(d, poly_inv(a, n));
  for( int i = 1 ; i < n ; ++i ){
    res[i] = t[i - 1] * ksm(i, NMOD - 2, NMOD) % NMOD;
  }
  return res;
}
vector<int> poly_exp( const vector<int> &a, int n ){
  vector<int> b = {1};
  for( int k = 1 ; k < n ; k <<= 1 ){
    vector<int> t = poly_ln(b, 2 * k);
    for( int i = 0 ; i < 2 * k ; ++i ){
      int v = i < (int)a.sz ? a[i] : 0;
      t[i] = ( v - t[i] + NMOD ) % NMOD;
    }
    t[0] = ( t[0] + 1 ) % NMOD;
    b = ntt_mul(b, t), b.rz(2 * k);
  }
  b.rz(n);
  return b;
}
