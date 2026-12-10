// Time Complexity $O(V^3)$
// Usage : FLOYD fw; fw.init(n); fw.run();
// Negative cycle exists iff dis[i][i] < 0
// dis[i][j] : shortest i ⮕ j, k is the middle node
// Loop order must be k, i, j
// MAXV = 505 : $O(V^3)$ ~ 1.25e8 operations
struct FLOYD {
  static const int MAXV = 505;
  int n, dis[MAXV][MAXV];
  void init( int _n ){
    n = _n;
    MEM(dis, 0x3f);
    for( int i = 1 ; i <= n ; ++i ) dis[i][i] = 0;
  }
  void add_edge( int u, int v, int w ){
    dis[u][v] = min(dis[u][v], w);
  }
  void run(){
    for( int k = 1 ; k <= n ; ++k ){
      for( int i = 1 ; i <= n ; ++i ){
        for( int j = 1 ; j <= n ; ++j ){
          if( dis[i][k] == MEMLLINF ||
              dis[k][j] == MEMLLINF ) continue;
          dis[i][j] = min(dis[i][j],
                          dis[i][k] + dis[k][j]);
        }
      }
    }
  }
};
