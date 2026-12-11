// Time Complexity $O(log^2N)$ per path query
// Must be used with @{seg} Segment Tree
// Usage: HLD hld; hld.init(n);
//         hld.build(root, val); hld.path(u, v);
// hson[u]: child with the largest subtree
// chain: top node of the heavy chain of u
// id: dfs order, heavy child first, so every
//      chain is a contiguous range in SEG
// Any path crosses $O(\log N)$ chains
// path(u, v): sum of node values on path u - v
// Path update: same loop, call seg.update
// Subtree of u: [ id, id + siz - 1 ] of node[u]
// Edge values: store edge (fa, u) on node u, skip the LCA node
//   in the final segment (query node[u].id + 1 .. node[v].id)
// LCA: the node with smaller depth after loop
// val[1..n] is copied into arr in dfs order
// Recursive dfs: use ulimit -s unlimited
struct HLD {
  struct NODE {
    int siz, fa, dep, hson, id, chain;
  } node[MAXN];
  int n, timer, arr[MAXN];
  vector<vector<int>> edge;
  SEG<int> seg;
  void init( int _n ){ n = _n, edge.as(n + 1, {}); }
  void add_edge( int u, int v ){
    edge[u].pb(v), edge[v].pb(u);
  }
  void build( int root, int *val ){ // val[1..n]
    timer = 0;
    node[0].siz = 0;
    dfs(root, 0, 1);
    decomposition(root, root);
    for( int i = 1 ; i <= n ; ++i ){
      arr[node[i].id] = val[i];
    }
    seg.init(n, arr);
  }
  int dfs( int u, int p, int d ){
    node[u] = {1, p, d, 0, 0, 0};
    for( int v : edge[u] ){
      if( v == p ) continue;
      node[u].siz += dfs(v, u, d + 1);
      if( node[v].siz > node[node[u].hson].siz ){
        node[u].hson = v;
      } }
    return node[u].siz;
  }
  void decomposition( int u, int chain ){
    node[u].chain = chain;
    node[u].id = ++timer;
    if( !node[u].hson ) return;
    decomposition(node[u].hson, chain);
    for( int v : edge[u] ){
      if( v == node[u].fa || v == node[u].hson ){
        continue;
      }
      decomposition(v, v);
    } }
  int path( int u, int v ){
    int res = 0;
    while( node[u].chain != node[v].chain ){
      int cu = node[u].chain, cv = node[v].chain;
      if( node[cu].dep < node[cv].dep ){
        swap(u, v), swap(cu, cv);
      }
      res += seg.query(node[cu].id, node[u].id);
      u = node[cu].fa;
    }
    if( node[u].dep > node[v].dep ) swap(u, v);
    res += seg.query(node[u].id, node[v].id);
    return res;
  } };
