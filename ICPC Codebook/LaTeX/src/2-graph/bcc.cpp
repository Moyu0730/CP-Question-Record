// Time Complexity $O(N+M)$
// Usage : BCC bc; bc.init(n); bc.add_edge(u, v);
//         bc.run(); then cut / bridges / comps
// cut[u]  : u is an articulation point ( cut vertex )
// bridges : edges whose removal disconnects the graph
// comps   : vertex biconnected components ( node lists ),
//   a cut vertex is in several comps, isolated node alone
// low[u] : smallest t[] reached from u's subtree by one
//   back edge ( never the same edge back to the parent )
// Edge ( u, v ), v child : bridge iff low[v] > t[u]
// u is a cut vertex iff low[v] >= t[u] for some child v
//   ( the dfs root : iff it has 2+ dfs children )
// Multi-edges are safe : skip only the same edge id
// 2-edge-connected comps : drop bridges, then flood fill
// Block-cut tree : node per comp, edge comp - cut vertex
struct BCC {
  int n, m, timer;
  vector<vector<pii>> edge; // {v, edge id}
  vector<int> t, low, stk;
  vector<bool> cut;
  vector<pii> bridges;
  vector<vector<int>> comps;
  void init( int _n ){
    n = _n, m = 0, edge.as(n + 1, {});
  }
  void add_edge( int u, int v ){
    edge[u].pb({v, m}), edge[v].pb({u, m}), m++;
  }
  void dfs( int u, int pe ){
    t[u] = low[u] = ++timer;
    stk.pb(u);
    int child = 0;
    for( auto [v, id] : edge[u] ){
      if( id == pe ) continue;
      if( t[v] ){ low[u] = min(low[u], t[v]); continue; }
      child++;
      dfs(v, id);
      low[u] = min(low[u], low[v]);
      if( low[v] > t[u] ) bridges.pb({u, v});
      if( low[v] >= t[u] ){
        if( pe != -1 || child > 1 ) cut[u] = true;
        comps.pb({u});
        int x;
        do{
          x = stk.back();
          stk.pop_back();
          comps.back().pb(x);
        }while( x != v );
      }
    }
  }
  void run(){
    timer = 0, t.as(n + 1, 0), low.as(n + 1, 0);
    cut.as(n + 1, false), bridges.cr, comps.cr;
    for( int i = 1 ; i <= n ; ++i ){
      if( t[i] ) continue;
      stk.cr, dfs(i, -1);
      if( edge[i].empty() ) comps.pb({i});
    }
  }
};
