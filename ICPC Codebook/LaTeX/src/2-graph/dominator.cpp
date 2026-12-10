// Time Complexity $O((N+M)\log N)$
// Usage : DOMTREE dt; dt.init(n); dt.add_edge(u, v);
//         dt.run(root); then dt.idom[v]
// u dominates v : every path root ⮕ v passes through u
// idom[v] : the closest strict dominator of v,
//   idom[root] = root, 0 if v is unreachable
// Dominator tree : edge idom[v] ⮕ v ( directed graph )
// Lengauer-Tarjan on dfs numbers :
//   sdom = semi-dominator, fa / mn = path compression
// Use : critical nodes ( cut every root ⮕ v path )
struct DOMTREE {
  int n, timer;
  vector<vector<int>> g, rg, bkt;
  vector<int> dfn, rev, par, sdom, idom, fa, mn;
  void init( int _n ){
    n = _n;
    g.as(n + 1, {}), rg.as(n + 1, {}), bkt.as(n + 1, {});
  }
  void add_edge( int u, int v ){
    g[u].pb(v), rg[v].pb(u);
  }
  void dfs( int u ){
    dfn[u] = ++timer, rev[timer] = u;
    for( int v : g[u] ) if( !dfn[v] ) par[v] = u, dfs(v);
  }
  int find( int x ){
    if( fa[x] == x ) return x;
    int f = fa[x];
    fa[x] = find(f);
    if( sdom[mn[f]] < sdom[mn[x]] ) mn[x] = mn[f];
    return fa[x];
  }
  void run( int root ){
    timer = 0;
    for( auto v : {&dfn, &rev, &par, &sdom, &idom, &fa} ){
      v->as(n + 1, 0);
    }
    mn.as(n + 1, 0);
    dfs(root);
    for( int i = 1 ; i <= timer ; ++i ){
      sdom[i] = fa[i] = mn[i] = i;
    }
    for( int i = timer ; i >= 2 ; --i ){
      for( int v : rg[rev[i]] ){
        if( !dfn[v] ) continue;
        find(dfn[v]);
        sdom[i] = min(sdom[i], sdom[mn[dfn[v]]]);
      }
      bkt[sdom[i]].pb(i);
      int p = dfn[par[rev[i]]];
      fa[i] = p;
      for( int w : bkt[p] ){
        find(w);
        idom[w] = sdom[mn[w]] < sdom[w] ? mn[w] : p;
      }
      bkt[p].cr;
    }
    for( int i = 2 ; i <= timer ; ++i ){
      if( idom[i] != sdom[i] ) idom[i] = idom[idom[i]];
    }
    vector<int> res(n + 1, 0);
    res[root] = root;
    for( int i = 2 ; i <= timer ; ++i ){
      res[rev[i]] = rev[idom[i]];
    }
    idom = res;
  }
};
