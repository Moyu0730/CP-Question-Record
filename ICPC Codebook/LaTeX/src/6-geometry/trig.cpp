// Must be used with @{point} 2D Point
// Usage : ld C = angle_C(a, b, c); ld S = heron(a, b, c);
// Formula : @{trigfunc}, @{sines}, @{cosines}
// Angles in radian, use sinl / cosl / atan2l
// acos / asin domain is $[-1,1]$, clamp first
const ld PI = acosl(-1);
ld to_rad( ld d ){ return d * PI / 180; }
ld to_deg( ld r ){ return r * 180 / PI; }
ld safe_acos( ld x ){
  return acosl(max(( ld )-1, min(( ld )1, x)));
}
// Angle C ( opposite side c ) from 3 sides
ld angle_C( ld a, ld b, ld c ){
  ld v = ( a * a + b * b - c * c ) / ( 2 * a * b );
  return safe_acos(v);
}
// Side c from a, b and angle C
ld side_C( ld a, ld b, ld C ){
  return sqrtl(a * a + b * b - 2 * a * b * cosl(C));
}
// Circumradius $R=a/(2\sin A)$
ld circum_R( ld a, ld A ){
  return a / ( 2 * sinl(A) );
}
// Area from 3 sides ( Heron ), $s=(a+b+c)/2$
ld heron( ld a, ld b, ld c ){
  ld s = ( a + b + c ) / 2;
  ld v = s * ( s - a ) * ( s - b ) * ( s - c );
  return sqrtl(max(( ld )0, v));
}
// Angle between vectors a, b in $[0,\pi ]$
ld vec_angle( Pt a, Pt b ){
  return atan2l(fabsl(a ^ b), a * b);
}
// Rotate p counter-clockwise by t around origin
Pt rot( Pt p, ld t ){
  ld c = cosl(t), s = sinl(t);
  return Pt(p.x * c - p.y * s, p.x * s + p.y * c);
}
