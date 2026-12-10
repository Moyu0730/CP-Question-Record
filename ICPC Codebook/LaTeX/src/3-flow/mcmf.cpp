// Time Complexity $O(F \cdot VE)$ worst, fast in practice
// Usage : MCMF mf; mf.init(n, s, t);
//         mf.add_edge(u, v, cap, cost); ( nodes 0..n )
//         auto [flow, cost] = mf.run();
// Min cost among all MAX flows ( flow first, then cost )
// Each round : SPFA shortest path by cost in the
//   residual graph, push the bottleneck along it
// Negative costs are fine, negative cycles are NOT
// Max cost : negate every cost, answer = -cost
// Flow exactly k : new source s' with s' ⮕ s ( cap k )
// Min cost with any flow : stop when dis[t] >= 0
// Assignment : s ⮕ L ( cap 1, cost 0 ), L ⮕ R ( 1, c ),
//   R ⮕ t ( 1, 0 )
struct MCMF {
  struct EDGE { int v, cap, cost, rev; };
  int n, s, t;
  vector<vector<EDGE>> edge;
  vector<int> dis, pv, pe;
  vector<bool> inq;
  void init( int _n, int _s, int _t ){
    n = _n, s = _s, t = _t, edge.as(n + 1, {});
  }
  void add_edge( int u, int v, int cap, int cost ){
    edge[u].pb({v, cap, cost, (int)edge[v].sz});
    edge[v].pb({u, 0, -cost, (int)edge[u].sz - 1});
  }
  bool spfa(){
    dis.as(n + 1, LLINF), pv.as(n + 1, -1);
    pe.as(n + 1, -1);
    inq.as(n + 1, false);
    queue<int> q;
    q.push(s), dis[s] = 0;
    while( !q.empty() ){
      int u = q.front();
      q.pop(), inq[u] = false;
      for( int k = 0 ; k < (int)edge[u].sz ; ++k ){
        auto &e = edge[u][k];
        if( e.cap > 0 && dis[u] + e.cost < dis[e.v] ){
          dis[e.v] = dis[u] + e.cost;
          pv[e.v] = u, pe[e.v] = k;
          if( !inq[e.v] ) inq[e.v] = true, q.push(e.v);
        }
      }
    }
    return dis[t] != LLINF;
  }
  pii run(){
    int flow = 0, cost = 0;
    while( spfa() ){
      int f = LLINF;
      for( int v = t ; v != s ; v = pv[v] ){
        f = min(f, edge[pv[v]][pe[v]].cap);
      }
      for( int v = t ; v != s ; v = pv[v] ){
        auto &e = edge[pv[v]][pe[v]];
        e.cap -= f, edge[v][e.rev].cap += f;
      }
      flow += f, cost += f * dis[t];
    }
    return {flow, cost};
  }
};
