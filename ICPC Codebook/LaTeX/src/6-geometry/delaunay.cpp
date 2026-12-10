// Time Complexity $O(N^2)$
// Must be used with @{hull3d} 3D Convex Hull
// Usage : auto t = delaunay(p); ( vector<pii>, n >= 4 )
// Triangles {a, b, c} counter-clockwise, no point is
//   strictly inside any circumcircle, |coord| <= 1e5
// Lift (x, y) to $(x, y, x^2 + y^2)$, the lower hull
//   faces ( normal z < 0 ) are the triangles
// No 3 collinear / 4 cocircular points ( perturb )
// Voronoi : join circumcenters of adjacent triangles
// Euclidean MST : MST of the $O(N)$ Delaunay edges
vector<array<int, 3>> delaunay( const vector<pii> &p ){
  vector<P3> q;
  for( auto [x, y] : p ) q.pb({x, y, x * x + y * y});
  vector<array<int, 3>> res;
  for( auto f : hull3d(q) ){
    if( f.q.z < 0 ) res.pb({f.a, f.c, f.b});
  }
  return res;
}
