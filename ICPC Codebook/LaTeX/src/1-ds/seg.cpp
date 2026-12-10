// Time Complexity $O(\log N)$ ( Range Add, Range Sum )
// Usage : SEG<int> seg; seg.init(n, arr); arr[1..n]
// arr[1..n] is read only in init(), 1-based
// gV() = val + tag * len : tag is a pending add
// update(mL, mR, mV) : add mV to arr[mL..mR]
// query(qL, qR)      : sum of arr[qL..qR]
// Point update : update(p, p, v)
// Range Max / Min : change FUNC to max / min,
//   identity 0 ⮕ -LLINF / LLINF,
//   gV() ⮕ val + tag ( add does not scale by len )
// Range Assign : needs a second tag ( assign first )
// Memory : 4N nodes, ARRAY is sized in init()
// Call init() again for each test case
// Recursion depth is $O(\log N)$ only
template<tpn T> struct SEG {
  #define nL ( x << 1 )
  #define nR ( x << 1 | 1 )
  struct NODE {
    T val, tag, len;
    T gV(){ return val + tag * len; }
  };
  vector<NODE> ARRAY;
  int n;
  T *arr;
  T FUNC( T vL, T vR ){ return vL + vR; }
  void init( int _n, T *_arr ){
    n = _n, arr = _arr;
    ARRAY.as(n << 2, NODE());
    build(1, n, 1);
  }
  void push( int x ){
    ARRAY[nL].tag += ARRAY[x].tag;
    ARRAY[nR].tag += ARRAY[x].tag;
    ARRAY[x].val = ARRAY[x].gV();
    ARRAY[x].tag = 0;
  }
  void pull( int x ){
    ARRAY[x].val = FUNC(ARRAY[nL].gV(), ARRAY[nR].gV());
  }
  void build( int L, int R, int x ){
    ARRAY[x].len = R - L + 1;
    ARRAY[x].tag = 0;
    if( L == R ){
      ARRAY[x].val = arr[L];
      return;
    }
    int M = ( L + R ) / 2;
    build(L, M, nL);
    build(M + 1, R, nR);
    pull(x);
  }
  T query( int qL, int qR ){
    return query(1, n, qL, qR, 1);
  }
  T query( int L, int R, int qL, int qR, int x ){
    if( qL > R || qR < L ) return 0; // identity
    if( qL <= L && R <= qR ) return ARRAY[x].gV();
    push(x);
    int M = ( L + R ) / 2;
    return FUNC(query(L, M, qL, qR, nL),
                query(M + 1, R, qL, qR, nR));
  }
  void update( int mL, int mR, T mV ){
    update(1, n, mL, mR, mV, 1);
  }
  void update( int L, int R, int mL, int mR,
               T mV, int x ){
    if( mL > R || mR < L ) return;
    if( mL <= L && R <= mR ){
      ARRAY[x].tag += mV;
      return;
    }
    push(x);
    int M = ( L + R ) / 2;
    update(L, M, mL, mR, mV, nL);
    update(M + 1, R, mL, mR, mV, nR);
    pull(x);
  }
};
