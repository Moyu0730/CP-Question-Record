// Time Complexity $O(1)$, inv() and / are $O(\log MOD)$
// Must be used with @{exgcd} Extended GCD
// Usage : M<int> a = 5; ( MOD set below )
// M<int>::MOD can be changed at runtime
// Use .v to read the value, ^ is power not xor
template<tpn T> struct M {
  static T MOD;
  T v;
  M( T x = 0 ){
    v = ( -MOD <= x && x < MOD ) ? x : x % MOD;
    if( v < 0 ) v += MOD;
  }
  explicit operator T() const { return v; }
  bool operator==( const M &b ) const {
    return v == b.v;
  }
  bool operator!=( const M &b ) const {
    return v != b.v;
  }
  M operator-() const { return M(-v); }
  M operator+( const M &b ) const { return M(v + b.v); }
  M operator-( const M &b ) const { return M(v - b.v); }
  M operator*( const M &b ) const {
    return M((__int128)v * b.v % MOD);
  }
  M operator/( const M &b ) const {
    return *this * b.inv();
  }
  M inv() const { // any MOD with gcd(v, MOD) == 1
    auto [p, unused, g] = exgcd(v, MOD);
    assert(g == 1);
    return M(p);
  }
  friend M operator^( M a, int b ){
    M res(1);
    for( ; b ; b >>= 1, a *= a ) if( b & 1 ) res *= a;
    return res;
  }
  friend M& operator+=( M &a, const M &b ){
    return a = a + b;
  }
  friend M& operator-=( M &a, const M &b ){
    return a = a - b;
  }
  friend M& operator*=( M &a, const M &b ){
    return a = a * b;
  }
  friend M& operator/=( M &a, const M &b ){
    return a = a / b;
  }
};
template<> int M<int>::MOD = 1000000007;
