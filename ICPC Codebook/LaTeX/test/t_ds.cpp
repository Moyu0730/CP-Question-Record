#include <ext/pb_ds/assoc_container.hpp> // must come before #define int
#include "prelude.h"
#include "../src/1-ds/seg.cpp"
#include "../src/1-ds/trie.cpp"
#include "../src/1-ds/dsu.cpp"
#include "../src/1-ds/chash.cpp"
#include "../src/1-ds/bit.cpp"
#include "../src/5-math/disc.cpp"
#include "../src/1-ds/inversion.cpp"
mt19937_64 rng(1);
int rnd( int l, int r ){ return uniform_int_distribution<int>(l, r)(rng); }
SEG<int> seg; TRIE trie; DSU<int> dsu; BIT<int> bit; INVERSION inv;
int arr[2005];
signed main(){
  // segment tree : range add, range sum
  for( int t = 0 ; t < 50 ; ++t ){
    int n = rnd(1, 60);
    vector<int> b(n + 1);
    for( int i = 1 ; i <= n ; ++i ) arr[i] = b[i] = rnd(-100, 100);
    seg.init(n, arr);
    for( int q = 0 ; q < 300 ; ++q ){
      int l = rnd(1, n), r = rnd(l, n);
      if( rnd(0, 1) ){
        int v = rnd(-50, 50);
        seg.update(l, r, v);
        for( int i = l ; i <= r ; ++i ) b[i] += v;
      }else{
        int s = 0;
        for( int i = l ; i <= r ; ++i ) s += b[i];
        assert(seg.query(l, r) == s);
      }
    }
  }
  // trie
  trie.init();
  set<string> st;
  for( int i = 0 ; i < 3000 ; ++i ){
    string s;
    for( int k = rnd(1, 5) ; k-- ; ) s += char('a' + rnd(0, 3));
    if( rnd(0, 1) ){ trie.insert(s); st.insert(s); }
    else assert(trie.find(s) == st.count(s));
  }
  // dsu
  for( int t = 0 ; t < 30 ; ++t ){
    int n = rnd(1, 50);
    dsu.init(n);
    vector<int> lab(n + 1);
    iota(ALL(lab), 0);
    for( int q = 0 ; q < 100 ; ++q ){
      int a = rnd(1, n), b2 = rnd(1, n);
      dsu.comb(a, b2);
      int la = lab[a], lb = lab[b2];
      for( auto &x : lab ) if( x == lb ) x = la;
      int c = rnd(1, n), d = rnd(1, n);
      assert(( dsu.query(c) == dsu.query(d) ) == ( lab[c] == lab[d] ));
      assert(dsu.SZ(c) == count(lab.begin() + 1, lab.end(), lab[c]));
      assert(dsu.sz == (int)set<int>(lab.begin() + 1, lab.end()).sz);
    }
  }
  // custom hash
  unordered_map<int, int, HASH> mp;
  unordered_map<pii, int, HASH> mp2;
  __gnu_pbds::gp_hash_table<int, int, HASH> gp;
  for( int i = 0 ; i < 100000 ; ++i ){
    mp[i << 20] += i; mp2[{i, -i}] = i; gp[i * 7] = i;
  }
  assert(mp[5 << 20] == 5 && mp2[pii(7, -7)] == 7 && gp[21] == 3);
  // bit + lower_bound ( order statistics )
  for( int t = 0 ; t < 30 ; ++t ){
    int n = rnd(1, 80);
    bit.init(n);
    vector<int> cnt(n + 1);
    for( int q = 0 ; q < 300 ; ++q ){
      int x = rnd(1, n);
      if( rnd(0, 2) || !cnt[x] ){ bit.update(x, 1); cnt[x]++; }
      else{ bit.update(x, -1); cnt[x]--; }
      int l = rnd(1, n), r = rnd(1, n), s = 0;
      for( int i = l ; i <= r ; ++i ) s += cnt[i];
      assert(bit.sum(l, r) == s);
      int tot = accumulate(ALL(cnt), 0LL);
      if( tot ){
        int k = rnd(1, tot), acc = 0, ans = 0;
        for( int i = 1 ; i <= n ; ++i ){
          acc += cnt[i];
          if( acc >= k ){ ans = i; break; }
        }
        assert(bit.lower_bound(k) == ans);
      }
    }
  }
  // inversion count
  for( int t = 0 ; t < 50 ; ++t ){
    int n = rnd(1, 200), brute = 0;
    for( int i = 1 ; i <= n ; ++i ) arr[i] = rnd(-1e12, 1e12) / ( rnd(0, 1) ? 1 : 1e11 );
    for( int i = 1 ; i <= n ; ++i )
      for( int j = i + 1 ; j <= n ; ++j ) brute += arr[i] > arr[j];
    assert(inv.run(n, arr) == brute);
  }
  cout << "OK\n";
}
