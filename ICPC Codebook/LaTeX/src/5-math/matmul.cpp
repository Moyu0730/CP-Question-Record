// Time Complexity $O(PQR)$, Mod = 1e9 + 7 const
// Usage : auto c = mat(a, b); // a * b
// x : p * q, y : q * r, result : p * r
// i - k - j loop order is cache friendly
// Other semirings : replace + and * ( e.g. min, + )
template<tpn T>
vector<vector<T>> mat( const vector<vector<T>> &x,
                       const vector<vector<T>> &y ){
  int p = x.sz, q = y.sz, r = y[0].sz;
  vector<vector<T>> res(p, vector<T>(r, 0));
  for( int i = 0 ; i < p ; ++i ){
    for( int k = 0 ; k < q ; ++k ){
      for( int j = 0 ; j < r ; ++j ){
        res[i][j] += x[i][k] * y[k][j] % Mod;
        res[i][j] %= Mod;
      }
    }
  }
  return res;
}
