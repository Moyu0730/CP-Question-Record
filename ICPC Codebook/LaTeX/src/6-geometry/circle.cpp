// Time Complexity $O(1)$, circle_poly $O(N)$
// Must be used with @{point} 2D Point
// Usage: vector<PT> v = circle_line(o, r, a, b);
// circle_line: points on line a b, 0 / 1 / 2 of them
// circle_circle: empty if apart, nested or same center
// tangents(o, r, p): touch points from p (p outside)
// circle_poly: area of circle and polygon overlap,
//   signed sum of circle and triangle (o, p[i], p[i+1])
// Common tangents of two circles: tangents from o2 to
//   circle (o1, r1 +- r2), then shift by r2
vector<PT> circle_line( PT o, ld r, PT a, PT b ){
  PT d = b - a, p = a + d * ( ( ( o - a ) * d ) / ( d * d ) );
  ld h2 = r * r - ( p - o ) * ( p - o );
  if( dcmp(h2) < 0 ) return {};
  if( dcmp(h2) == 0 ) return {p};
  PT v = d * sqrtl(h2 / ( d * d ));
  return {p - v, p + v};
}
vector<PT> circle_circle( PT o1, ld r1, PT o2, ld r2 ){
  PT d = o2 - o1;
  ld d2 = d * d;
  if( dcmp(d2) == 0 ) return {};
  ld a = ( d2 + r1 * r1 - r2 * r2 ) / ( 2 * d2 );
  ld h2 = r1 * r1 / d2 - a * a; // (h / |d|)^2
  if( dcmp(h2) < 0 ) return {};
  PT p = o1 + d * a;
  if( dcmp(h2) == 0 ) return {p};
  PT v = PT(-d.y, d.x) * sqrtl(h2);
  return {p - v, p + v};
}
vector<PT> tangents( PT o, ld r, PT p ){
  PT d = p - o;
  ld d2 = d * d, h2 = d2 - r * r;
  if( dcmp(h2) < 0 ) return {};
  if( dcmp(h2) == 0 ) return {p};
  PT m = o + d * ( r * r / d2 );
  PT v = PT(-d.y, d.x) * ( r * sqrtl(h2) / d2 );
  return {m - v, m + v};
}
ld circle_poly( PT o, ld r, const vector<PT> &P ){
  auto arg = []( PT p, PT q ){ return atan2l(p ^ q, p * q); };
  auto tri = [&]( PT p, PT q ){
    ld r2 = r * r / 2;
    PT d = q - p;
    ld dd = d * d, a = ( d * p ) / dd, b = ( p * p - r * r ) / dd;
    ld det = a * a - b;
    if( det <= 0 ) return arg(p, q) * r2;
    ld s = max(( ld )0, -a - sqrtl(det));
    ld t = min(( ld )1, -a + sqrtl(det));
    if( t < 0 || 1 <= s ) return arg(p, q) * r2;
    PT u = p + d * s, v = p + d * t;
    return arg(p, u) * r2 + ( u ^ v ) / 2 + arg(v, q) * r2;
  };
  ld res = 0;
  for( int i = 0, n = P.sz ; i < n ; ++i ){
    res += tri(P[i] - o, P[( i + 1 ) % n] - o);
  }
  return fabsl(res);
}
