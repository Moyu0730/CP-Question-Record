// Time Complexity $O(N+M)$
// Usage : TARJAN tj; tj.init(n); tj.run();
// scc[u] in [1, amt], in reverse topological order
// low[u] : smallest t[] reachable by a back edge
// t[u] == low[u] : u is the root of an SCC
// Condensation : edge u ⮕ v with scc[u] != scc[v]
struct TARJAN {
  int n, amt, dfsTime, t[MAXN], low[MAXN], scc[MAXN];
  bool inStk[MAXN];
  vector<vector<int>> edge;
  stack<int> stk;
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v ){ edge[u].pb(v); }
  void dfs( int root ){
    t[root] = low[root] = ++dfsTime;
    stk.push(root);
    inStk[root] = true;
    for( auto v : edge[root] ){
      if( !t[v] ){
        dfs(v);
        low[root] = min(low[root], low[v]);
      }else if( inStk[v] ){
        low[root] = min(low[root], t[v]);
      }
    }
    if( t[root] == low[root] ){
      amt++;
      int nxt;
      do{
        nxt = stk.top();
        stk.pop();
        inStk[nxt] = false;
        scc[nxt] = amt;
      }while( nxt != root );
    }
  }
  int run(){
    MEM(t, 0);
    dfsTime = amt = 0;
    for( int i = 1 ; i <= n ; ++i ){
      if( !t[i] ) dfs(i);
    }
    return amt;
  }
};
