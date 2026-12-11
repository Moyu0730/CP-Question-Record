// Time Complexity $O(V+E)$
// Usage: BFS01 bf; bf.init(n); bf.add_edge(u, v, w); bf.run(s);
// Weights 0 / 1 only: deque instead of priority_queue
// w = 0 goes to the front, w = 1 to the back
// dis[v] == LLINF if unreachable
struct BFS01 {
  int n;
  vector<vector<pii>> edge; // {v, w}
  vector<int> dis;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v, int w ){ edge[u].pb({v, w}); }
  void run( int s ){
    dis.as(n + 1, LLINF);
    deque<int> dq;
    dis[s] = 0, dq.pb(s);
    while( !dq.empty() ){
      int u = dq.front(); dq.pop_front();
      for( auto [v, w] : edge[u] ){
        if( dis[u] + w < dis[v] ){
          dis[v] = dis[u] + w;
          w ? dq.push_back(v) : dq.push_front(v);
        } } } } };
