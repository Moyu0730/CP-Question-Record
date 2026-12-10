// Time Complexity $O(\log N)$ expected per operation
// Usage : TREAP tr; tr.init(); int rt = 0;
//         rt = tr.merge(rt, tr.new_node(v)); // push back
// Implicit key : a node's position = its in-order rank,
//   so the treap is an array with O(log N) cut / paste
// split(t, k, a, b) : a = first k elements, b = the rest
// Range [l, r] ( 1-based ) :
//   split(rt, r, a, c); split(a, l - 1, a, b);
//   use b ( sum[b], rev[b] ^= 1 ), then
//   rt = merge(merge(a, b), c);
// Insert v at position p : split(rt, p - 1, a, b),
//   rt = merge(merge(a, new_node(v)), b)
// Key treap ( ordered set ) : split by value,
//   if( val[t] <= k ) a = t, split(rs[t], ...) else ...
// More lazy tags ( add, assign ) : handle them in push
// Node 0 is null, MAXT = max number of nodes
struct TREAP {
  static const int MAXT = 1e6 + 5;
  int ls[MAXT], rs[MAXT], siz[MAXT], val[MAXT], sum[MAXT];
  int cnt;
  bool rev[MAXT];
  unsigned pri[MAXT];
  mt19937 rng{20260};
  void init(){ cnt = 0; }
  int new_node( int v ){
    ++cnt;
    ls[cnt] = rs[cnt] = rev[cnt] = 0;
    siz[cnt] = 1, val[cnt] = sum[cnt] = v;
    pri[cnt] = rng();
    return cnt;
  }
  void pull( int t ){
    siz[t] = siz[ls[t]] + siz[rs[t]] + 1;
    sum[t] = sum[ls[t]] + sum[rs[t]] + val[t];
  }
  void push( int t ){
    if( !rev[t] ) return;
    swap(ls[t], rs[t]);
    rev[ls[t]] ^= 1, rev[rs[t]] ^= 1, rev[t] = 0;
  }
  int merge( int a, int b ){
    if( !a || !b ) return a | b;
    if( pri[a] > pri[b] ){
      push(a), rs[a] = merge(rs[a], b), pull(a);
      return a;
    }
    push(b), ls[b] = merge(a, ls[b]), pull(b);
    return b;
  }
  void split( int t, int k, int &a, int &b ){
    if( !t ){ a = b = 0; return; }
    push(t);
    if( siz[ls[t]] < k ){
      a = t;
      split(rs[t], k - siz[ls[t]] - 1, rs[t], b);
    }else{
      b = t;
      split(ls[t], k, a, ls[t]);
    }
    pull(t);
  }
};
