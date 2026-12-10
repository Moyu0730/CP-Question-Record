// Time Complexity $O(N/w)$ ( w = 64 )
// Usage : bitset<MAXB> b; ( MAXB is a const )
//   e.g. const int MAXB = 1e5 + 5;
// Index 0 is the lowest bit, Memory : MAXB / 8 B
// _Find_first / _Find_next are GCC only
b[i]; b.test(i);      // $O(1)$, test() checks range
b.set(i); b.reset(i); // $O(1)$, same as b[i] = 1 / 0
b.flip(i);            // $O(1)$ flip i-th bit
b.set(); b.reset();   // $O(N/w)$ all 1 / all 0
b.flip(); ~b;         // $O(N/w)$ flip all
b.count();            // $O(N/w)$ number of 1s
b.any(); b.none();    // $O(N/w)$ has a 1 / no 1
b.all();              // $O(N/w)$ all are 1
b.size();             // $O(1)$ returns MAXB
b & c; b | c; b ^ c;  // $O(N/w)$ also &= |= ^=
b << k; b >> k;       // $O(N/w)$ i ⮕ i + k / i - k
b == c; b != c;       // $O(N/w)$
b._Find_first();      // $O(N/w)$ first 1, or MAXB
b._Find_next(i);      // $O(N/w)$ first 1 > i, or MAXB
b.to_string();        // $O(N)$ bit 0 is the last char
b.to_ullong();        // throws if a bit >= 64 is 1
bitset<MAXB> d(s);    // string s, s.back() is bit 0
// Iterate set bits : $O(N/w+count)$
for( int i = b._Find_first() ; i < MAXB ;
     i = b._Find_next(i) ){
  // i is a set bit
}
// Subset Sum : $O(N\cdot S/w)$, dp[s] = reachable
bitset<MAXS> dp;
dp[0] = 1;
for( int i = 1 ; i <= n ; ++i ) dp |= dp << a[i];
// Bounded copies : split c into 1, 2, 4, ...
//   then same as 0/1 ( see @{knapbnd} )
// Transitive Closure : $O(N^3/w)$
for( int k = 0 ; k < n ; ++k )
  for( int i = 0 ; i < n ; ++i )
    if( r[i][k] ) r[i] |= r[k];
// Count Triangles : $O(M\cdot N/w)$
//   for each edge ( u, v ) :
//   res += ( adj[u] & adj[v] ).count(), res / 3
// b[i] out of range is UB, b.test(i) throws
// Size can not be a runtime n, use max bound
// About 64x faster than a bool array
