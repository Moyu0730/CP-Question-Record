// Time Complexity exponential, fast in practice
// Usage : DLX d; d.init(m); d.add_row(r, {c1, c2});
//         bool ok = d.dfs(); ( rows in d.ans )
// Exact cover : pick rows so that every column
//   1..m holds exactly one 1 ( each row non-empty )
// Dancing links : circular lists, remove / restore a column
//   in $O(1)$ per node, try the column with the fewest 1s first
// Sudoku 9x9 : rows = ( cell, digit ) 729, columns =
//   cell, row-digit, col-digit, box-digit ( 324 )
// All solutions : count instead of return true
struct DLX {
  vector<int> L, R, U, D, rw, cl, S, ans;
  void init( int m ){ // node 0 : head, 1..m : columns
    L.cr, R.cr, U.cr, D.cr, rw.cr, cl.cr, ans.cr;
    S.as(m + 1, 0);
    for( int i = 0 ; i <= m ; ++i ){
      L.pb(i - 1), R.pb(i + 1), U.pb(i), D.pb(i);
      rw.pb(0), cl.pb(i);
    }
    L[0] = m, R[m] = 0;
  }
  void add_row( int r, const vector<int> &cs ){
    int first = L.sz;
    for( int c : cs ){
      int x = L.sz;
      L.pb(x - 1), R.pb(x + 1), U.pb(U[c]), D.pb(c);
      rw.pb(r), cl.pb(c);
      D[U[c]] = x, U[c] = x, S[c]++;
    }
    int last = (int)L.sz - 1;
    L[first] = last, R[last] = first;
  }
  void remove( int c ){
    L[R[c]] = L[c], R[L[c]] = R[c];
    for( int i = D[c] ; i != c ; i = D[i] ){
      for( int j = R[i] ; j != i ; j = R[j] ){
        U[D[j]] = U[j], D[U[j]] = D[j], S[cl[j]]--;
      }
    }
  }
  void restore( int c ){
    for( int i = U[c] ; i != c ; i = U[i] ){
      for( int j = L[i] ; j != i ; j = L[j] ){
        U[D[j]] = j, D[U[j]] = j, S[cl[j]]++;
      }
    }
    L[R[c]] = c, R[L[c]] = c;
  }
  bool dfs(){
    if( R[0] == 0 ) return true;
    int c = R[0];
    for( int i = R[0] ; i ; i = R[i] ){
      if( S[i] < S[c] ) c = i;
    }
    remove(c);
    for( int i = D[c] ; i != c ; i = D[i] ){
      ans.pb(rw[i]);
      for( int j = R[i] ; j != i ; j = R[j] ){
        remove(cl[j]);
      }
      if( dfs() ) return true;
      for( int j = L[i] ; j != i ; j = L[j] ){
        restore(cl[j]);
      }
      ans.pop_back();
    }
    restore(c);
    return false;
  }
};
