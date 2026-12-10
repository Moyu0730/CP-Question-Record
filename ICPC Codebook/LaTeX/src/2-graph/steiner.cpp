// Time Complexity $O(3^K N + 2^K M\log M)$
// Usage : STEINER st; st.init(n); st.add_edge(u, v, w);
//         int cost = st.run(terminals); ( K >= 1 )
// Minimum weight tree connecting all K terminals,
//   K <= ~10, any other node may be used
// dp[mask][v] : min tree that contains the terminals
//   in mask and the node v
//   1. merge at v : dp[s][v] + dp[mask ^ s][v]
//   2. grow along edges : Dijkstra inside each mask
// Node weights : add the weight when entering a node
// Answer >= MEMLLINF : the terminals are disconnected
struct STEINER {
  int n;
  vector<vector<pii>> edge;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v, int w ){
    edge[u].pb({v, w}), edge[v].pb({u, w});
  }
  int run( const vector<int> &ter ){
    int K = ter.sz, full = ( 1LL << K ) - 1;
    vector<vector<int>> dp(full + 1,
                           vector<int>(n + 1, MEMLLINF));
    for( int i = 0 ; i < K ; ++i ){
      dp[1LL << i][ter[i]] = 0;
    }
    for( int mask = 1 ; mask <= full ; ++mask ){
      auto &d = dp[mask];
      for( int s = ( mask - 1 ) & mask ; s ;
           s = ( s - 1 ) & mask ){
        for( int v = 1 ; v <= n ; ++v ){
          d[v] = min(d[v], dp[s][v] + dp[mask ^ s][v]);
        }
      }
      priority_queue<pii, vector<pii>, greater<pii>> pq;
      for( int v = 1 ; v <= n ; ++v ) pq.push({d[v], v});
      while( !pq.empty() ){
        auto [du, u] = pq.top();
        pq.pop();
        if( du > d[u] ) continue;
        for( auto [v, w] : edge[u] ){
          if( du + w < d[v] ){
            d[v] = du + w, pq.push({d[v], v});
          }
        }
      }
    }
    return *min_element(ALL(dp[full]));
  }
};
