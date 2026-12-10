// Time Complexity $O(N\log N)$ SA, $O(N)$ LCP
// Usage : SUFFIX sf(s); sf.sa[i], sf.rk[i], sf.lcp[i]
// sa[i] : start of the i-th smallest suffix, sa[0] = n
//   is the empty suffix, rk : inverse of sa
// lcp[i] : LCP of suffixes sa[i - 1] and sa[i] ( Kasai )
// LCP of suffixes x, y : min of lcp over ranks
//   ( rk[x], rk[y] ], use @{sparse} Sparse Table
// Distinct substrings : n(n + 1)/2 - sum of lcp
// s must not contain '\0', chars < lim ( else remap )
// Doubling : sort by ( rank of [i, i + j), rank of
//   [i + j, i + 2j) ) with counting sort
struct SUFFIX {
  vector<int> sa, rk, lcp;
  SUFFIX( const string &s, int lim = 256 ){
    int n = s.sz + 1, k = 0;
    vector<int> x(ALL(s)), y(n), ws(max(n, lim));
    x.pb(0), sa = rk = lcp = y;
    iota(ALL(sa), 0);
    for( int j = 0, p = 0 ; p < n ; lim = p ){
      p = j, iota(ALL(y), n - j);
      for( int i = 0 ; i < n ; ++i ){
        if( sa[i] >= j ) y[p++] = sa[i] - j;
      }
      fill(ALL(ws), 0);
      for( int i = 0 ; i < n ; ++i ) ws[x[i]]++;
      for( int i = 1 ; i < lim ; ++i ) ws[i] += ws[i - 1];
      for( int i = n - 1 ; i >= 0 ; --i ){
        sa[--ws[x[y[i]]]] = y[i];
      }
      swap(x, y), p = 1, x[sa[0]] = 0;
      for( int i = 1 ; i < n ; ++i ){
        int a = sa[i - 1], b = sa[i];
        bool same = y[a] == y[b] && y[a + j] == y[b + j];
        x[b] = same ? p - 1 : p++;
      }
      j = max(1LL, j * 2);
    }
    for( int i = 0 ; i < n ; ++i ) rk[sa[i]] = i;
    for( int i = 0 ; i < n - 1 ; ++i ){
      int j = sa[rk[i] - 1];
      if( k ) k--;
      while( s[i + k] == s[j + k] ) k++;
      lcp[rk[i]] = k;
    }
  }
};
