// Time Complexity $O(log^2N)$ per path query
// Must be used with @{seg} Segment Tree
// Usage : HLD hld; hld.init(n);
//         hld.build(root, val); hld.path(u, v);
// hson[u] : child with the largest subtree
// chain : top node of the heavy chain of u
// id : dfs order, heavy child first, so every
//      chain is a contiguous range in SEG
// Any path crosses $O(\log N)$ chains
// path(u, v) : sum of node values on path u - v
// Path update : same loop, call seg.update
// Subtree of u : [ id, id + size - 1 ] of node[u]
// Edge values : store edge ( fa, u ) on node u, skip the LCA node
//   in the final segment ( query node[u].id + 1 .. node[v].id )
// LCA : the node with smaller depth after loop
// val[1..n] is copied into arr in dfs order
// Recursive dfs : use ulimit -s unlimited
struct HLD {
  struct NODE {
    int size, fa, depth, hson, id, chain;
  } node[MAXN];
  int n, timer, arr[MAXN];
  vector<vector<int>> edge;
  SEG<int> seg;
  void init( int _n ){
    n = _n;
    edge.cr; edge.rz(n + 5);
  }
  void add_edge( int u, int v ){
    edge[u].pb(v);
    edge[v].pb(u);
  }
  void build( int root, int *val ){ // val[1..n]
    timer = 0;
    node[0].size = 0;
    dfs(root, 0, 1);
    decomposition(root, root);
    for( int i = 1 ; i <= n ; ++i ){
      arr[node[i].id] = val[i];
    }
    seg.init(n, arr);
  }
  int dfs( int root, int fa, int dep ){
    node[root] = {1, fa, dep, 0, 0, 0};
    for( auto i : edge[root] ){
      if( i == fa ) continue;
      node[root].size += dfs(i, root, dep + 1);
      if( node[i].size > node[node[root].hson].size ){
        node[root].hson = i;
      }
    }
    return node[root].size;
  }
  void decomposition( int root, int chain ){
    node[root].chain = chain;
    node[root].id = ++timer;
    if( !node[root].hson ) return;
    decomposition(node[root].hson, chain);
    for( auto i : edge[root] ){
      if( i == node[root].fa || i == node[root].hson ){
        continue;
      }
      decomposition(i, i);
    }
  }
  int path( int u, int v ){
    int res = 0;
    while( node[u].chain != node[v].chain ){
      int cu = node[u].chain, cv = node[v].chain;
      if( node[cu].depth < node[cv].depth ){
        swap(u, v), swap(cu, cv);
      }
      res += seg.query(node[cu].id, node[u].id);
      u = node[cu].fa;
    }
    if( node[u].depth > node[v].depth ) swap(u, v);
    res += seg.query(node[u].id, node[v].id);
    return res;
  }
};
