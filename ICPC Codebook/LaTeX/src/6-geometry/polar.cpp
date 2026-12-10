// Time Complexity $O(N\log N)$
// Must be used with @{point} 2D Point
// Usage : sort(ALL(p), polar_cmp);
// Sort by angle in $[0,2\pi)$, counter-clockwise
//   starting from the +x axis
// half(a) : 0 if angle in $[0,\pi)$, 1 if in $[\pi ,2\pi)$
// Origin has no angle, remove it first
// Same angle : closer point first
// Around center o : sort p[i] - o instead
// atan2l(y, x) is simpler but less precise
int half( Pt a ){
  if( dcmp(a.y) != 0 ) return dcmp(a.y) < 0;
  return dcmp(a.x) < 0;
}
bool polar_cmp( Pt a, Pt b ){
  if( half(a) != half(b) ) return half(a) < half(b);
  int c = dcmp(a ^ b);
  if( c != 0 ) return c > 0;
  return a * a < b * b;
}
