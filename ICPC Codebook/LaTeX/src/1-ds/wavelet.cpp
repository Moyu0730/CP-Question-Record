// Time Complexity $O(N\log C)$ build, $O(\log C)$ query
// Usage : WAVELET wm; wm.init(v); ( v is 0-based )
// kth(l, r, k)   : k-th smallest ( k 0-based ) of v[l, r)
// count(l, r, x) : number of v[i] < x in v[l, r)
// Values in [0, 2^LOG), compress with @{disc} if large
// Level b sorts by bit b ( stable ), zeros go first,
//   cnt[b][i] = number of zeros in the first i
// Range count in [x, y) : count(l, r, y) - count(l, r, x)
// Static only ( no update ), memory LOG * N
struct WAVELET {
  static const int LOG = 20;
  int n;
  vector<int> mid;
  vector<vector<int>> cnt;
  void init( vector<int> v ){
    n = v.sz;
    cnt.as(LOG, vector<int>(n + 1, 0)), mid.as(LOG, 0);
    for( int b = LOG - 1 ; b >= 0 ; --b ){
      vector<int> zero, one;
      for( int i = 0 ; i < n ; ++i ){
        bool one_bit = v[i] >> b & 1;
        cnt[b][i + 1] = cnt[b][i] + !one_bit;
        ( one_bit ? one : zero ).pb(v[i]);
      }
      mid[b] = zero.sz;
      v = zero;
      v.insert(v.end(), ALL(one));
    }
  }
  int kth( int l, int r, int k ){
    int res = 0;
    for( int b = LOG - 1 ; b >= 0 ; --b ){
      int z = cnt[b][r] - cnt[b][l];
      if( k < z ) l = cnt[b][l], r = cnt[b][r];
      else{
        k -= z, res |= 1LL << b;
        l = mid[b] + l - cnt[b][l];
        r = mid[b] + r - cnt[b][r];
      }
    }
    return res;
  }
  int count( int l, int r, int x ){
    if( x >= ( 1LL << LOG ) ) return r - l;
    int res = 0;
    for( int b = LOG - 1 ; b >= 0 ; --b ){
      if( x >> b & 1 ){
        res += cnt[b][r] - cnt[b][l];
        l = mid[b] + l - cnt[b][l];
        r = mid[b] + r - cnt[b][r];
      }else l = cnt[b][l], r = cnt[b][r];
    }
    return res;
  }
};
