// Time Complexity $O(N\log N)$
// Must be used with @{point} 2D Point, @{segline}
// Usage : vector<Pt> poly = half_plane(L);
// L[i] = {p, v} keeps the left side of line p + t v,
//   i.e. ( v ^ ( x - p ) ) > 0
// Returns the intersection counter-clockwise, empty
//   if it is empty or has area 0
// Always add a big box ( 4 planes ) first, it also
//   makes the opposite parallel check below valid
// Polygon kernel ( sees the whole polygon ) : each
//   edge of the CCW polygon is one plane
// Sort by angle, keep a deque of planes, pop the
//   ends whose corner is outside the new plane
struct HP {
  Pt p, v;
  ld ang;
};
vector<Pt> half_plane( vector<HP> L ){
  for( auto &l : L ) l.ang = atan2l(l.v.y, l.v.x);
  sort(ALL(L), []( const HP &a, const HP &b ){
    return a.ang < b.ang;
  });
  auto in = []( const HP &l, Pt x ){
    return dcmp(l.v ^ ( x - l.p )) > 0;
  };
  auto cut = []( const HP &a, const HP &b ){
    return line_inter(a.p, a.p + a.v, b.p, b.p + b.v);
  };
  int n = L.sz, h = 0, t = 0;
  vector<HP> q(n);
  vector<Pt> p(n);
  q[0] = L[0];
  for( int i = 1 ; i < n ; ++i ){
    while( h < t && !in(L[i], p[t - 1]) ) --t;
    while( h < t && !in(L[i], p[h]) ) ++h;
    Pt a = q[t].v, b = L[i].v; // opposite : empty
    if( dcmp(a ^ b) == 0 && a * b < 0 ) return {};
    q[++t] = L[i];
    if( dcmp(q[t].ang - q[t - 1].ang) == 0 ){
      --t; // parallel : keep the inner one
      if( in(q[t], L[i].p) ) q[t] = L[i];
    }
    if( h < t ) p[t - 1] = cut(q[t - 1], q[t]);
  }
  while( h < t && !in(q[h], p[t - 1]) ) --t;
  while( h < t && !in(q[t], p[h]) ) ++h;
  if( t - h <= 1 ) return {};
  p[t] = cut(q[t], q[h]);
  return vector<Pt>(p.begin() + h, p.begin() + t + 1);
}
