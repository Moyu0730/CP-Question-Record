// Time Complexity $O(N\log N)$
// Must be used with @{point} 2D Point
// Usage : vector<Pt> h = convex_hull(p);
// Keep collinear points : change <= 0 to < 0 ( both )
// Area : shoelace on h, perimeter : sum of |h[i+1]-h[i]|
// Counter-clockwise, collinear points removed
ld cross( Pt o, Pt a, Pt b ){
  return ( a - o ) ^ ( b - o );
}
vector<Pt> convex_hull( vector<Pt> pt ){
  sort(ALL(pt));
  pt.erase(unique(ALL(pt)), pt.end());
  if( pt.sz <= 2 ) return pt;
  int k = pt.sz, top = 0;
  vector<Pt> res(2 * k);
  // Lower Hull
  for( int i = 0 ; i < k ; ++i ){
    while( top >= 2 && dcmp(cross(res[top - 2],
           res[top - 1], pt[i])) <= 0 ) top--;
    res[top++] = pt[i];
  }
  // Upper Hull
  for( int i = k - 2, t = top + 1 ; i >= 0 ; --i ){
    while( top >= t && dcmp(cross(res[top - 2],
           res[top - 1], pt[i])) <= 0 ) top--;
    res[top++] = pt[i];
  }
  res.rz(top - 1);
  return res;
}
