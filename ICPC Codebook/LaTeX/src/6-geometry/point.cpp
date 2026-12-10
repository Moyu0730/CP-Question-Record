// Usage : Pt a(1, 2), b(3, 4); ld d = a * b, c = a ^ b;
// a * b : dot product   = |a||b| cos(theta)
// a ^ b : cross product = $|a||b|\sin (\theta)$
// a ^ b > 0 : b is counter-clockwise of a
// a ^ b == 0 : a and b are collinear
// Use dcmp() instead of == / < for floating point
// Length : sqrt(a * a), Angle : atan2(y, x)
// Distance : sqrt(( a - b ) * ( a - b ))
// Triangle area : |( a - o ) ^ ( b - o )| / 2
// Polygon area ( shoelace ) :
//   sum of p[i] ^ p[i + 1], take abs, divide by 2
// Rotate by t : ( x cos t - y sin t,
//                 x sin t + y cos t )
// Segment intersection : straddle test with
//   cross products on both segments
// Point p on segment ab : ( a - p ) ^ ( b - p ) == 0
//   and ( a - p ) * ( b - p ) <= 0
using ld = long double;
const ld eps = 1e-8;
int dcmp( ld x ){
  if( abs(x) < eps ) return 0;
  return x < 0 ? -1 : 1;
}
struct Pt {
  ld x, y;
  Pt( ld _x = 0, ld _y = 0 ) : x(_x), y(_y) {}
  Pt operator+( const Pt &a ) const {
    return Pt(x + a.x, y + a.y);
  }
  Pt operator-( const Pt &a ) const {
    return Pt(x - a.x, y - a.y);
  }
  Pt operator*( const ld &a ) const {
    return Pt(x * a, y * a);
  }
  Pt operator/( const ld &a ) const {
    return Pt(x / a, y / a);
  }
  ld operator*( const Pt &a ) const { // Dot
    return x * a.x + y * a.y;
  }
  ld operator^( const Pt &a ) const { // Cross
    return x * a.y - y * a.x;
  }
  bool operator<( const Pt &a ) const {
    return dcmp(x - a.x) < 0 ||
         ( dcmp(x - a.x) == 0 && dcmp(y - a.y) < 0 );
  }
  bool operator==( const Pt &a ) const {
    return dcmp(x - a.x) == 0 && dcmp(y - a.y) == 0;
  }
};
