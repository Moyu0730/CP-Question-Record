// Time Complexity $O(N\log N)$
// Must be used with @{point} 2D Point
// Usage : ld d = closest_pair(p); ( p.sz >= 2 )
// Sweep by x, the set holds points with x within d
//   ordered by y, only |dy| < d can improve ( few )
// Integer points : same code with int and d^2
ld closest_pair( vector<Pt> p ){
  sort(ALL(p), []( Pt a, Pt b ){ return a.x < b.x; });
  set<pair<ld, ld>> s; // ( y, x )
  ld d = 1e30;
  for( int i = 0, l = 0 ; i < (int)p.sz ; ++i ){
    for( ; p[i].x - p[l].x >= d ; ++l ){
      s.erase({p[l].y, p[l].x});
    }
    auto it = s.lower_bound({p[i].y - d, -1e30});
    for( ; it != s.end() && it->F < p[i].y + d ; ++it ){
      Pt q(it->S, it->F);
      d = min(d, sqrtl(( p[i] - q ) * ( p[i] - q )));
    }
    s.insert({p[i].y, p[i].x});
  }
  return d;
}
