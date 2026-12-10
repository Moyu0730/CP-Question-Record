// Time Complexity $O(N+M)$
// Must be used with @{scc} Tarjan SCC
// Usage : TWOSAT ts; ts.init(n); ts.either(a, 1, b, 0);
//         bool ok = ts.run(); then ts.val[1..n]
// Node i : x_i is true, node i + n : x_i is false
// either(a, va, b, vb) : ( x_a == va ) OR ( x_b == vb )
//   adds !A ⮕ B and !B ⮕ A
// Force x_a = va : either(a, va, a, va)
// Implication x_a ⮕ x_b : either(a, 0, b, 1)
// x_a != x_b : either(a, 1, b, 1), either(a, 0, b, 0)
// No solution iff x and !x are in the same SCC
// Tarjan numbers SCCs in reverse topological order,
//   x = true iff scc[x] < scc[!x]
struct TWOSAT {
  int n;
  TARJAN tj;
  vector<bool> val;
  void init( int _n ){ n = _n, tj.init(2 * n); }
  int id( int a, bool v ){ return v ? a : a + n; }
  void either( int a, bool va, int b, bool vb ){
    tj.add_edge(id(a, !va), id(b, vb));
    tj.add_edge(id(b, !vb), id(a, va));
  }
  bool run(){
    tj.run();
    val.as(n + 1, false);
    for( int i = 1 ; i <= n ; ++i ){
      if( tj.scc[i] == tj.scc[i + n] ) return false;
      val[i] = tj.scc[i] < tj.scc[i + n];
    }
    return true;
  }
};
