// Time Complexity $O(1)$, in_poly $O(N)$
// Must be used with @{point} 2D Point
// Usage : bool b = seg_inter(a, b, c, d);
//         Pt x = line_inter(a, b, c, d);
// on_seg : p on segment ab ( endpoints included )
// seg_inter : segments ab and cd share a point
// line_inter : lines ab and cd, check not parallel
//   first : dcmp(( b - a ) ^ ( d - c )) != 0
// proj : foot of the perpendicular from p to line ab
// dist_seg : distance from p to segment ab, line ab :
//   |( b - a ) ^ ( p - a )| / len(b - a)
// in_poly : 1 inside, 0 on the border, -1 outside,
//   any simple polygon ( ray casting to +x )
bool on_seg( Pt p, Pt a, Pt b ){
  return dcmp(( a - p ) ^ ( b - p )) == 0 &&
         dcmp(( a - p ) * ( b - p )) <= 0;
}
bool seg_inter( Pt a, Pt b, Pt c, Pt d ){
  int d1 = dcmp(( b - a ) ^ ( c - a ));
  int d2 = dcmp(( b - a ) ^ ( d - a ));
  int d3 = dcmp(( d - c ) ^ ( a - c ));
  int d4 = dcmp(( d - c ) ^ ( b - c ));
  if( d1 * d2 < 0 && d3 * d4 < 0 ) return true;
  return on_seg(c, a, b) || on_seg(d, a, b) ||
         on_seg(a, c, d) || on_seg(b, c, d);
}
Pt line_inter( Pt a, Pt b, Pt c, Pt d ){
  ld t = ( ( c - a ) ^ ( d - c ) ) /
         ( ( b - a ) ^ ( d - c ) );
  return a + ( b - a ) * t;
}
Pt proj( Pt p, Pt a, Pt b ){
  Pt v = b - a;
  return a + v * ( ( ( p - a ) * v ) / ( v * v ) );
}
ld len( Pt a ){ return sqrtl(a * a); }
ld dist_seg( Pt p, Pt a, Pt b ){
  if( dcmp(( p - a ) * ( b - a )) < 0 ) return len(p - a);
  if( dcmp(( p - b ) * ( a - b )) < 0 ) return len(p - b);
  return fabsl(( b - a ) ^ ( p - a )) / len(b - a);
}
int in_poly( const vector<Pt> &P, Pt p ){
  int n = P.sz, in = 0;
  for( int i = 0 ; i < n ; ++i ){
    Pt a = P[i], b = P[( i + 1 ) % n];
    if( on_seg(p, a, b) ) return 0;
    if( a.y > b.y ) swap(a, b);
    if( dcmp(a.y - p.y) <= 0 && dcmp(b.y - p.y) > 0 &&
        dcmp(( a - p ) ^ ( b - p )) > 0 ) in ^= 1;
  }
  return in ? 1 : -1;
}
