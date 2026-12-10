#include "prelude.h"
#include "../src/7-dp/aliens.cpp"
#include "../src/8-string/zfunc.cpp"
#include "../src/8-string/manacher.cpp"
#include "../src/8-string/sa.cpp"
#include "../src/8-string/aho.cpp"
#include "../src/8-string/pam.cpp"
#include "../src/8-string/sam.cpp"
#include "../src/9-classic/dlx.cpp"
mt19937_64 rng(12);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
string rstr( int n, int A ){ string s; for( int i = 0 ; i < n ; ++i ) s += char('a' + rnd(0, A - 1)); return s; }
int occ( const string &s, const string &p ){
  int c = 0;
  for( size_t i = 0 ; i + p.sz <= s.sz ; ++i ) c += s.compare(i, p.sz, p) == 0;
  return c;
}
signed main(){
  // aliens : exactly k disjoint subarrays
  for( int t = 0 ; t < 3000 ; ++t ){
    n = rnd(1, 12);
    for( int i = 1 ; i <= n ; ++i ) a[i] = rnd(-10, 10);
    const int NEG = -1e18;
    vector<int> d0(n + 1, NEG), d1(n + 1, NEG);
    d0[0] = 0;
    for( int i = 1 ; i <= n ; ++i ){
      vector<int> e0(n + 1, NEG), e1(n + 1, NEG);
      for( int j = 0 ; j <= n ; ++j ){
        e0[j] = max(d0[j], d1[j]);
        int b = d1[j];
        if( j ) b = max({b, d0[j - 1], d1[j - 1]});
        if( b > NEG ) e1[j] = b + a[i];
      }
      d0 = e0, d1 = e1;
    }
    for( int k = 1 ; k <= n ; ++k ) assert(aliens(k, -1000, 1000) == max(d0[k], d1[k]));
  }
  // z function, manacher
  for( int t = 0 ; t < 2000 ; ++t ){
    string s = rstr(rnd(0, 40), rnd(1, 3));
    int n = s.sz;
    auto z = z_func(s);
    for( int i = 0 ; i < n ; ++i ){
      int k = 0;
      while( i + k < n && s[k] == s[i + k] ) k++;
      assert(z[i] == k);
    }
    auto d = manacher(s);
    assert((int)d.sz == 2 * n + 1);
    for( int i = 0 ; i <= 2 * n ; ++i ){
      int best = 0;
      for( int len = 0 ; len <= n ; ++len ){
        if( ( len % 2 ) != ( i % 2 ) ) continue; // odd length at odd i
        int st = ( i - len ) / 2;
        if( i - len < 0 || st + len > n || ( i - len ) % 2 ) continue;
        string sub = s.substr(st, len);
        if( sub == string(sub.rbegin(), sub.rend()) ) best = len;
      }
      assert(d[i] - 1 == best);
      if( best ) assert(( i - d[i] + 1 ) / 2 == ( i - best ) / 2);
    }
  }
  // suffix array + lcp
  for( int t = 0 ; t < 2000 ; ++t ){
    string s = rstr(rnd(0, 60), rnd(1, 4));
    int n = s.sz;
    SUFFIX sf(s);
    vector<int> ref(n + 1);
    iota(ALL(ref), 0);
    sort(ALL(ref), [&]( int x, int y ){ return s.substr(x) < s.substr(y); });
    assert(sf.sa == ref);
    for( int i = 1 ; i <= n ; ++i ){
      int x = ref[i - 1], y = ref[i], k = 0;
      while( x + k < n && y + k < n && s[x + k] == s[y + k] ) k++;
      assert(sf.lcp[i] == k);
      assert(sf.rk[ref[i]] == i);
    }
  }
  // aho-corasick
  for( int t = 0 ; t < 1000 ; ++t ){
    int A = rnd(1, 3);
    AC ac; ac.init();
    vector<string> ps(rnd(1, 10));
    vector<int> e;
    for( auto &p : ps ) p = rstr(rnd(1, 5), A), e.pb(ac.insert(p));
    ac.build();
    string s = rstr(rnd(0, 80), A);
    ac.count(s);
    for( int i = 0 ; i < (int)ps.sz ; ++i ) assert(ac.cnt[e[i]] == occ(s, ps[i]));
  }
  // palindromic tree
  for( int t = 0 ; t < 1000 ; ++t ){
    string s = rstr(rnd(0, 40), rnd(1, 3));
    PAM pt; pt.init();
    for( char c : s ) pt.add(c);
    for( int u = (int)pt.len.sz - 1 ; u >= 2 ; --u ) pt.cnt[pt.fail[u]] += pt.cnt[u];
    set<string> pals;
    for( int i = 0 ; i < (int)s.sz ; ++i ) for( int j = i ; j < (int)s.sz ; ++j ){
      string sub = s.substr(i, j - i + 1);
      if( sub == string(sub.rbegin(), sub.rend()) ) pals.insert(sub);
    }
    assert((int)pt.len.sz - 2 == (int)pals.sz);
    // reconstruct node strings by DFS from roots
    function<void( int, string )> dfs = [&]( int u, string cur ){
      if( u >= 2 ) assert(pals.count(cur) && pt.cnt[u] == occ(s, cur) && pt.len[u] == (int)cur.sz);
      for( int c = 0 ; c < 26 ; ++c ){
        int v = pt.nx[u][c];
        if( !v ) continue;
        char ch = 'a' + c;
        dfs(v, u == 0 ? string(1, ch) : ch + cur + ch);
      }
    };
    dfs(0, ""), dfs(1, "");
  }
  // suffix automaton
  for( int t = 0 ; t < 1000 ; ++t ){
    string s = rstr(rnd(0, 40), rnd(1, 3));
    SAM m; m.init();
    for( char c : s ) m.extend(c);
    m.calc();
    set<string> subs;
    for( int i = 0 ; i < (int)s.sz ; ++i ) for( int j = i ; j < (int)s.sz ; ++j ) subs.insert(s.substr(i, j - i + 1));
    int dist = 0;
    for( int u = 1 ; u < (int)m.len.sz ; ++u ) dist += m.len[u] - m.len[m.link[u]];
    assert(dist == (int)subs.sz);
    assert((int)m.len.sz <= max(2LL, 2 * (int)s.sz));
    for( int q = 0 ; q < 30 ; ++q ){
      string p = rstr(rnd(1, 5), 3);
      int u = 0;
      for( char c : p ){ if( u == -1 ) break; u = m.nx[u][c - 'a'] ? m.nx[u][c - 'a'] : -1; }
      int o = occ(s, p);
      if( u == -1 ) assert(o == 0);
      else assert(m.cnt[u] == o && o > 0);
    }
  }
  // DLX exact cover vs brute
  for( int t = 0 ; t < 3000 ; ++t ){
    int m = rnd(1, 8), r = rnd(1, 12);
    vector<vector<int>> rows(r);
    for( auto &row : rows ){
      for( int c = 1 ; c <= m ; ++c ) if( rnd(0, 2) == 0 ) row.pb(c);
      if( row.empty() ) row.pb(rnd(1, m));
    }
    bool ref = false;
    for( int mask = 0 ; mask < ( 1 << r ) && !ref ; ++mask ){
      vector<int> c(m + 1, 0);
      for( int i = 0 ; i < r ; ++i ) if( mask >> i & 1 ) for( int x : rows[i] ) c[x]++;
      bool ok = true;
      for( int x = 1 ; x <= m ; ++x ) ok &= c[x] == 1;
      ref = ok;
    }
    DLX d; d.init(m);
    for( int i = 0 ; i < r ; ++i ) d.add_row(i, rows[i]);
    bool got = d.dfs();
    assert(got == ref);
    if( got ){
      vector<int> c(m + 1, 0);
      for( int i : d.ans ) for( int x : rows[i] ) c[x]++;
      for( int x = 1 ; x <= m ; ++x ) assert(c[x] == 1);
    }
  }
  // DLX sudoku ( hard puzzle )
  {
    string g = "800000000003600000070090200050007000000045700000100030001000068008500010090000400";
    DLX d; d.init(324);
    for( int cell = 0 ; cell < 81 ; ++cell ) for( int v = 0 ; v < 9 ; ++v ){
      if( g[cell] != '0' && g[cell] - '1' != v ) continue;
      int r = cell / 9, c = cell % 9, b = r / 3 * 3 + c / 3;
      d.add_row(cell * 9 + v, {cell + 1, 82 + r * 9 + v, 163 + c * 9 + v, 244 + b * 9 + v});
    }
    assert(d.dfs());
    string sol(81, '0');
    for( int x : d.ans ) sol[x / 9] = '1' + x % 9;
    assert(sol == "812753649943682175675491283154237896369845721287169534521974368438526917796318452");
  }
  cout << "OK\n";
}
