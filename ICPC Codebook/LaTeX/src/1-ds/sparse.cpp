// Time Complexity $O(N\log N)$ build, $O(1)$ query
// Usage : SPARSE<int> sp; sp.init(n, arr);
//         int mn = sp.query(l, r);
// arr[1..n], query(l, r) : min of arr[l..r], l <= r
// st[k][i] : min of arr[i .. i + 2^k - 1]
// Only idempotent FUNC ( min, max, gcd, &, | ) :
//   the two halves of a query may overlap
// Sum / xor : use prefix sums or @{bit} BIT instead
// Static array only, no update ( use @{seg} SEG )
// LCA in O(1) : RMQ on the euler tour depth
template<tpn T> struct SPARSE {
  vector<vector<T>> st;
  T FUNC( T a, T b ){ return min(a, b); }
  void init( int n, T *arr ){
    int K = __lg(n) + 1;
    st.as(K, vector<T>(n + 1));
    for( int i = 1 ; i <= n ; ++i ) st[0][i] = arr[i];
    for( int k = 1 ; k < K ; ++k ){
      for( int i = 1 ; i + ( 1LL << k ) - 1 <= n ; ++i ){
        int h = 1LL << ( k - 1 );
        st[k][i] = FUNC(st[k - 1][i], st[k - 1][i + h]);
      }
    }
  }
  T query( int l, int r ){
    int k = __lg(r - l + 1);
    return FUNC(st[k][l], st[k][r - ( 1LL << k ) + 1]);
  }
};
