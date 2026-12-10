// Time Complexity $O(T\log C)$, T = one DP without k
// Usage : int best = aliens(k, -C, C);
//   write calc(lam) for the problem ( example below )
// Exactly k items, maximize f(k), f concave in k
//   ( f(k + 1) - f(k) non-increasing, integer )
// calc(lam) : best of value - lam * count with the
//   SMALLEST count on ties, returns {best, count}
// Smallest lam with count <= k : f(k) = best + lam * k
// Min version ( f convex ) : value + lam * count,
//   or negate all values
// Range : C > max |f(k + 1) - f(k)|, lam < 0 forces
//   more items when items can hurt
int n, a[MAXN];
pii calc( int lam ){ // k disjoint subarrays, max sum
  pii in = {-MEMLLINF, 0}, out = {0, 0}; // ( v, -cnt )
  for( int i = 1 ; i <= n ; ++i ){
    pii st = {out.F + a[i] - lam, out.S - 1};
    in = max(st, pii(in.F + a[i], in.S));
    out = max(out, in);
  }
  return {out.F, -out.S};
}
int aliens( int k, int lo, int hi ){
  while( lo < hi ){
    int mid = lo + ( hi - lo ) / 2;
    if( calc(mid).S <= k ) hi = mid;
    else lo = mid + 1;
  }
  return calc(lo).F + lo * k;
}
