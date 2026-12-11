// Time Complexity $O(|S|\Sigma)$
// Usage: SAM m; m.init(); for( char c : s ) m.extend(c);
//         m.calc(); (cnt[u] = occurrences)
// State = substrings with the same endpos set,
//   len[u]: longest one, link[u]: suffix link,
//   shortest one has length len[link[u]] + 1
// At most 2|s| states, 3|s| transitions
// Distinct substrings: sum of len[u] - len[link[u]]
// Is t a substring: walk nxt from state 0
// LCS of s and t: walk t on SAM(s), on a miss go to
//   link until a move exists, keep the current length
// Occurrences of t: cnt of the state reached by t
struct SAM {
  vector<array<int, 26>> nxt;
  vector<int> len, link, cnt;
  int last;
  int new_node( int l, int lk ){
    nxt.pb({}), len.pb(l), link.pb(lk), cnt.pb(0);
    return nxt.sz - 1;
  }
  void init(){
    nxt.cr, len.cr, link.cr, cnt.cr;
    last = new_node(0, -1);
  }
  void extend( char ch ){
    int c = ch - 'a', cur = new_node(len[last] + 1, 0);
    int p = last;
    cnt[cur] = 1;
    while( p != -1 && !nxt[p][c] ){
      nxt[p][c] = cur, p = link[p];
    }
    if( p != -1 ){
      int q = nxt[p][c];
      if( len[p] + 1 == len[q] ) link[cur] = q;
      else{ // clone q with the shorter length
        int cl = new_node(len[p] + 1, link[q]);
        nxt[cl] = nxt[q];
        while( p != -1 && nxt[p][c] == q ){
          nxt[p][c] = cl, p = link[p];
        }
        link[q] = link[cur] = cl;
      } }
    last = cur;
  }
  void calc(){ // add cnt up the links, longest first
    vector<int> ord(len.sz);
    iota(ALL(ord), 0);
    sort(ALL(ord), [&]( int a, int b ){
      return len[a] > len[b];
    });
    for( int u : ord ) if( u ) cnt[link[u]] += cnt[u];
  } };
