// Time Complexity exponential, fast for N <= ~100
// Usage : MAXCLIQUE mc; mc.init(n); mc.add_edge(u, v);
//         int k = mc.run(); ( nodes 0-based, mc.best )
// best : the vertices of one maximum clique
// Bron-Kerbosch on bitsets, pivot u with the most
//   neighbours in P, prune if |cur| + |P| <= |best|
// P : can still join, X : already tried ( no dup )
// Max independent set = max clique of the complement
// Min vertex cover = N - max independent set
struct MAXCLIQUE {
  static const int MAXV = 128;
  typedef bitset<MAXV> BS;
  int n;
  BS adj[MAXV];
  vector<int> best, cur;
  void init( int _n ){
    n = _n;
    for( int i = 0 ; i < n ; ++i ) adj[i].reset();
  }
  void add_edge( int u, int v ){
    adj[u][v] = adj[v][u] = 1;
  }
  void bk( BS P, BS X ){
    if( P.none() ){
      if( X.none() && cur.sz > best.sz ) best = cur;
      return;
    }
    if( cur.sz + P.count() <= best.sz ) return;
    BS PX = P | X;
    int piv = PX._Find_first(), mx = -1;
    for( int u = piv ; u < MAXV ; u = PX._Find_next(u) ){
      int c = ( P & adj[u] ).count();
      if( c > mx ) mx = c, piv = u;
    }
    BS cand = P & ~adj[piv];
    for( int v = cand._Find_first() ; v < MAXV ;
         v = cand._Find_next(v) ){
      cur.pb(v);
      bk(P & adj[v], X & adj[v]);
      cur.pop_back();
      P[v] = 0, X[v] = 1;
    }
  }
  int run(){
    best.cr, cur.cr;
    BS P;
    for( int i = 0 ; i < n ; ++i ) P[i] = 1;
    bk(P, BS());
    return best.sz;
  }
};
