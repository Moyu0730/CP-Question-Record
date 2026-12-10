// Time Complexity $O(r^2 N)$ oracle calls, r = answer
// Usage : fill items, write indep1 / indep2 for your two
//         matroids, MATROID mi; auto S = mi.run(n);
// Largest set of items independent in BOTH matroids
// Example : edges ( u, v, color ), at most one edge per
//   color ( M1 ) and no cycle ( M2 : forest )
//   ⮕ largest colorful forest
// Exchange graph of the current set I ( x in I, y not ) :
//   x ⮕ y if I - x + y is independent in M1
//   y ⮕ x if I - x + y is independent in M2
//   sources : I + y in M1, sinks : I + y in M2
//   BFS shortest source ⮕ sink path, flip every node
// Max weight : shortest path by weights ( Bellman-Ford )
// Bipartite matching = intersection of 2 partition
//   matroids ( left once, right once )
struct MATROID {
  struct ITEM { int u, v, color; };
  vector<ITEM> items;
  int nodes; // graph nodes for the forest example
  bool indep1( const vector<bool> &in ){ // color once
    map<int, int> c;
    for( int i = 0 ; i < (int)in.sz ; ++i ){
      if( in[i] && c[items[i].color]++ ) return false;
    }
    return true;
  }
  bool indep2( const vector<bool> &in ){ // forest
    vector<int> f(nodes + 1);
    iota(ALL(f), 0);
    function<int( int )> fd = [&]( int x ){
      return f[x] == x ? x : f[x] = fd(f[x]);
    };
    for( int i = 0 ; i < (int)in.sz ; ++i ){
      if( !in[i] ) continue;
      int a = fd(items[i].u), b = fd(items[i].v);
      if( a == b ) return false;
      f[a] = b;
    }
    return true;
  }
  vector<int> run( int n ){
    vector<bool> in(n, false);
    while( true ){
      vector<vector<int>> g(n);
      vector<bool> src(n), snk(n);
      for( int y = 0 ; y < n ; ++y ){
        if( in[y] ) continue;
        in[y] = true;
        src[y] = indep1(in), snk[y] = indep2(in);
        in[y] = false;
      }
      for( int x = 0 ; x < n ; ++x ){
        if( !in[x] ) continue;
        for( int y = 0 ; y < n ; ++y ){
          if( in[y] ) continue;
          in[x] = false, in[y] = true;
          if( indep1(in) ) g[x].pb(y);
          if( indep2(in) ) g[y].pb(x);
          in[x] = true, in[y] = false;
        }
      }
      vector<int> pre(n, -2);
      queue<int> q;
      for( int y = 0 ; y < n ; ++y ){
        if( src[y] ) pre[y] = -1, q.push(y);
      }
      int end = -1;
      while( !q.empty() && end < 0 ){
        int u = q.front();
        q.pop();
        if( snk[u] ){ end = u; break; }
        for( int v : g[u] ){
          if( pre[v] == -2 ) pre[v] = u, q.push(v);
        }
      }
      if( end < 0 ) break;
      for( int u = end ; u != -1 ; u = pre[u] ){
        in[u] = !in[u];
      }
    }
    vector<int> res;
    for( int i = 0 ; i < n ; ++i ) if( in[i] ) res.pb(i);
    return res;
  }
};
