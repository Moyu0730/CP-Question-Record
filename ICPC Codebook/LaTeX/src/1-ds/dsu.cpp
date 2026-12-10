// Time Complexity $O(\alpha (N))$
// Usage : DSU<int> dsu; dsu.init(n);
// query(a) : root of a ( path compression )
// comb(a, b) : union by size, small under large
// SZ(a) : size of the set containing a
template<tpn T> struct DSU {
  struct NODE {
    T fa, size;
  } ARRAY[MAXN];
  void init( int n ){
    for( int i = 0 ; i <= n ; ++i ){
      ARRAY[i].fa = i;
      ARRAY[i].size = 1; // Change to weight
    }
  }
  T query( T a ){
    if( ARRAY[a].fa == a ) return a;
    return ARRAY[a].fa = query(ARRAY[a].fa);
  }
  T SZ( T a ){ return ARRAY[query(a)].size; }
  void comb( T a, T b ){
    T faa = query(a), fab = query(b);
    if( faa == fab ) return;
    if( ARRAY[faa].size < ARRAY[fab].size ){
      swap(faa, fab);
    }
    ARRAY[fab].fa = faa;
    ARRAY[faa].size += ARRAY[fab].size;
  }
};
