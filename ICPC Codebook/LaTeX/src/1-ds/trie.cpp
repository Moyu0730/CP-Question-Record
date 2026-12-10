// Time Complexity $O(|S|)$
// Usage : TRIE trie; trie.init();
// Only 'a' ~ 'z', change 26 and ch - 'a' if needed
// Prefix count : add cnt[pos]++ on each step
struct TRIE {
  static const int MAXT = 1e6 + 5; // total length
  int nxt[MAXT][26], cnt;
  bool exist[MAXT];
  void init(){
    cnt = 0;
    MEM(nxt[0], 0);
    exist[0] = false;
  }
  int new_node(){
    cnt++;
    MEM(nxt[cnt], 0);
    exist[cnt] = false;
    return cnt;
  }
  void insert( const string &s ){
    int pos = 0;
    for( char ch : s ){
      int c = ch - 'a';
      if( !nxt[pos][c] ) nxt[pos][c] = new_node();
      pos = nxt[pos][c];
    }
    exist[pos] = true;
  }
  bool find( const string &s ){
    int pos = 0;
    for( char ch : s ){
      int c = ch - 'a';
      if( !nxt[pos][c] ) return false;
      pos = nxt[pos][c];
    }
    return exist[pos];
  }
};
