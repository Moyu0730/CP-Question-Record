// Time Complexity $O(|S|)$ build, $O(1)$ per query
// Usage: RHASH hs; hs.init(s); hs.get(l, r);
// Equal hash ⮕ equal string with high probability
// Anti-hack: random p, or two mods (pair of hashes)
// Compare two strings: build both with the same P, Q
struct RHASH {
  static const int P = 75577, Q = 1e9 + 7;
  vector<int> hsh, pw;
  void init( const string &s ){
    int len = s.sz;
    hsh.as(len + 1, 0);
    pw.as(len + 1, 1);
    for( int i = 1 ; i <= len ; ++i ){
      hsh[i] = ( hsh[i - 1] * P + s[i - 1] ) % Q;
      pw[i] = pw[i - 1] * P % Q;
    } }
  // Hash of s[l..r], 0-based inclusive
  int get( int l, int r ){
    int res = hsh[r + 1] - hsh[l] * pw[r - l + 1] % Q;
    res %= Q;
    return res < 0 ? res + Q : res;
  } };
