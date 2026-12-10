// Time Complexity $O(N^2)$, memory $O(N^2)$
// Usage : vector<FACE> f = hull3d(p); ( p.sz >= 4 )
// Face {q, a, b, c} : indices into p, counter-
//   clockwise seen from outside, q = outer normal
// No 4 points coplanar ( shuffle / perturb ), the
//   first 4 must span a tetrahedron, |coord| <= 1e6
// Add p[i] : delete the faces that see it, join p[i]
//   to the horizon edges ; E[x][y] ( x < y ) holds the
//   3rd points of the 2 faces on edge xy
// Volume : sum of p[a] * ( p[b] ^ p[c] ) / 6
// Area : sum of |( p[b] - p[a] ) ^ ( p[c] - p[a] )| / 2
struct P3 {
  int x, y, z;
  P3 operator-( const P3 &o ) const {
    return {x - o.x, y - o.y, z - o.z};
  }
  P3 operator^( const P3 &o ) const { // Cross
    return {y * o.z - z * o.y, z * o.x - x * o.z,
            x * o.y - y * o.x};
  }
  __int128 operator*( const P3 &o ) const { // Dot
    return (__int128)x * o.x + (__int128)y * o.y +
           (__int128)z * o.z;
  }
};
struct FACE {
  P3 q;
  int a, b, c;
};
vector<FACE> hull3d( const vector<P3> &p ){
  int n = p.sz;
  vector<vector<pii>> E(n, vector<pii>(n, {-1, -1}));
  auto ins = [&]( int x, int y, int v ){
    pii &e = E[x][y];
    ( e.F == -1 ? e.F : e.S ) = v;
  };
  auto rem = [&]( int x, int y, int v ){
    pii &e = E[x][y];
    ( e.F == v ? e.F : e.S ) = -1;
  };
  auto cnt = [&]( int x, int y ){
    return ( E[x][y].F != -1 ) + ( E[x][y].S != -1 );
  };
  vector<FACE> fs;
  auto mf = [&]( int a, int b, int c, int out ){
    P3 q = ( p[b] - p[a] ) ^ ( p[c] - p[a] );
    if( q * p[out] > q * p[a] ) q = {-q.x, -q.y, -q.z};
    ins(a, b, c), ins(a, c, b), ins(b, c, a);
    fs.pb({q, a, b, c});
  };
  for( int i = 0 ; i < 4 ; ++i ){
    for( int j = i + 1 ; j < 4 ; ++j ){
      for( int k = j + 1 ; k < 4 ; ++k ){
        mf(i, j, k, 6 - i - j - k);
      }
    }
  }
  for( int i = 4 ; i < n ; ++i ){
    for( int j = 0 ; j < (int)fs.sz ; ++j ){
      FACE f = fs[j];
      if( f.q * p[i] <= f.q * p[f.a] ) continue;
      rem(f.a, f.b, f.c), rem(f.a, f.c, f.b);
      rem(f.b, f.c, f.a);
      swap(fs[j--], fs.back()), fs.pop_back();
    }
    int m = fs.sz;
    for( int j = 0 ; j < m ; ++j ){
      FACE f = fs[j];
      if( cnt(f.a, f.b) != 2 ) mf(f.a, f.b, i, f.c);
      if( cnt(f.a, f.c) != 2 ) mf(f.a, f.c, i, f.b);
      if( cnt(f.b, f.c) != 2 ) mf(f.b, f.c, i, f.a);
    }
  }
  for( auto &f : fs ){
    P3 q = ( p[f.b] - p[f.a] ) ^ ( p[f.c] - p[f.a] );
    if( q * f.q <= 0 ) swap(f.b, f.c);
  }
  return fs;
}
