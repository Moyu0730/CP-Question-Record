// Time Complexity $O(V^2E)$
// Usage : DINIC din; din.init(n, s, t); din.flow();
// Nodes are in [0, n], s : source, t : sink
// add_edge(u, v, w) : directed edge, capacity w
//   and its reverse edge with capacity 0
// Undirected edge : add_edge twice ( u ⮕ v and v ⮕ u )
// bfs()  : build level graph from s
// dfs()  : push flow only along level + 1 edges
// iter[] : current arc, skip saturated edges
// level[t] == -1 after bfs() : no more paths
// flow() returns max flow = min cut capacity
// Unit capacity graph : $O(E\sqrt{V})$
// Bipartite matching : s ⮕ L ( 1 ), L ⮕ R ( 1 ),
//   R ⮕ t ( 1 ), answer = flow()
// Min cut : after flow(), S side = level[u] != -1
// Vertex capacity c : split v into v_in, v_out
//   and add v_in ⮕ v_out with capacity c
// Remaining capacity of edge : edge[u][k].flow
// Flow on edge = original capacity - remaining
// Multiple sources / sinks : super source S'
//   connects to each source with capacity LLINF
// Reuse : call init() again, it clears all edges
struct DINIC {
  struct EDGE {
    int v, flow, rev; // rev is the pos in reverse edge
  };
  int n, s, t;
  vector<int> level, iter; // sized n + 1, no MAXN memset
  vector<vector<EDGE>> edge;
  void init( int _n, int _s, int _t ){
    n = _n, s = _s, t = _t;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v, int w ){
    edge[u].pb({v, w, (int)edge[v].sz});
    edge[v].pb({u, 0, (int)edge[u].sz - 1});
  }
  bool bfs(){
    level.as(n + 1, -1);
    queue<int> q;
    q.push(s);
    level[s] = 0;
    while( !q.empty() ){
      int cnt = q.front();
      q.pop();
      for( auto i : edge[cnt] ){
        if( i.flow > 0 && level[i.v] == -1 ){
          level[i.v] = level[cnt] + 1;
          q.push(i.v);
        }
      }
    }
    return level[t] != -1;
  }
  int dfs( int cnt, int remFlow ){
    if( cnt == t ) return remFlow;
    int &k = iter[cnt];
    for( ; k < (int)edge[cnt].sz ; ++k ){
      auto &i = edge[cnt][k];
      if( i.flow > 0 && level[i.v] == level[cnt] + 1 ){
        int blockFlow = dfs(i.v, min(remFlow, i.flow));
        if( blockFlow > 0 ){
          i.flow -= blockFlow;
          edge[i.v][i.rev].flow += blockFlow;
          return blockFlow;
        }
      }
    }
    return 0;
  }
  int flow(){
    int res = 0;
    while( bfs() ){
      iter.as(n + 1, 0);
      while( int f = dfs(s, LLINF) ) res += f;
    }
    return res;
  }
};
