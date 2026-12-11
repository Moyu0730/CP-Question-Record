// Time Complexity $O(N+M)$
// Usage: TARJAN tj; tj.init(n); tj.run();
// scc[u] in [1, amt], in reverse topological order
// low[u]: smallest dfn[] reachable by a back edge
// dfn[u] == low[u]: u is the root of an SCC
// Condensation: edge u ⮕ v with scc[u] != scc[v]
struct TARJAN {
  int n, amt, timer, dfn[MAXN], low[MAXN], scc[MAXN];
  bool in_stk[MAXN];
  vector<vector<int>> edge;
  stack<int> stk;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v ){ edge[u].pb(v); }
  void dfs( int u ){
    dfn[u] = low[u] = ++timer;
    stk.push(u);
    in_stk[u] = true;
    for( int v : edge[u] ){
      if( !dfn[v] ){
        dfs(v);
        low[u] = min(low[u], low[v]);
      }else if( in_stk[v] ){
        low[u] = min(low[u], dfn[v]);
      } }
    if( dfn[u] == low[u] ){
      ++amt;
      int nxt;
      do{
        nxt = stk.top();
        stk.pop();
        in_stk[nxt] = false;
        scc[nxt] = amt;
      }while( nxt != u );
    } }
  int run(){
    MEM(dfn, 0);
    timer = amt = 0;
    for( int i = 1 ; i <= n ; ++i ){
      if( !dfn[i] ) dfs(i);
    }
    return amt;
  } };
