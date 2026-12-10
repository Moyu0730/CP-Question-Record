// Time Complexity $O(N)$ expected ( random order )
// Must be used with @{point} 2D Point
// Usage : auto [o, r] = mec(p); ( center, radius )
// Incremental : if p[i] is outside, it lies on the
//   circle of p[0..i] ; then the same for p[j] and
//   p[k], 3 boundary points fix the circle
// circum : center of the circle through a, b, c
//   ( not collinear ), $R = |o - a|$
Pt circum( Pt a, Pt b, Pt c ){
  Pt u = b - a, v = c - a;
  ld d = 2 * ( u ^ v );
  ld x = ( v.y * ( u * u ) - u.y * ( v * v ) ) / d;
  ld y = ( u.x * ( v * v ) - v.x * ( u * u ) ) / d;
  return a + Pt(x, y);
}
pair<Pt, ld> mec( vector<Pt> p ){
  shuffle(ALL(p), mt19937(712));
  Pt o = p[0];
  ld r = 0;
  auto dis = [&]( Pt a ){
    return sqrtl(( a - o ) * ( a - o ));
  };
  auto out = [&]( Pt a ){ return dcmp(dis(a) - r) > 0; };
  for( int i = 1 ; i < (int)p.sz ; ++i ){
    if( !out(p[i]) ) continue;
    o = p[i], r = 0;
    for( int j = 0 ; j < i ; ++j ){
      if( !out(p[j]) ) continue;
      o = ( p[i] + p[j] ) / 2, r = dis(p[i]);
      for( int k = 0 ; k < j ; ++k ){
        if( !out(p[k]) ) continue;
        o = circum(p[i], p[j], p[k]), r = dis(p[i]);
      }
    }
  }
  return {o, r};
}
