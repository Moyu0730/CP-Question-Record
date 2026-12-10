// Time Complexity $O(|S|)$ amortized, $O(|S|\Sigma)$ memory
// Usage : PAM t; t.init(); for( char c : s ) t.add(c);
// Every node is one distinct palindrome, len[u],
//   fail[u] : longest proper palindromic suffix
// Node 0 : root of length -1, node 1 : length 0
// last : longest palindromic suffix of the prefix
// Distinct palindromes : nodes - 2 ( at most |s| )
// Occurrences : cnt[last]++ per add, then for u from
//   the newest node down to 2 : cnt[fail[u]] += cnt[u]
struct PAM {
  vector<array<int, 26>> nx;
  vector<int> len, fail, cnt;
  string s;
  int last;
  int node( int l ){
    nx.pb({}), len.pb(l), fail.pb(0), cnt.pb(0);
    return nx.sz - 1;
  }
  void init(){
    nx.cr, len.cr, fail.cr, cnt.cr, s.cr;
    node(-1), node(0), last = 1;
  }
  int get( int u, int i ){ // s[i] + u + s[i] exists
    while( true ){
      int j = i - len[u] - 1;
      if( j >= 0 && s[j] == s[i] ) return u;
      u = fail[u];
    }
  }
  void add( char ch ){
    s += ch;
    int i = s.sz - 1, c = ch - 'a', u = get(last, i);
    if( !nx[u][c] ){
      int v = node(len[u] + 2);
      fail[v] = len[v] == 1 ? 1 : nx[get(fail[u], i)][c];
      nx[u][c] = v;
    }
    last = nx[u][c], cnt[last]++;
  }
};
