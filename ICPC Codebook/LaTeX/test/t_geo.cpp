#include "prelude.h"
#include "../src/6-geometry/point.cpp"
#include "../src/6-geometry/hull.cpp"
#include "../src/6-geometry/segline.cpp"
#include "../src/6-geometry/halfplane.cpp"
#include "../src/6-geometry/closest.cpp"
#include "../src/6-geometry/mec.cpp"
#include "../src/6-geometry/calipers.cpp"
#include "../src/6-geometry/hull3d.cpp"
#include "../src/6-geometry/delaunay.cpp"
mt19937_64 rng(11);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
ld rndf( ld l, ld r ){ return uniform_real_distribution<ld>(l, r)(rng); }
int crs( int ax, int ay, int bx, int by ){ return ax * by - ay * bx; }
bool onseg_ex( pii p, pii a, pii b ){
  if( crs(a.F - p.F, a.S - p.S, b.F - p.F, b.S - p.S) ) return false;
  return ( a.F - p.F ) * ( b.F - p.F ) + ( a.S - p.S ) * ( b.S - p.S ) <= 0;
}
bool brute_inter( pii a, pii b, pii c, pii d ){
  int rx = b.F - a.F, ry = b.S - a.S, sx = d.F - c.F, sy = d.S - c.S;
  int den = crs(rx, ry, sx, sy), qx = c.F - a.F, qy = c.S - a.S;
  if( den ){
    int tn = crs(qx, qy, sx, sy), un = crs(qx, qy, rx, ry);
    if( den < 0 ) den = -den, tn = -tn, un = -un;
    return 0 <= tn && tn <= den && 0 <= un && un <= den;
  }
  return onseg_ex(a, c, d) || onseg_ex(b, c, d) || onseg_ex(c, a, b) || onseg_ex(d, a, b);
}
ld area( const vector<Pt> &p ){
  ld s = 0;
  for( int i = 0 ; i < (int)p.sz ; ++i ) s += p[i] ^ p[( i + 1 ) % p.sz];
  return s / 2;
}
vector<Pt> clip( const vector<Pt> &P, const HP &h ){
  vector<Pt> res;
  int n = P.sz;
  for( int i = 0 ; i < n ; ++i ){
    Pt a = P[i], b = P[( i + 1 ) % n];
    ld sa = h.v ^ ( a - h.p ), sb = h.v ^ ( b - h.p );
    if( sa >= 0 ) res.pb(a);
    if( ( sa > 0 && sb < 0 ) || ( sa < 0 && sb > 0 ) ) res.pb(a + ( b - a ) * ( sa / ( sa - sb ) ));
  }
  return res;
}
signed main(){
  // segments
  for( int t = 0 ; t < 200000 ; ++t ){
    pii a = {rnd(-4, 4), rnd(-4, 4)}, b = {rnd(-4, 4), rnd(-4, 4)}, c = {rnd(-4, 4), rnd(-4, 4)}, d = {rnd(-4, 4), rnd(-4, 4)};
    Pt A(a.F, a.S), B(b.F, b.S), C(c.F, c.S), D(d.F, d.S);
    assert(seg_inter(A, B, C, D) == brute_inter(a, b, c, d));
    if( dcmp(( B - A ) ^ ( D - C )) != 0 ){
      Pt x = line_inter(A, B, C, D);
      assert(dcmp(( B - A ) ^ ( x - A )) == 0 && dcmp(( D - C ) ^ ( x - C )) == 0);
    }
    if( !( A == B ) ){
      Pt x = proj(C, A, B);
      assert(dcmp(( C - x ) * ( B - A )) == 0 && dcmp(( B - A ) ^ ( x - A )) == 0);
      ld lo = 0, hi = 1;
      auto f = [&]( ld s ){ return len(A + ( B - A ) * s - C); };
      for( int it = 0 ; it < 200 ; ++it ){
        ld m1 = lo + ( hi - lo ) / 3, m2 = hi - ( hi - lo ) / 3;
        if( f(m1) < f(m2) ) hi = m2; else lo = m1;
      }
      assert(fabsl(dist_seg(C, A, B) - f(lo)) < 1e-6);
    }
  }
  // point in polygon : star polygon around origin
  for( int t = 0 ; t < 2000 ; ++t ){
    int n = rnd(3, 12);
    vector<Pt> P;
    set<ld> angs;
    while( (int)P.sz < n ){
      Pt q(rnd(-10, 10), rnd(-10, 10));
      if( dcmp(q.x) == 0 && dcmp(q.y) == 0 ) continue;
      ld a = atan2l(q.y, q.x);
      bool dup = false;
      for( ld x : angs ) dup |= fabsl(x - a) < 1e-9;
      if( dup ) continue;
      angs.insert(a); P.pb(q);
    }
    sort(ALL(P), []( Pt a, Pt b ){ return atan2l(a.y, a.x) < atan2l(b.y, b.x); });
    for( int q = 0 ; q < 50 ; ++q ){
      Pt p(rndf(-11, 11), rndf(-11, 11));
      bool border = false;
      for( int i = 0 ; i < n ; ++i ) border |= dist_seg(p, P[i], P[( i + 1 ) % n]) < 1e-6;
      if( border ) continue;
      ld w = 0;
      for( int i = 0 ; i < n ; ++i ){
        Pt a = P[i] - p, b = P[( i + 1 ) % n] - p;
        w += atan2l(a ^ b, a * b);
      }
      int ref = fabsl(w) > 1 ? 1 : -1;
      assert(in_poly(P, p) == ref);
    }
    for( int i = 0 ; i < n ; ++i ){
      assert(in_poly(P, P[i]) == 0);
      assert(in_poly(P, ( P[i] + P[( i + 1 ) % n] ) / 2) == 0);
    }
  }
  // half plane intersection vs clipping
  for( int t = 0 ; t < 20000 ; ++t ){
    int n = rnd(1, 8);
    vector<HP> L;
    vector<Pt> box = {Pt(-100, -100), Pt(100, -100), Pt(100, 100), Pt(-100, 100)};
    for( int i = 0 ; i < 4 ; ++i ) L.pb({box[i], box[( i + 1 ) % 4] - box[i], 0});
    for( int i = 0 ; i < n ; ++i ){
      Pt v(0, 0);
      while( dcmp(v.x) == 0 && dcmp(v.y) == 0 ) v = Pt(rnd(-5, 5), rnd(-5, 5));
      L.pb({Pt(rnd(-50, 50), rnd(-50, 50)), v, 0});
    }
    shuffle(ALL(L), rng);
    vector<Pt> ref = box;
    for( auto &h : L ) ref = clip(ref, h);
    ld ra = ref.sz >= 3 ? area(ref) : 0;
    vector<Pt> got = half_plane(L);
    ld ga = got.sz >= 3 ? area(got) : 0;
    assert(fabsl(ra - ga) < 1e-6);
    if( got.sz ) assert(ga > 0);
  }
  // closest pair
  for( int t = 0 ; t < 2000 ; ++t ){
    int n = rnd(2, 150), C = rnd(1, 1000);
    vector<Pt> p(n);
    for( auto &q : p ) q = Pt(rnd(-C, C), rnd(-C, C));
    ld best = 1e30;
    for( int i = 0 ; i < n ; ++i ) for( int j = i + 1 ; j < n ; ++j ) best = min(best, len(p[i] - p[j]));
    assert(fabsl(closest_pair(p) - best) < 1e-9);
  }
  // minimum enclosing circle
  for( int t = 0 ; t < 1000 ; ++t ){
    int n = rnd(1, 25);
    vector<Pt> p(n);
    for( auto &q : p ) q = Pt(rnd(-100, 100), rnd(-100, 100));
    auto [o, r] = mec(p);
    for( auto &q : p ) assert(len(q - o) <= r + 1e-6);
    ld best = n == 1 ? 0 : 1e30;
    auto ok = [&]( Pt c, ld rr ){ for( auto &q : p ) if( len(q - c) > rr + 1e-7 ) return false; return true; };
    for( int i = 0 ; i < n ; ++i ) for( int j = i + 1 ; j < n ; ++j ){
      Pt c = ( p[i] + p[j] ) / 2;
      if( ok(c, len(p[i] - c)) ) best = min(best, len(p[i] - c));
      for( int k = j + 1 ; k < n ; ++k ){
        if( dcmp(cross(p[i], p[j], p[k])) == 0 ) continue;
        Pt cc = circum(p[i], p[j], p[k]);
        if( ok(cc, len(p[i] - cc)) ) best = min(best, len(p[i] - cc));
      }
    }
    assert(fabsl(best - r) < 1e-6);
  }
  // rotating calipers
  for( int t = 0 ; t < 2000 ; ++t ){
    int n = rnd(3, 60), C = rnd(2, 1000);
    vector<Pt> p(n);
    for( auto &q : p ) q = Pt(rnd(-C, C), rnd(-C, C));
    auto h = convex_hull(p);
    if( h.sz < 3 ) continue;
    auto [d2, w] = calipers(h);
    ld bd = 0, bw = 1e30;
    for( auto &a : p ) for( auto &b : p ) bd = max(bd, ( a - b ) * ( a - b ));
    for( int i = 0 ; i < (int)h.sz ; ++i ){
      Pt a = h[i], b = h[( i + 1 ) % h.sz];
      ld mx = 0;
      for( auto &q : p ) mx = max(mx, fabsl(( b - a ) ^ ( q - a )) / len(b - a));
      bw = min(bw, mx);
    }
    assert(fabsl(d2 - bd) < 1e-6 && fabsl(w - bw) < 1e-6);
  }
  // 3D hull vs brute faces
  for( int t = 0 ; t < 500 ; ++t ){
    int n = rnd(4, 11);
    vector<P3> p(n);
    for( auto &q : p ) q = {rnd(-30, 30), rnd(-30, 30), rnd(-30, 30)};
    bool bad = false;
    for( int a = 0 ; a < n ; ++a ) for( int b = a + 1 ; b < n ; ++b ) for( int c = b + 1 ; c < n ; ++c ){
      P3 q = ( p[b] - p[a] ) ^ ( p[c] - p[a] );
      if( q.x == 0 && q.y == 0 && q.z == 0 ) bad = true;
      for( int d = c + 1 ; d < n ; ++d ) if( q * ( p[d] - p[a] ) == 0 ) bad = true;
    }
    if( bad ){ --t; continue; }
    set<array<int, 3>> ref, got;
    for( int a = 0 ; a < n ; ++a ) for( int b = a + 1 ; b < n ; ++b ) for( int c = b + 1 ; c < n ; ++c ){
      P3 q = ( p[b] - p[a] ) ^ ( p[c] - p[a] );
      int pos = 0, neg = 0;
      for( int d = 0 ; d < n ; ++d ){ __int128 v = q * ( p[d] - p[a] ); pos += v > 0; neg += v < 0; }
      if( !pos || !neg ) ref.insert({a, b, c});
    }
    for( auto f : hull3d(p) ){
      P3 q = ( p[f.b] - p[f.a] ) ^ ( p[f.c] - p[f.a] );
      for( int d = 0 ; d < n ; ++d ) assert(q * ( p[d] - p[f.a] ) <= 0);
      array<int, 3> k = {f.a, f.b, f.c};
      sort(ALL(k));
      got.insert(k);
    }
    assert(ref == got);
  }
  // delaunay
  for( int t = 0 ; t < 500 ; ++t ){
    int n = rnd(4, 14);
    vector<pii> p(n);
    for( auto &q : p ) q = {rnd(-20, 20), rnd(-20, 20)};
    bool bad = false;
    auto incircle = [&]( pii a, pii b, pii c, pii d ){
      int ax = a.F - d.F, ay = a.S - d.S, bx = b.F - d.F, by = b.S - d.S, cx = c.F - d.F, cy = c.S - d.S;
      return ( ax * ax + ay * ay ) * crs(bx, by, cx, cy) - ( bx * bx + by * by ) * crs(ax, ay, cx, cy) + ( cx * cx + cy * cy ) * crs(ax, ay, bx, by);
    };
    for( int a = 0 ; a < n ; ++a ) for( int b = a + 1 ; b < n ; ++b ) for( int c = b + 1 ; c < n ; ++c ){
      if( crs(p[b].F - p[a].F, p[b].S - p[a].S, p[c].F - p[a].F, p[c].S - p[a].S) == 0 ) bad = true;
      for( int d = c + 1 ; d < n ; ++d ) if( incircle(p[a], p[b], p[c], p[d]) == 0 ) bad = true;
    }
    if( bad ){ --t; continue; }
    auto tri = delaunay(p);
    vector<Pt> P;
    for( auto [x, y] : p ) P.pb(Pt(x, y));
    int h = convex_hull(P).sz;
    assert((int)tri.sz == 2 * n - 2 - h);
    for( auto [a, b, c] : tri ){
      assert(crs(p[b].F - p[a].F, p[b].S - p[a].S, p[c].F - p[a].F, p[c].S - p[a].S) > 0);
      for( int d = 0 ; d < n ; ++d ) assert(incircle(p[a], p[b], p[c], p[d]) <= 0);
    }
  }
  cout << "OK\n";
}
