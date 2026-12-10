// Time Complexity $O(E\sqrt{V})$
// Usage : HK hk; hk.init(nl, nr); hk.add_edge(l, r);
//         int m = hk.run(); ( left 1..nl, right 1..nr )
// ml[l] : right partner of l, mr[r] : left partner of r,
//   0 = unmatched
// Hopcroft-Karp : BFS layers from free left nodes, then
//   DFS finds vertex-disjoint shortest augmenting paths
// Konig : min vertex cover = max matching
// Max independent set = nl + nr - max matching
// Min edge cover = V - max matching ( no isolated node )
// DAG min path cover = n - matching of u ⮕ v' graph
// Simpler O(VE) Kuhn : dfs(l) from every l with a vis[]
struct HK {
  int nl, nr;
  vector<vector<int>> g;
  vector<int> ml, mr, dis;
  void init( int _nl, int _nr ){
    nl = _nl, nr = _nr, g.as(nl + 1, {});
  }
  void add_edge( int l, int r ){ g[l].pb(r); }
  bool bfs(){
    queue<int> q;
    dis.as(nl + 1, -1);
    for( int l = 1 ; l <= nl ; ++l ){
      if( !ml[l] ) dis[l] = 0, q.push(l);
    }
    bool found = false;
    while( !q.empty() ){
      int l = q.front();
      q.pop();
      for( int r : g[l] ){
        int nx = mr[r];
        if( !nx ) found = true;
        else if( dis[nx] < 0 ){
          dis[nx] = dis[l] + 1, q.push(nx);
        }
      }
    }
    return found;
  }
  bool dfs( int l ){
    for( int r : g[l] ){
      int nx = mr[r];
      if( !nx || ( dis[nx] == dis[l] + 1 && dfs(nx) ) ){
        ml[l] = r, mr[r] = l;
        return true;
      }
    }
    dis[l] = -1; // dead end, skip it in this phase
    return false;
  }
  int run(){
    ml.as(nl + 1, 0), mr.as(nr + 1, 0);
    int res = 0;
    while( bfs() ){
      for( int l = 1 ; l <= nl ; ++l ){
        if( !ml[l] && dfs(l) ) res++;
      }
    }
    return res;
  }
};
