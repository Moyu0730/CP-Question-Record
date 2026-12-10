// Time Complexity $O(\log N)$ ( 1-based )
// Usage : BIT<int> bit; bit.init(n);
// ARRAY[x] stores sum of ( x - lowbit(x), x ]
// Index must be in [1, n], index 0 loops forever
// update(x, val) : arr[x] += val
// query(pos)     : arr[1] + ... + arr[pos]
// sum(l, r)      : arr[l] + ... + arr[r]
// lower_bound(val) needs all values >= 0
// Range add + point query :
//   update(l, v), update(r + 1, -v), query(x)
// Range add + range sum : two BIT b1, b2
//   add(l, r, v) : b1 += v at l, -v at r + 1
//                  b2 += v * ( l - 1 ) at l,
//                  b2 -= v * r at r + 1
//   prefix(x) = b1.query(x) * x - b2.query(x)
// init() clears the whole ARRAY with MEM
template<tpn T> struct BIT {
  int n;
  T ARRAY[MAXN];
  void init( int _n ){
    n = _n;
    MEM(ARRAY, 0);
  }
  int lowbit( int x ){ return x & -x; }
  void update( int x, T val ){
    for( ; x <= n ; x += lowbit(x) ) ARRAY[x] += val;
  }
  T query( int pos ){
    T res = 0;
    for( ; pos > 0 ; pos -= lowbit(pos) ){
      res += ARRAY[pos];
    }
    return res;
  }
  T sum( int l, int r ){
    if( l > r ) return 0;
    return query(r) - query(l - 1);
  }
  // Smallest pos with prefix sum >= val ( val > 0 )
  int lower_bound( T val ){
    int pos = 0;
    for( int i = __lg(n) ; i >= 0 ; --i ){
      int nxt = pos + ( 1LL << i );
      if( nxt <= n && ARRAY[nxt] < val ){
        pos = nxt;
        val -= ARRAY[nxt];
      }
    }
    return pos + 1;
  }
};
