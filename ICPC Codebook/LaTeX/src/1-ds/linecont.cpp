// Time Complexity $O(\log N)$ amortized per add / query
// Usage : LINECONT lc; lc.add(k, m); int y = lc.query(x);
// Max of lines y = k * x + m, any order of k and x
// Min : add(-k, -m), answer = -query(x)
// Convex Hull Trick : dp[i] = max_j ( k_j * x_i + m_j )
// p : the last x where this line is the best
// query() on an empty container is UB
// Doubles : inf = 1 / .0, div(a, b) = a / b
struct CLINE {
  mutable int k, m, p;
  bool operator<( const CLINE &o ) const {
    return k < o.k;
  }
  bool operator<( int x ) const { return p < x; }
};
struct LINECONT : multiset<CLINE, less<>> {
  static const int inf = LLINF;
  int div( int a, int b ){ // floor division
    return a / b - ( ( a ^ b ) < 0 && a % b );
  }
  bool isect( iterator x, iterator y ){
    if( y == end() ){ x->p = inf; return false; }
    if( x->k == y->k ) x->p = x->m > y->m ? inf : -inf;
    else x->p = div(y->m - x->m, x->k - y->k);
    return x->p >= y->p;
  }
  void add( int k, int m ){
    auto z = insert({k, m, 0}), y = z++, x = y;
    while( isect(y, z) ) z = erase(z);
    if( x != begin() && isect(--x, y) ){
      isect(x, y = erase(y));
    }
    while( ( y = x ) != begin() && ( --x )->p >= y->p ){
      isect(x, erase(y));
    }
  }
  int query( int x ){
    auto l = *lower_bound(x);
    return l.k * x + l.m;
  }
};
