// Time Complexity $O(N\log N)$
// Must be used with @{kruskal} Kruskal
// Usage: for( auto [w, u, v] : manhattan_mst(p) )
//          kr.add_edge(u + 1, v + 1, w);
// p[i] = {x, y}, returns at most 4N candidate edges,
//   the MST of them is the Manhattan MST
// Each point only links the nearest point in each of
//   its 8 octants, 4 sweeps by reflecting the plane
vector<array<int, 3>> manhattan_mst( vector<pii> p ){
  int n = p.sz;
  vector<int> id(n);
  vector<array<int, 3>> res;
  iota(ALL(id), 0);
  for( int k = 0 ; k < 4 ; ++k ){
    sort(ALL(id), [&]( int i, int j ){
      return p[i].F - p[j].F < p[j].S - p[i].S;
    });
    map<int, int> sweep;
    for( int i : id ){
      for( auto it = sweep.lower_bound(-p[i].S) ;
           it != sweep.end() ; sweep.erase(it++) ){
        int j = it->S, dx = p[i].F - p[j].F;
        int dy = p[i].S - p[j].S;
        if( dy > dx ) break;
        res.pb({dx + dy, i, j});
      }
      sweep[-p[i].S] = i;
    }
    for( auto &[x, y] : p ){
      if( k & 1 ) x = -x;
      else swap(x, y);
    } }
  return res;
}
