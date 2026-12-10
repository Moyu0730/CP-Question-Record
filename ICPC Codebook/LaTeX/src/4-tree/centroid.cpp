// Time Complexity $O(N\log N)$ ( + work per centroid )
// Usage : CENTROID cd; cd.init(n); cd.add_edge(u, v);
//         cd.build(); then cd.cpar[u] ( 0 = top )
// Centroid : removing it leaves parts of size <= n / 2,
//   so the centroid tree has depth O(log N)
// Every path u - v passes the centroid-tree LCA of u, v
// Path problems ( count pairs with dist <= k ) : in
//   decompose, after rem[c] = true, dfs the parts of c,
//   combine their depth lists, then recurse
// Point update / query ( nearest marked node ) :
//   mark(u)  : for x = u ; x ; x = cpar[x] :
//              best[x] = min(best[x], dist(x, u))
//   query(u) : min over the same x : best[x] + dist(x, u)
//   dist with @{lca} LCA
struct CENTROID {
  int n;
  vector<vector<int>> edge;
  vector<int> siz, cpar;
  vector<bool> rem;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v ){
    edge[u].pb(v), edge[v].pb(u);
  }
  int calc( int u, int p ){
    siz[u] = 1;
    for( int v : edge[u] ){
      if( v != p && !rem[v] ) siz[u] += calc(v, u);
    }
    return siz[u];
  }
  int find( int u, int p, int tot ){
    for( int v : edge[u] ){
      if( v == p || rem[v] ) continue;
      if( 2 * siz[v] > tot ) return find(v, u, tot);
    }
    return u;
  }
  void decompose( int u, int p ){
    int c = find(u, 0, calc(u, 0));
    cpar[c] = p, rem[c] = true;
    // solve the paths through c here
    for( int v : edge[c] ) if( !rem[v] ) decompose(v, c);
  }
  void build(){
    siz.as(n + 1, 0), cpar.as(n + 1, 0);
    rem.as(n + 1, false), decompose(1, 0);
  }
};
