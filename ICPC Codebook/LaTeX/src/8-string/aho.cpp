// Time Complexity $O(\Sigma \sum |P| + |S|)$
// Usage: AC ac; ac.init(); int e = ac.insert(p);
//         ac.build(); ac.count(s); ac.cnt[e]
// Trie of the patterns, fail[u]: longest proper
//   suffix of u that is also a trie node
// nxt[u][c]: full automaton move (trie edge, else
//   via fail), filled in BFS order
// count(s): cnt[e] = occurrences of the pattern ending at
//   node e, pushed up the fail tree in reverse BFS order
// DP over states (avoid / match patterns): nxt is
//   a complete DFA, mark a node bad if it or any
//   fail ancestor ends a pattern
struct AC {
  static const int A = 26;
  vector<array<int, A>> nxt;
  vector<int> fail, cnt, ord;
  int new_node(){
    nxt.pb({}), fail.pb(0), cnt.pb(0);
    return nxt.sz - 1;
  }
  void init(){ nxt.cr, fail.cr, cnt.cr, new_node(); }
  int insert( const string &s ){ // returns end node
    int u = 0;
    for( char ch : s ){
      int c = ch - 'a';
      if( !nxt[u][c] ){ int v = new_node(); nxt[u][c] = v; }
      u = nxt[u][c];
    }
    return u;
  }
  void build(){
    queue<int> q;
    ord.cr;
    for( int c = 0 ; c < A ; ++c ){
      if( nxt[0][c] ) q.push(nxt[0][c]);
    }
    while( !q.empty() ){
      int u = q.front();
      q.pop(), ord.pb(u);
      for( int c = 0 ; c < A ; ++c ){
        int &v = nxt[u][c];
        if( v ) fail[v] = nxt[fail[u]][c], q.push(v);
        else v = nxt[fail[u]][c];
      } } }
  void count( const string &s ){
    int u = 0;
    for( char ch : s ) u = nxt[u][ch - 'a'], ++cnt[u];
    for( int i = (int)ord.sz - 1 ; i >= 0 ; --i ){
      cnt[fail[ord[i]]] += cnt[ord[i]];
    } } };
