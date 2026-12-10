#include "prelude.h"
#include "../src/2-graph/scc.cpp"
#include "../src/2-graph/twosat.cpp"
#include "../src/2-graph/bcc.cpp"
#include "../src/2-graph/euler.cpp"
#include "../src/2-graph/dominator.cpp"
#include "../src/2-graph/dmst.cpp"
#include "../src/2-graph/mmc.cpp"
#include "../src/2-graph/maxclique.cpp"
#include "../src/2-graph/steiner.cpp"
mt19937_64 rng(7);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
// connectivity avoiding node `ban`, optional undirected adjacency
bool conn( const vector<vector<int>> &g, int a, int b, int ban ){
  vector<bool> vis(g.sz); vector<int> st = {a}; vis[a] = 1;
  while( st.sz ){ int u = st.back(); st.pop_back(); if( u == b ) return true;
    for( int v : g[u] ) if( v != ban && !vis[v] ){ vis[v] = 1; st.pb(v); } }
  return false;
}
TWOSAT ts; BCC bc; EULER eu; DOMTREE dt; DMST dm; MMC mc; MAXCLIQUE mq; STEINER sn;
signed main(){
  // 2-SAT vs brute
  for( int t = 0 ; t < 500 ; ++t ){
    int n = rnd(1, 6), m = rnd(1, 12);
    ts.init(n);
    vector<array<int, 4>> cl;
    for( int i = 0 ; i < m ; ++i ){
      array<int, 4> c = {rnd(1, n), rnd(0, 1), rnd(1, n), rnd(0, 1)};
      cl.pb(c); ts.either(c[0], c[1], c[2], c[3]);
    }
    bool any = false;
    for( int mask = 0 ; mask < ( 1 << n ) && !any ; ++mask ){
      bool ok = true;
      for( auto c : cl ) ok &= ( ( mask >> ( c[0] - 1 ) & 1 ) == c[1] ) || ( ( mask >> ( c[2] - 1 ) & 1 ) == c[3] );
      any |= ok;
    }
    bool r = ts.run();
    assert(r == any);
    if( r ) for( auto c : cl ) assert(ts.val[c[0]] == c[1] || ts.val[c[2]] == c[3]);
  }
  // BCC vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 9), m = rnd(0, 14);
    bc.init(n);
    vector<vector<int>> g(n + 1); vector<pii> es; vector<vector<int>> adjm(n + 1, vector<int>(n + 1));
    for( int i = 0 ; i < m ; ++i ){
      int u = rnd(1, n), v = rnd(1, n); if( u == v ) continue;
      bc.add_edge(u, v); g[u].pb(v); g[v].pb(u); es.pb({u, v}); adjm[u][v]++; adjm[v][u]++;
    }
    bc.run();
    for( int w = 1 ; w <= n ; ++w ){ // cut vertex
      bool cutb = false;
      for( int a = 1 ; a <= n ; ++a ) for( int b = 1 ; b <= n ; ++b )
        if( a != w && b != w && conn(g, a, b, 0) && !conn(g, a, b, w) ) cutb = true;
      assert(bc.cut[w] == cutb);
    }
    int nb = 0;
    for( auto [u, v] : es ) if( adjm[u][v] == 1 ){ // bridge iff removing disconnects
      vector<vector<int>> h(n + 1);
      for( auto [x, y] : es ) if( !( x == u && y == v ) ){ h[x].pb(y); h[y].pb(x); }
      if( !conn(h, u, v, 0) ) nb++;
    }
    assert((int)bc.bridges.sz == nb);
    vector<vector<bool>> share(n + 1, vector<bool>(n + 1));
    for( auto &c : bc.comps ) for( int a : c ) for( int b : c ) share[a][b] = 1;
    for( int a = 1 ; a <= n ; ++a ) for( int b = 1 ; b <= n ; ++b ){
      if( a == b ) continue;
      bool br = conn(g, a, b, 0) && ( adjm[a][b] > 0 );
      if( conn(g, a, b, 0) && !br ){
        br = true;
        for( int w = 1 ; w <= n ; ++w ) if( w != a && w != b && !conn(g, a, b, w) ) br = false;
      }
      assert(share[a][b] == br);
    }
  }
  // Euler : random walk graphs
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 8), m = rnd(0, 20); bool dir = rnd(0, 1);
    eu.init(n, dir);
    int s = rnd(1, n), cur = s; multiset<pii> es;
    vector<pii> list;
    for( int i = 0 ; i < m ; ++i ){ int v = rnd(1, n); list.pb({cur, v}); cur = v; }
    shuffle(ALL(list), rng);
    for( auto [u, v] : list ){ eu.add_edge(u, v); es.insert(dir ? pii(u, v) : pii(min(u, v), max(u, v))); }
    auto p = eu.run(s);
    assert((int)p.sz == m + 1 && p[0] == s);
    for( int i = 0 ; i < m ; ++i ){
      pii e = dir ? pii(p[i], p[i + 1]) : pii(min(p[i], p[i + 1]), max(p[i], p[i + 1]));
      auto it = es.find(e); assert(it != es.end()); es.erase(it);
    }
  }
  // dominator tree vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 9), m = rnd(0, 20);
    dt.init(n);
    vector<vector<int>> g(n + 1);
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n); dt.add_edge(u, v); g[u].pb(v); }
    dt.run(1);
    for( int v = 2 ; v <= n ; ++v ){
      if( !conn(g, 1, v, 0) ){ assert(dt.idom[v] == 0); continue; }
      vector<int> doms; // strict dominators
      for( int u = 1 ; u <= n ; ++u ) if( u != v && ( u == 1 || !conn(g, 1, v, u) ) ) doms.pb(u);
      // idom : the strict dominator dominated by all others ( the deepest )
      int id = dt.idom[v];
      assert(find(ALL(doms), id) != doms.end());
      for( int u : doms ) if( u != id ) assert(u == 1 || !conn(g, 1, id, u));
    }
    assert(dt.idom[1] == 1);
  }
  // directed MST vs brute
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 5), m = rnd(0, 12);
    dm.init(n);
    vector<array<int, 3>> es;
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n), w = rnd(-5, 20); dm.add_edge(u, v, w); es.pb({u, v, w}); }
    int best = LLINF;
    vector<int> pick(n + 1);
    function<void( int )> go = [&]( int v ){
      if( v > n ){
        int c = 0;
        for( int x = 2 ; x <= n ; ++x ) c += es[pick[x]][2];
        for( int x = 2 ; x <= n ; ++x ){ int y = x, steps = 0;
          while( y != 1 && steps <= n ){ y = es[pick[y]][0]; steps++; }
          if( y != 1 ) return; }
        best = min(best, c); return;
      }
      if( v == 1 ){ go(v + 1); return; }
      for( int i = 0 ; i < m ; ++i ) if( es[i][1] == v && es[i][0] != v ){ pick[v] = i; go(v + 1); }
    };
    go(1);
    assert(dm.run(1) == ( best == LLINF ? -1 : best ));
  }
  // min mean cycle vs brute ( simple cycles )
  for( int t = 0 ; t < 300 ; ++t ){
    int n = rnd(1, 5), m = rnd(0, 10);
    mc.init(n);
    vector<array<int, 3>> es;
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n), w = rnd(-10, 10); mc.add_edge(u, v, w); es.pb({u, v, w}); }
    pii best = {1, 0};
    auto better = [&]( pii a, pii b ){ return !b.S || a.F * b.S < b.F * a.S; };
    function<void( int, int, int, int, vector<bool>& )> dfs = [&]( int s, int u, int w, int len, vector<bool> &vis ){
      for( auto &e : es ) if( e[0] == u ){
        if( e[1] == s ){ pii c = {w + e[2], len + 1}; if( better(c, best) ) best = c; }
        else if( !vis[e[1]] && e[1] > s ){ vis[e[1]] = 1; dfs(s, e[1], w + e[2], len + 1, vis); vis[e[1]] = 0; }
      }
    };
    for( int s = 1 ; s <= n ; ++s ){ vector<bool> vis(n + 1); vis[s] = 1; dfs(s, s, 0, 0, vis); }
    pii r = mc.run();
    assert(r.S == best.S ? ( !r.S || r.F == best.F ) : ( r.S && best.S && r.F * best.S == best.F * r.S ));
  }
  // max clique vs brute
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(1, 14);
    mq.init(n);
    vector<int> adj(n);
    for( int u = 0 ; u < n ; ++u ) for( int v = u + 1 ; v < n ; ++v ) if( rnd(0, 2) ){ mq.add_edge(u, v); adj[u] |= 1 << v; adj[v] |= 1 << u; }
    int best = 0;
    for( int mask = 1 ; mask < ( 1 << n ) ; ++mask ){
      bool ok = true;
      for( int u = 0 ; u < n ; ++u ) if( mask >> u & 1 ) ok &= ( ( adj[u] | 1 << u ) & mask ) == mask;
      if( ok ) best = max(best, (int)__builtin_popcountll(mask));
    }
    assert(mq.run() == best);
    for( int a : mq.best ) for( int b : mq.best ) if( a != b ) assert(adj[a] >> b & 1);
  }
  // steiner vs brute ( MST of induced subgraphs )
  for( int t = 0 ; t < 200 ; ++t ){
    int n = rnd(1, 7), m = rnd(0, 14);
    sn.init(n);
    vector<array<int, 3>> es;
    for( int i = 0 ; i < m ; ++i ){ int u = rnd(1, n), v = rnd(1, n), w = rnd(1, 20); sn.add_edge(u, v, w); es.pb({u, v, w}); }
    vector<int> ter; int tm = 0;
    for( int v = 1 ; v <= n ; ++v ) if( rnd(0, 1) ){ ter.pb(v); tm |= 1 << v; }
    if( ter.empty() ){ ter.pb(1); tm = 2; }
    int best = MEMLLINF;
    for( int mask = 0 ; mask < ( 1 << ( n + 1 ) ) ; mask += 2 ){
      if( ( mask & tm ) != tm ) continue;
      sort(ALL(es), []( auto &a, auto &b ){ return a[2] < b[2]; });
      vector<int> f(n + 1); iota(ALL(f), 0);
      function<int( int )> fd = [&]( int x ){ return f[x] == x ? x : f[x] = fd(f[x]); };
      int c = 0, comps = __builtin_popcountll(mask);
      for( auto &e : es ) if( ( mask >> e[0] & 1 ) && ( mask >> e[1] & 1 ) && fd(e[0]) != fd(e[1]) ){ f[fd(e[0])] = fd(e[1]); c += e[2]; comps--; }
      if( comps == 1 ) best = min(best, c);
    }
    assert(sn.run(ter) == best || ( best == MEMLLINF && sn.run(ter) >= MEMLLINF ));
  }
  cout << "OK\n";
}
