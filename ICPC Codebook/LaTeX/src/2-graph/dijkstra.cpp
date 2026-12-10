// Time Complexity $O((E+V)\log V)$
// Usage : DIJKSTRA dij; dij.init(n); dij.run(root);
// dis[v] == MEMLLINF if unreachable
// Non-negative weights only, else Bellman-Ford
// Undirected : add_edge(u, v, w), add_edge(v, u, w)
// Lazy deletion : skip when d > dis[node]
// Path : record pre[v] = node when relaxing
// Multi-source : push all sources with dis = 0
// pq top is the smallest d ( greater<pii> )
// run() calls MEM on the whole dis array
struct DIJKSTRA {
  int n, dis[MAXN];
  vector<vector<pii>> edge; // {v, w}
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v, int w ){
    edge[u].pb({v, w});
  }
  void run( int root ){
    MEM(dis, 0x3f);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    dis[root] = 0;
    pq.push({0, root});
    while( !pq.empty() ){
      auto [d, node] = pq.top();
      pq.pop();
      if( d > dis[node] ) continue;
      for( auto [v, w] : edge[node] ){
        if( d + w < dis[v] ){
          dis[v] = d + w;
          pq.push({dis[v], v});
        }
      }
    }
  }
};
