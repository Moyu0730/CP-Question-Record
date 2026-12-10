// Time Complexity $O(N+M)$
// Usage : EULER eu; eu.init(n, directed); add_edge(u, v);
//         vector<int> path = eu.run(start); ( nodes )
// Uses every edge once, path has M + 1 nodes,
//   returns {} if the edges are not all reachable
// Check the degrees FIRST :
//   undirected : 0 odd nodes ( circuit, any start ) or
//                2 odd nodes ( path, start at odd one )
//   directed   : in == out everywhere ( circuit ) or
//                start has out = in + 1, end in = out + 1
// Iterative Hierholzer ( no deep recursion )
// Edge order : edge id = order of add_edge
struct EULER {
  int n, m;
  bool dir;
  vector<vector<pii>> edge; // {v, edge id}
  void init( int _n, bool _dir ){
    n = _n, dir = _dir, m = 0, edge.as(n + 1, {});
  }
  void add_edge( int u, int v ){
    edge[u].pb({v, m});
    if( !dir ) edge[v].pb({u, m});
    m++;
  }
  vector<int> run( int s ){
    vector<bool> used(m, false);
    vector<int> it(n + 1, 0), path, stk = {s};
    while( !stk.empty() ){
      int u = stk.back();
      auto &e = edge[u];
      while( it[u] < (int)e.sz && used[e[it[u]].S] ){
        it[u]++;
      }
      if( it[u] == (int)e.sz ){
        path.pb(u), stk.pop_back();
      }else{
        used[e[it[u]].S] = true;
        stk.pb(e[it[u]].F);
      }
    }
    reverse(ALL(path));
    if( (int)path.sz != m + 1 ) return {};
    return path;
  }
};
