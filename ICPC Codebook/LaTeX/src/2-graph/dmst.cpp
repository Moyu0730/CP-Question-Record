// Time Complexity $O(VE)$
// Usage : DMST dm; dm.init(n); dm.add_edge(u, v, w);
//         int cost = dm.run(root); ( -1 if impossible )
// Minimum cost arborescence ( directed spanning tree ) :
//   all nodes reachable from root, root has no in-edge
// Chu-Liu / Edmonds : take the cheapest in-edge of each
//   node, if they form a cycle, contract it into one node
//   and reweight w - in[v], repeat until no cycle
// Nodes 1-based, self loops are ignored
// No fixed root : add a super root 0 with edges of a
//   huge weight W to all, answer - W ( if < 2W )
struct DMST {
  struct EDGE { int u, v, w; };
  int n;
  vector<EDGE> es;
  void init( int _n ){ n = _n, es.cr; }
  void add_edge( int u, int v, int w ){
    es.pb({u, v, w});
  }
  int run( int root ){
    int res = 0, N = n;
    vector<EDGE> e = es;
    vector<int> in(n + 1), pre(n + 1), id(n + 1);
    vector<int> vis(n + 1);
    while( true ){
      fill(ALL(in), LLINF);
      for( auto &x : e ){
        if( x.u != x.v && x.w < in[x.v] ){
          in[x.v] = x.w, pre[x.v] = x.u;
        }
      }
      for( int i = 1 ; i <= N ; ++i ){
        if( i != root && in[i] == LLINF ) return -1;
      }
      int cnt = 0;
      fill(ALL(id), 0), fill(ALL(vis), 0);
      in[root] = 0;
      for( int i = 1 ; i <= N ; ++i ){
        res += in[i];
        int v = i;
        while( vis[v] != i && !id[v] && v != root ){
          vis[v] = i, v = pre[v];
        }
        if( v != root && !id[v] ){ // found a new cycle
          id[v] = ++cnt;
          for( int u = pre[v] ; u != v ; u = pre[u] ){
            id[u] = cnt;
          }
        }
      }
      if( !cnt ) return res;
      for( int i = 1 ; i <= N ; ++i ){
        if( !id[i] ) id[i] = ++cnt;
      }
      for( auto &x : e ){
        int v = x.v;
        x.u = id[x.u], x.v = id[x.v];
        if( x.u != x.v ) x.w -= in[v];
      }
      N = cnt, root = id[root];
    }
  }
};
