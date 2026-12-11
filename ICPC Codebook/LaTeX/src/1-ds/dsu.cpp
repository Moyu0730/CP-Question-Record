// Time Complexity $O(\alpha (N))$
// Usage: DSU<int> dsu; dsu.init(n);
// query(a): root of a (path compression)
// comb(a, b): union by size, small under large
// SZ(a): size of the set containing a
// .sz: number of sets (nodes 1..n)
template<tpn T> struct DSU {
  struct NODE {
    T fa, siz;
  } ARRAY[MAXN];
  int cnt;
  void init( int n ){
    cnt = n;
    for( int i = 0 ; i <= n ; ++i ){
      ARRAY[i].fa = i;
      ARRAY[i].siz = 1; // Change to weight
    } }
  T query( T a ){
    if( ARRAY[a].fa == a ) return a;
    return ARRAY[a].fa = query(ARRAY[a].fa);
  }
  int size(){ return cnt; }
  T SZ( T a ){ return ARRAY[query(a)].siz; }
  void comb( T a, T b ){
    T faa = query(a), fab = query(b);
    if( faa == fab ) return;
    if( ARRAY[faa].siz < ARRAY[fab].siz ){
      swap(faa, fab);
    }
    ARRAY[fab].fa = faa, --cnt;
    ARRAY[faa].siz += ARRAY[fab].siz;
  } };
