// Time Complexity $O(\Sigma \sum |P| + |S|)$
// Usage : AC ac; ac.init(); int e = ac.insert(p);
//         ac.build(); ac.count(s); ac.cnt[e]
// Trie of the patterns, fail[u] : longest proper
//   suffix of u that is also a trie node
// go[u][c] : full automaton move ( trie edge, else
//   via fail ), filled in BFS order
// count(s) : cnt[e] = occurrences of the pattern ending at
//   node e, pushed up the fail tree in reverse BFS order
// DP over states ( avoid / match patterns ) : go is
//   a complete DFA, mark a node bad if it or any
//   fail ancestor ends a pattern
struct AC {
  static const int A = 26;
  vector<array<int, A>> go;
  vector<int> fail, cnt, ord;
  int add(){
    go.pb({}), fail.pb(0), cnt.pb(0);
    return go.sz - 1;
  }
  void init(){ go.cr, fail.cr, cnt.cr, add(); }
  int insert( const string &s ){ // returns end node
    int u = 0;
    for( char ch : s ){
      int c = ch - 'a';
      if( !go[u][c] ){ int v = add(); go[u][c] = v; }
      u = go[u][c];
    }
    return u;
  }
  void build(){
    queue<int> q;
    ord.cr;
    for( int c = 0 ; c < A ; ++c ){
      if( go[0][c] ) q.push(go[0][c]);
    }
    while( !q.empty() ){
      int u = q.front();
      q.pop(), ord.pb(u);
      for( int c = 0 ; c < A ; ++c ){
        int &v = go[u][c];
        if( v ) fail[v] = go[fail[u]][c], q.push(v);
        else v = go[fail[u]][c];
      }
    }
  }
  void count( const string &s ){
    int u = 0;
    for( char ch : s ) u = go[u][ch - 'a'], cnt[u]++;
    for( int i = (int)ord.sz - 1 ; i >= 0 ; --i ){
      cnt[fail[ord[i]]] += cnt[ord[i]];
    }
  }
};
