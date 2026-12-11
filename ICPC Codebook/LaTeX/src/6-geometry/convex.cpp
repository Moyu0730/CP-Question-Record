// Time Complexity $O(\log N)$ in_convex, $O(N+M)$ minkowski
// Must be used with @{point} 2D Point
// Usage: int s = in_convex(P, p); auto C = minkowski(A, B);
// Polygons are convex, ccw, no three points collinear
// in_convex: 1 inside, 0 on the border, -1 outside,
//   binary search the wedge P[0], P[l], P[l + 1]
// minkowski: { a + b }, start both at the lowest point,
//   merge the edges by angle (N + M points at most)
// Distance of two convex polygons: dist of 0 to
//   minkowski(A, -B), collision iff 0 is inside
int in_convex( const vector<PT> &P, PT p ){
  int n = P.sz, l = 1, r = n - 1;
  auto side = [&]( PT a, PT b ){
    return dcmp(( b - a ) ^ ( p - a ));
  };
  if( side(P[0], P[1]) < 0 ) return -1;
  if( side(P[0], P[n - 1]) > 0 ) return -1;
  while( r - l > 1 ){
    int m = ( l + r ) / 2;
    if( side(P[0], P[m]) >= 0 ) l = m;
    else r = m;
  }
  int s = side(P[l], P[l + 1]);
  if( s < 0 ) return -1;
  if( s == 0 ) return 0;
  if( l == 1 && side(P[0], P[1]) == 0 ) return 0;
  if( l + 1 == n - 1 && side(P[0], P[n - 1]) == 0 ) return 0;
  return 1;
}
vector<PT> minkowski( vector<PT> A, vector<PT> B ){
  auto fix = []( vector<PT> &P ){
    auto low = []( PT a, PT b ){
      return make_pair(a.y, a.x) < make_pair(b.y, b.x);
    };
    rotate(P.begin(), min_element(ALL(P), low), P.end());
    P.pb(P[0]), P.pb(P[1]);
  };
  fix(A), fix(B);
  int n = A.sz - 2, m = B.sz - 2, i = 0, j = 0;
  vector<PT> res;
  while( i < n || j < m ){
    res.pb(A[i] + B[j]);
    ld c = ( A[i + 1] - A[i] ) ^ ( B[j + 1] - B[j] );
    if( c >= 0 && i < n ) ++i;
    if( c <= 0 && j < m ) ++j;
  }
  return res;
}
