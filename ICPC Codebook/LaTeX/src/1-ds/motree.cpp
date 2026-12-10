// Time Complexity $O((N+Q)\sqrt{N})$
// Must be used with @{lca} LCA
// Usage : MOTREE mt; mt.init(n, q, col); add_edge(u, v);
//         mt.build(root); mt.add_query(u, v, id);
//         mt.run(); answer is mt.ans[id]
// Example : number of distinct colors on path u - v
// Euler tour with in / out, every node appears twice,
//   pos 1..2n, ord[pos] = node
// Path u - v ( in[u] <= in[v] ), w = lca(u, v) :
//   w == u : range [ in[u], in[v] ]
//   else   : range [ out[u], in[v] ] plus node w
// add and del are both toggle : a node inside the
//   range twice is not on the path
struct MOTREE {
  struct QUERY { int l, r, w, id; };
  int n, B, timer, cur, *col;
  vector<int> in, out, ord, cnt, ans;
  vector<bool> vis;
  vector<QUERY> qs;
  LCA lca;
  void init( int _n, int q, int *_col ){
    n = _n, col = _col;
    B = max(1LL, (int)( 2 * n / sqrt(q + 1) ));
    in.as(n + 1, 0), out.as(n + 1, 0);
    ord.as(2 * n + 1, 0);
    cnt.as(n + 1, 0), ans.as(q, 0), vis.as(n + 1, false);
    qs.cr; lca.init(n);
  }
  void add_edge( int u, int v ){ lca.add_edge(u, v); }
  void dfs( int u, int p ){
    in[u] = ++timer, ord[timer] = u;
    for( int v : lca.edge[u] ) if( v != p ) dfs(v, u);
    out[u] = ++timer, ord[timer] = u;
  }
  void build( int root ){
    timer = 0, dfs(root, 0), lca.build(root);
  }
  void add_query( int u, int v, int id ){
    if( in[u] > in[v] ) swap(u, v);
    int w = lca.query(u, v);
    if( w == u ) qs.pb({in[u], in[v], 0, id});
    else qs.pb({out[u], in[v], w, id});
  }
  void toggle( int u ){ // col[u] in [0, n]
    if( vis[u] ){ if( --cnt[col[u]] == 0 ) cur--; }
    else if( cnt[col[u]]++ == 0 ) cur++;
    vis[u] = !vis[u];
  }
  void run(){
    sort(ALL(qs), [&]( const QUERY &x, const QUERY &y ){
      if( x.l / B != y.l / B ) return x.l < y.l;
      return ( x.l / B ) & 1 ? x.r > y.r : x.r < y.r;
    });
    int L = 1, R = 0;
    cur = 0;
    for( auto &q : qs ){
      while( R < q.r ) toggle(ord[++R]);
      while( L > q.l ) toggle(ord[--L]);
      while( R > q.r ) toggle(ord[R--]);
      while( L < q.l ) toggle(ord[L++]);
      if( q.w ) toggle(q.w);
      ans[q.id] = cur;
      if( q.w ) toggle(q.w);
    }
  }
};
