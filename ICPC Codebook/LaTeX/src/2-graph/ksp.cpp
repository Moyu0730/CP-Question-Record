// Time Complexity $O((N+M)\log M + K\log K)$
// Usage: KSP ks; ks.init(n); ks.add_edge(u, v, w);
//         vector<int> d = ks.run(s, t, k); // 1-based
// d: lengths of the k shortest s ⮕ t walks (vertices
//   may repeat), fewer if there are not k, w >= 0
// Eppstein: dis[] = Dijkstra to t on the reversed graph,
//   a sidetrack u ⮕ v costs w + dis[v] - dis[u] >= 0
// h[u]: persistent leftist heap of the sidetracks on the
//   tree path u ⮕ t, a walk = a list of sidetracks
// Pop (d, x): next are x's heap children (replace x)
//   and the top of h[to[x]] (append after x)
// Simple paths only: Yen's algorithm instead
struct KSP {
  struct EDGE { int u, v, w; };
  int n;
  vector<EDGE> E;
  vector<vector<int>> edge, redge;
  vector<int> L, R, D, key, to;
  void init( int _n ){
    n = _n, E.cr, edge.as(n + 1, {}), redge.as(n + 1, {});
  }
  void add_edge( int u, int v, int w ){
    edge[u].pb(E.sz), redge[v].pb(E.sz), E.pb({u, v, w});
  }
  int new_node( int k, int v, int l, int r, int d ){
    L.pb(l), R.pb(r), D.pb(d), key.pb(k), to.pb(v);
    return key.sz - 1;
  }
  int merge( int a, int b ){
    if( !a || !b ) return a | b;
    if( key[a] > key[b] ) swap(a, b);
    int c = new_node(key[a], to[a], L[a], R[a], D[a]);
    int m = merge(R[c], b);
    R[c] = m;
    if( D[L[c]] < D[R[c]] ) swap(L[c], R[c]);
    D[c] = D[R[c]] + 1;
    return c;
  }
  vector<int> run( int s, int t, int k ){
    vector<int> dis(n + 1, LLINF), par(n + 1, -1), h(n + 1), ord;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    L.cr, R.cr, D.cr, key.cr, to.cr, new_node(0, 0, 0, 0, 0);
    D[0] = 0, dis[t] = 0, pq.push({0, t});
    while( !pq.empty() ){
      auto [d, v] = pq.top();
      pq.pop();
      if( d > dis[v] ) continue;
      ord.pb(v);
      for( int id : redge[v] ){
        auto [u, x, w] = E[id];
        if( d + w >= dis[u] ) continue;
        dis[u] = d + w, par[u] = id, pq.push({dis[u], u});
      } }
    for( int u : ord ){
      if( u != t ) h[u] = h[E[par[u]].v];
      for( int id : edge[u] ){
        auto [x, v, w] = E[id];
        if( id == par[u] || dis[v] == LLINF ) continue;
        int c = new_node(w + dis[v] - dis[u], v, 0, 0, 1);
        h[u] = merge(h[u], c);
      } }
    vector<int> res;
    if( dis[s] == LLINF || k <= 0 ) return res;
    res.pb(dis[s]);
    if( h[s] ) pq.push({dis[s] + key[h[s]], h[s]});
    while( (int)res.sz < k && !pq.empty() ){
      auto [d, x] = pq.top();
      pq.pop(), res.pb(d);
      for( int c : {L[x], R[x]} ){
        if( c ) pq.push({d - key[x] + key[c], c});
      }
      if( h[to[x]] ) pq.push({d + key[h[to[x]]], h[to[x]]});
    }
    return res;
  } };
