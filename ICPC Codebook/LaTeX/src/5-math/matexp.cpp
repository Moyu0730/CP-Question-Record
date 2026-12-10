// Time Complexity $O(K^3\log Y)$
// Must be used with @{matmul} Matrix Multiplication
// Usage : mpow(x, y);
// x becomes x ^ y, x must be square
// f(n) = a f(n-1) + b f(n-2) :
//   [ f(n) f(n-1) ] = [ a b ; 1 0 ] ^ ( n - 1 )
//                     * [ f(1) f(0) ]
// Fibonacci : x = { {1, 1}, {1, 0} }, F(y) = x[0][1]
template<tpn T>
void mpow( vector<vector<T>> &x, int y ){
  int k = x.sz;
  vector<vector<T>> res(k, vector<T>(k, 0));
  for( int i = 0 ; i < k ; ++i ) res[i][i] = 1;
  while( y ){
    if( y & 1 ) res = mat(res, x);
    x = mat(x, x);
    y >>= 1;
  }
  x = res;
}
