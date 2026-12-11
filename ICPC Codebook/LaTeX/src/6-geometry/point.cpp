// Usage: PT a(1, 2), b(3, 4); ld d = a * b, c = a ^ b;
// a * b: dot product   = |a||b| cos(theta)
// a ^ b: cross product = $|a||b|\sin (\theta)$
// a ^ b > 0: b is counter-clockwise of a
// a ^ b == 0: a and b are collinear
// Use dcmp() instead of == / < for floating point
// Length: sqrt(a * a), Angle: atan2(y, x)
// Distance: sqrt((a - b) * (a - b))
// Triangle area: |(a - o) ^ (b - o)| / 2
// Polygon area (shoelace):
//   sum of p[i] ^ p[i + 1], take abs, divide by 2
// Rotate by t: (x cos t - y sin t,
//                x sin t + y cos t)
// Segment intersection: straddle test with
//   cross products on both segments
// Point p on segment ab: (a - p) ^ (b - p) == 0
//   and (a - p) * (b - p) <= 0
using ld = long double;
const ld EPS = 1e-8;
int dcmp( ld x ){
  if( abs(x) < EPS ) return 0;
  return x < 0 ? -1 : 1;
}
struct PT {
  ld x, y;
  PT( ld _x = 0, ld _y = 0 ) : x(_x), y(_y) {}
  PT operator+( const PT &a ) const {
    return PT(x + a.x, y + a.y);
  }
  PT operator-( const PT &a ) const {
    return PT(x - a.x, y - a.y);
  }
  PT operator*( const ld &a ) const {
    return PT(x * a, y * a);
  }
  PT operator/( const ld &a ) const {
    return PT(x / a, y / a);
  }
  ld operator*( const PT &a ) const { // Dot
    return x * a.x + y * a.y;
  }
  ld operator^( const PT &a ) const { // Cross
    return x * a.y - y * a.x;
  }
  bool operator<( const PT &a ) const {
    return dcmp(x - a.x) < 0 ||
         ( dcmp(x - a.x) == 0 && dcmp(y - a.y) < 0 );
  }
  bool operator==( const PT &a ) const {
    return dcmp(x - a.x) == 0 && dcmp(y - a.y) == 0;
  } };
