// Time Complexity $O((N+Q)\sqrt{N})$, add / del in O(1)
// Usage : MO mo; mo.init(n, q, a); ( a[1..n] )
//         mo.add_query(l, r, id); ... mo.run();
//         answer of query id is mo.ans[id]
// Offline : read all queries first, [l, r] is 1-based
// Example : number of distinct values in a[l..r],
//   values must be in [0, n] ( compress with @{disc} )
// Change add / del / cur for other problems
// Odd blocks sort r descending ( ~2x faster )
// B = n / sqrt(q) is better than sqrt(n) when q << n
struct MO {
  struct QUERY { int l, r, id; };
  int n, B, cur, *a;
  vector<QUERY> qs;
  vector<int> ans, cnt;
  void init( int _n, int q, int *_a ){
    n = _n, a = _a;
    B = max(1LL, (int)( n / sqrt(q + 1) ));
    qs.cr; ans.as(q, 0); cnt.as(n + 1, 0);
  }
  void add_query( int l, int r, int id ){
    qs.pb({l, r, id});
  }
  void add( int i ){ if( cnt[a[i]]++ == 0 ) cur++; }
  void del( int i ){ if( --cnt[a[i]] == 0 ) cur--; }
  void run(){
    sort(ALL(qs), [&]( const QUERY &x, const QUERY &y ){
      if( x.l / B != y.l / B ) return x.l < y.l;
      return ( x.l / B ) & 1 ? x.r > y.r : x.r < y.r;
    });
    int L = 1, R = 0;
    cur = 0;
    for( auto &q : qs ){
      while( R < q.r ) add(++R);
      while( L > q.l ) add(--L);
      while( R > q.r ) del(R--);
      while( L < q.l ) del(L++);
      ans[q.id] = cur;
    }
  }
};
