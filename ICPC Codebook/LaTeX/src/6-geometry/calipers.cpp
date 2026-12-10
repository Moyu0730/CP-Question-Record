// Time Complexity $O(N)$ after the hull
// Must be used with @{hull} Convex Hull
// Usage : auto [d2, w] = calipers(convex_hull(p));
// d2 : squared diameter ( farthest pair ),
//   w : min width ( narrowest strip ), needs h.sz >= 3
//   ( 2 points : d2 = |a - b|^2, w = 0 )
// For edge h[i]h[i+1], move j while the triangle
//   grows, h[j] is the farthest point ( antipodal )
// Same loop : max triangle, min area / perimeter
//   bounding rectangle ( track 4 pointers )
pair<ld, ld> calipers( const vector<Pt> &h ){
  int n = h.sz;
  ld d2 = 0, w = 1e30;
  for( int i = 0, j = 1 ; i < n ; ++i ){
    Pt a = h[i], b = h[( i + 1 ) % n];
    auto area = [&]( int k ){
      return cross(a, b, h[k % n]);
    };
    while( dcmp(area(j + 1) - area(j)) > 0 ) ++j;
    Pt c = h[j % n];
    d2 = max({d2, ( a - c ) * ( a - c ),
                  ( b - c ) * ( b - c )});
    w = min(w, area(j) / sqrtl(( b - a ) * ( b - a )));
  }
  return {d2, w};
}
