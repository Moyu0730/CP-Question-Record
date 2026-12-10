// Time Complexity $O(V^3)$
// Usage : BLOSSOM bl; bl.init(n); bl.add_edge(u, v);
//         int m = bl.run(); ( 1-based, undirected )
// Maximum matching in a GENERAL graph, match[v] is the
//   partner of v ( 0 = unmatched )
// Edmonds : BFS for an augmenting path from each free
//   root, an odd cycle ( blossom ) is shrunk into its
//   base node, base[] keeps the current super node
// Bipartite graph : @{bimatch} is faster
// Max weight general matching is much harder ( skip )
struct BLOSSOM {
  int n;
  vector<vector<int>> g;
  vector<int> match, p, base, q;
  vector<bool> used, blossom;
  void init( int _n ){ n = _n, g.as(n + 1, {}); }
  void add_edge( int u, int v ){ g[u].pb(v), g[v].pb(u); }
  int lca( int a, int b ){
    vector<bool> vis(n + 1, false);
    while( true ){
      a = base[a], vis[a] = true;
      if( !match[a] ) break;
      a = p[match[a]];
    }
    while( true ){
      b = base[b];
      if( vis[b] ) return b;
      b = p[match[b]];
    }
  }
  void mark( int v, int b, int ch ){
    while( base[v] != b ){
      blossom[base[v]] = blossom[base[match[v]]] = true;
      p[v] = ch, ch = match[v], v = p[match[v]];
    }
  }
  int find_path( int root ){
    used.as(n + 1, false), p.as(n + 1, 0);
    for( int i = 1 ; i <= n ; ++i ) base[i] = i;
    used[root] = true;
    q = {root};
    for( int qh = 0 ; qh < (int)q.sz ; ++qh ){
      int v = q[qh];
      for( int to : g[v] ){
        if( base[v] == base[to] ) continue;
        if( match[v] == to ) continue;
        if( to == root || ( match[to] && p[match[to]] ) ){
          int cb = lca(v, to);
          blossom.as(n + 1, false);
          mark(v, cb, to), mark(to, cb, v);
          for( int i = 1 ; i <= n ; ++i ){
            if( !blossom[base[i]] ) continue;
            base[i] = cb;
            if( !used[i] ) used[i] = true, q.pb(i);
          }
        }else if( !p[to] ){
          p[to] = v;
          if( !match[to] ) return to;
          used[match[to]] = true, q.pb(match[to]);
        }
      }
    }
    return 0;
  }
  int run(){
    match.as(n + 1, 0), base.as(n + 1, 0);
    int res = 0;
    for( int i = 1 ; i <= n ; ++i ){
      if( match[i] ) continue;
      int v = find_path(i);
      if( v ) res++;
      while( v ){
        int pv = p[v], nv = match[pv];
        match[v] = pv, match[pv] = v, v = nv;
      }
    }
    return res;
  }
};
