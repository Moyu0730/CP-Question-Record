// Time Complexity $O(N\log N)$, N must be a power of 2
// Usage : fwt(a, op, 0), fwt(b, op, 0),
//         a[i] *= b[i] for all i, fwt(a, op, 1);
//   now a[k] = sum of a[i] * b[j] over i op j == k
// op : 0 xor, 1 and, 2 or
// and : a[i] becomes the sum over supersets of i
// or  : a[i] becomes the sum over subsets of i ( SOS )
// Exact integers ; mod p : take % after each + / -,
//   xor inverse divides by n ( multiply by inv(n) )
void fwt( vector<int> &a, int op, bool inv ){
  int n = a.sz;
  for( int len = 1 ; len < n ; len <<= 1 ){
    for( int i = 0 ; i < n ; i += len << 1 ){
      for( int j = i ; j < i + len ; ++j ){
        int &x = a[j], &y = a[j + len];
        if( op == 0 ){
          int u = x, v = y;
          x = u + v, y = u - v;
        }else if( op == 1 ) x += inv ? -y : y;
        else y += inv ? -x : x;
      }
    }
  }
  if( op == 0 && inv ) for( auto &v : a ) v /= n;
}
