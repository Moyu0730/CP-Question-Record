// Time Complexity $O(\log C)$ per insert / query
// Usage : LICHAO lc; lc.init(lo, hi);
//         lc.insert({k, m}); int y = lc.query(x);
// Max of lines y = k * x + m at integer x in [lo, hi]
// Min : insert {-k, -m}, answer = -query(x)
// Nodes are created on demand, so [lo, hi] can be
//   [-1e9, 1e9] without discretization
// Each node keeps the line that wins at its mid,
//   the loser goes down to the half where it may win
// Empty answer is -MEMLLINF, keep |k * x| < 4e18
// Segment ( line only on [l, r] ) : insert into the
//   O(log C) covering nodes, $O(\log^2 C)$
struct LICHAO {
  struct LINE {
    int k, m;
    int at( int x ){ return k * x + m; }
  };
  struct NODE { LINE ln; int l, r; };
  vector<NODE> t;
  int lo, hi;
  void init( int _lo, int _hi ){
    lo = _lo, hi = _hi;
    t.as(2, {{0, -MEMLLINF}, 0, 0}); // 0 : null, 1 : root
  }
  void insert( LINE nw ){ insert(1, lo, hi, nw); }
  void insert( int x, int l, int r, LINE nw ){
    int mid = l + ( r - l ) / 2;
    bool lef = nw.at(l) > t[x].ln.at(l);
    bool md = nw.at(mid) > t[x].ln.at(mid);
    if( md ) swap(t[x].ln, nw);
    if( l == r ) return;
    if( lef != md ){
      if( !t[x].l ) t[x].l = t.sz, t.pb(t[0]);
      insert(t[x].l, l, mid, nw);
    }else{
      if( !t[x].r ) t[x].r = t.sz, t.pb(t[0]);
      insert(t[x].r, mid + 1, r, nw);
    }
  }
  int query( int x ){
    int res = -MEMLLINF, cur = 1, l = lo, r = hi;
    while( cur ){
      res = max(res, t[cur].ln.at(x));
      int mid = l + ( r - l ) / 2;
      if( x <= mid ) cur = t[cur].l, r = mid;
      else cur = t[cur].r, l = mid + 1;
    }
    return res;
  }
};
