#include "prelude.h"
#include "../src/6-geometry/point.cpp"
#include "../src/6-geometry/hull.cpp"
#include "../src/6-geometry/segline.cpp"
#include "../src/6-geometry/circle.cpp"
#include "../src/6-geometry/convex.cpp"
mt19937_64 rng(5);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
bool near( ld a, ld b, ld e = 1e-6 ){ return fabsl(a - b) < e; }
ld area( const vector<PT> &P ){
  ld s = 0;
  for( int i = 0, n = P.sz ; i < n ; ++i ) s += P[i] ^ P[( i + 1 ) % n];
  return fabsl(s) / 2;
}
vector<PT> rand_hull( int k, int c ){
  while( true ){
    vector<PT> p;
    for( int i = 0 ; i < k ; ++i ) p.pb(PT(rnd(-c, c), rnd(-c, c)));
    auto h = convex_hull(p);
    if( h.sz >= 3 ) return h;
  }
}
signed main(){
  // circle_line
  for( int t = 0 ; t < 3000 ; ++t ){
    PT o(rnd(-9, 9), rnd(-9, 9)), a(rnd(-9, 9), rnd(-9, 9)), b(rnd(-9, 9), rnd(-9, 9));
    if( a == b ) continue;
    ld r = rnd(1, 8);
    auto v = circle_line(o, r, a, b);
    ld dist = fabsl(( b - a ) ^ ( o - a )) / len(b - a);
    int want = dcmp(dist - r) < 0 ? 2 : dcmp(dist - r) == 0 ? 1 : 0;
    assert((int)v.sz == want);
    for( auto p : v ) assert(near(len(p - o), r) && near(( b - a ) ^ ( p - a ), 0));
  }
  // circle_circle
  for( int t = 0 ; t < 3000 ; ++t ){
    PT o1(rnd(-6, 6), rnd(-6, 6)), o2(rnd(-6, 6), rnd(-6, 6));
    ld r1 = rnd(1, 6), r2 = rnd(1, 6), d = len(o2 - o1);
    auto v = circle_circle(o1, r1, o2, r2);
    int want = 0;
    if( dcmp(d) != 0 ){
      if( dcmp(d - r1 - r2) > 0 || dcmp(d - fabsl(r1 - r2)) < 0 ) want = 0;
      else if( dcmp(d - r1 - r2) == 0 || dcmp(d - fabsl(r1 - r2)) == 0 ) want = 1;
      else want = 2;
    }
    assert((int)v.sz == want);
    for( auto p : v ) assert(near(len(p - o1), r1) && near(len(p - o2), r2));
  }
  // tangents
  for( int t = 0 ; t < 3000 ; ++t ){
    PT o(rnd(-9, 9), rnd(-9, 9)), p(rnd(-9, 9), rnd(-9, 9));
    ld r = rnd(1, 6), d = len(p - o);
    auto v = tangents(o, r, p);
    assert((int)v.sz == ( dcmp(d - r) > 0 ? 2 : dcmp(d - r) == 0 ? 1 : 0 ));
    for( auto q : v ) assert(near(len(q - o), r) && near(( q - o ) * ( q - p ), 0));
  }
  // circle_poly vs numeric slices
  for( int t = 0 ; t < 60 ; ++t ){
    auto P = rand_hull(rnd(3, 8), 10);
    PT o(rnd(-10, 10), rnd(-10, 10));
    ld r = rnd(1, 12), s = 0;
    int K = 20000;
    ld lo = o.x - r, hi = o.x + r, w = ( hi - lo ) / K;
    for( int i = 0 ; i < K ; ++i ){
      ld x = lo + ( i + 0.5 ) * w, h = sqrtl(max(( ld )0, r * r - ( x - o.x ) * ( x - o.x )));
      ld y1 = 1e18, y2 = -1e18;
      for( int j = 0, n = P.sz ; j < n ; ++j ){
        PT a = P[j], b = P[( j + 1 ) % n];
        if( a.x > b.x ) swap(a, b);
        if( x < a.x || x > b.x || a.x == b.x ) continue;
        ld y = a.y + ( b.y - a.y ) * ( x - a.x ) / ( b.x - a.x );
        y1 = min(y1, y), y2 = max(y2, y);
      }
      ld l = max(y1, o.y - h), u = min(y2, o.y + h);
      if( u > l ) s += ( u - l ) * w;
    }
    ld got = circle_poly(o, r, P);
    assert(fabsl(got - s) < 2e-2);
    reverse(ALL(P));
    assert(near(circle_poly(o, r, P), got));
  }
  // in_convex vs in_poly
  for( int t = 0 ; t < 2000 ; ++t ){
    auto P = rand_hull(rnd(3, 12), 6);
    for( int q = 0 ; q < 30 ; ++q ){
      PT p(rnd(-7, 7), rnd(-7, 7));
      assert(in_convex(P, p) == in_poly(P, p));
    }
  }
  // minkowski vs hull of all sums
  for( int t = 0 ; t < 2000 ; ++t ){
    auto A = rand_hull(rnd(3, 10), 8), B = rand_hull(rnd(3, 10), 8);
    vector<PT> all;
    for( auto a : A ) for( auto b : B ) all.pb(a + b);
    auto C = minkowski(A, B);
    assert(convex_hull(C) == convex_hull(all));
    assert(near(area(C), area(convex_hull(all))));
  }
  cout << "OK\n";
}
