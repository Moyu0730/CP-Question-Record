// Time Complexity $O(\log N)$ amortized per operation
// Usage : LCT lct; lct.init(n); lct.set_val(u, x);
//   lct.link(u, v); lct.cut(u, v); lct.connected(u, v);
//   int s = lct.path_sum(u, v); ( 1-based nodes )
// A forest that changes : link / cut edges online,
//   query aggregates on the path u - v
// Each preferred path is a splay tree ordered by depth,
//   fa[] of a splay root points to the path's parent
// access(x) : make root ⮕ x one preferred path
// make_root(x) : access, then reverse ( x is shallowest )
// link(u, v) : u, v must be in different trees
// cut(u, v)  : does nothing if u - v is not an edge
// Max / xor on path : change sum and pull()
// Subtree sums need extra "virtual children" sums
struct LCT {
  vector<array<int, 2>> ch;
  vector<int> fa, val, sum, stk;
  vector<bool> rev;
  void init( int n ){
    ch.as(n + 1, {0, 0}), fa.as(n + 1, 0);
    val.as(n + 1, 0), sum.as(n + 1, 0), rev.as(n + 1, 0);
  }
  bool is_root( int x ){
    return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
  }
  void pull( int x ){
    sum[x] = sum[ch[x][0]] + sum[ch[x][1]] + val[x];
  }
  void flip( int x ){
    swap(ch[x][0], ch[x][1]), rev[x] = !rev[x];
  }
  void push( int x ){
    if( !rev[x] ) return;
    for( int c : ch[x] ) if( c ) flip(c);
    rev[x] = false;
  }
  void rotate( int x ){
    int y = fa[x], z = fa[y], k = ch[y][1] == x;
    if( !is_root(y) ) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[y][k] = ch[x][!k];
    if( ch[x][!k] ) fa[ch[x][!k]] = y;
    ch[x][!k] = y, fa[y] = x;
    pull(y), pull(x);
  }
  void splay( int x ){
    stk = {x};
    for( int y = x ; !is_root(y) ; y = fa[y] ){
      stk.pb(fa[y]);
    }
    while( stk.sz ) push(stk.back()), stk.pop_back();
    while( !is_root(x) ){
      int y = fa[x], z = fa[y];
      if( !is_root(y) ){
        int a = ch[y][1] == x, b = ch[z][1] == y;
        rotate(a == b ? y : x); // zig-zig : y first
      }
      rotate(x);
    }
  }
  void access( int x ){
    for( int last = 0 ; x ; last = x, x = fa[x] ){
      splay(x), ch[x][1] = last, pull(x);
    }
  }
  void make_root( int x ){ access(x), splay(x), flip(x); }
  int find_root( int x ){
    access(x), splay(x);
    while( ch[x][0] ) push(x), x = ch[x][0];
    splay(x);
    return x;
  }
  bool connected( int u, int v ){
    return find_root(u) == find_root(v);
  }
  void link( int u, int v ){ make_root(u), fa[u] = v; }
  void cut( int u, int v ){
    make_root(u), access(v), splay(v);
    if( ch[v][0] == u && !ch[u][1] ){
      ch[v][0] = fa[u] = 0, pull(v);
    }
  }
  int path_sum( int u, int v ){
    make_root(u), access(v), splay(v);
    return sum[v];
  }
  void set_val( int x, int w ){
    splay(x), val[x] = w, pull(x);
  }
};
