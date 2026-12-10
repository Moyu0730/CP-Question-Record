#include "prelude.h"
#include "../src/6-geometry/point.cpp"
#include "../src/6-geometry/polar.cpp"
#include "../src/6-geometry/hull.cpp"
#include "../src/6-geometry/trig.cpp"
#include "../src/7-dp/knap01.cpp"
#include "../src/7-dp/knapunb.cpp"
#include "../src/7-dp/knapbnd.cpp"
#include "../src/7-dp/lis.cpp"
#include "../src/7-dp/lcs.cpp"
#include "../src/8-string/kmp.cpp"
#include "../src/8-string/rhash.cpp"
#include "../src/9-classic/josephus.cpp"
mt19937_64 rng(5);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
int w[105], val[105], num[105], a[2005];
signed main(){
  // convex hull vs brute ( point is a hull vertex iff not inside / on others )
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 30);
    vector<Pt> p;
    for( int i = 0 ; i < n ; ++i ) p.pb(Pt(rnd(-10, 10), rnd(-10, 10)));
    auto h = convex_hull(p);
    int k = h.sz;
    if( k >= 3 ){
      for( int i = 0 ; i < k ; ++i ){
        assert(dcmp(cross(h[i], h[( i + 1 ) % k], h[( i + 2 ) % k])) > 0);
        for( auto q : p ) assert(dcmp(cross(h[i], h[( i + 1 ) % k], q)) >= 0);
      }
    }
  }
  // polar sort is ccw from +x
  vector<Pt> ps;
  for( int i = 0 ; i < 200 ; ++i ){
    Pt q(rnd(-5, 5), rnd(-5, 5));
    if( !( q == Pt(0, 0) ) ) ps.pb(q);
  }
  sort(ALL(ps), polar_cmp);
  for( int i = 0 ; i + 1 < (int)ps.sz ; ++i ){
    ld x = atan2l(ps[i].y, ps[i].x), y = atan2l(ps[i + 1].y, ps[i + 1].x);
    if( x < 0 ) x += 2 * PI;
    if( y < 0 ) y += 2 * PI;
    assert(x <= y + 1e-12);
  }
  assert(fabsl(angle_C(3, 4, 5) - PI / 2) < 1e-12 && fabsl(heron(3, 4, 5) - 6) < 1e-12);
  assert(fabsl(side_C(3, 4, PI / 2) - 5) < 1e-12);
  // knapsacks vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 8), W = rnd(0, 30);
    for( int i = 1 ; i <= n ; ++i ){ w[i] = rnd(1, 10); val[i] = rnd(0, 20); num[i] = rnd(0, 3); }
    int b1 = 0, b3 = 0;
    for( int mask = 0 ; mask < ( 1 << n ) ; ++mask ){
      int ww = 0, vv = 0;
      for( int i = 0 ; i < n ; ++i ) if( mask >> i & 1 ){ ww += w[i + 1]; vv += val[i + 1]; }
      if( ww <= W ) b1 = max(b1, vv);
    }
    vector<int> c(n + 1);
    function<void( int, int, int )> go = [&]( int i, int ww, int vv ){
      if( ww > W ) return;
      if( i > n ){ b3 = max(b3, vv); return; }
      for( int k = 0 ; k <= num[i] ; ++k ) go(i + 1, ww + k * w[i], vv + k * val[i]);
    };
    go(1, 0, 0);
    vector<int> dp(W + 1);
    for( int j = 0 ; j <= W ; ++j ) for( int i = 1 ; i <= n ; ++i ) if( w[i] <= j ) dp[j] = max(dp[j], dp[j - w[i]] + val[i]);
    assert(knapsack_01(n, W, w, val) == b1);
    assert(knapsack_bounded(n, W, w, val, num) == b3);
    assert(knapsack_unbounded(n, W, w, val) == dp[W]);
  }
  // lis, lcs
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 50);
    for( int i = 1 ; i <= n ; ++i ) a[i] = rnd(1, 10);
    vector<int> d(n + 1, 1);
    int best = 0;
    for( int i = 1 ; i <= n ; ++i ){
      for( int j = 1 ; j < i ; ++j ) if( a[j] < a[i] ) d[i] = max(d[i], d[j] + 1);
      best = max(best, d[i]);
    }
    assert(lis(n, a) == best);
    string s1, s2;
    for( int i = rnd(0, 8) ; i-- ; ) s1 += char('a' + rnd(0, 2));
    for( int i = rnd(0, 8) ; i-- ; ) s2 += char('a' + rnd(0, 2));
    int bl = 0;
    for( int m1 = 0 ; m1 < ( 1 << s1.sz ) ; ++m1 ){
      string x;
      for( int i = 0 ; i < (int)s1.sz ; ++i ) if( m1 >> i & 1 ) x += s1[i];
      int j = 0;
      for( char ch : s2 ) if( j < (int)x.sz && x[j] == ch ) j++;
      if( j == (int)x.sz ) bl = max(bl, (int)x.sz);
    }
    assert(lcs(s1, s2) == bl);
    // kmp
    string s, pat;
    for( int i = rnd(0, 30) ; i-- ; ) s += char('a' + rnd(0, 1));
    for( int i = rnd(1, 3) ; i-- ; ) pat += char('a' + rnd(0, 1));
    vector<int> pos;
    for( int i = 0 ; i + pat.sz <= s.sz ; ++i ) if( s.substr(i, pat.sz) == pat ) pos.pb(i);
    assert(kmp(s, pat) == pos);
    // rolling hash
    RHASH hs; hs.init(s);
    for( int q = 0 ; q < 50 && s.sz ; ++q ){
      int l1 = rnd(0, s.sz - 1), l2 = rnd(0, s.sz - 1), len = rnd(1, s.sz - max(l1, l2));
      assert(( hs.get(l1, l1 + len - 1) == hs.get(l2, l2 + len - 1) ) == ( s.substr(l1, len) == s.substr(l2, len) ));
    }
    // josephus
    int nn = rnd(1, 30), k = rnd(1, 10);
    vector<int> ppl(nn); iota(ALL(ppl), 0);
    int idx = 0;
    while( ppl.sz > 1 ){ idx = ( idx + k - 1 ) % ppl.sz; ppl.erase(ppl.begin() + idx); }
    assert(josephus(nn, k) == ppl[0]);
  }
  cout << "OK\n";
}
