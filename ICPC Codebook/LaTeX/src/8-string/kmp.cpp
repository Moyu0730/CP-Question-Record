// Time Complexity $O(|S|+|P|)$
// Usage : vector<int> pos = kmp(s, pat);
// pi[i] : longest proper prefix of s[0..i] that is
//   also a suffix, period of s = len - pi[len - 1]
// '\0' separator : pat must not contain it
vector<int> prefix( const string &s ){
  int len = s.sz;
  vector<int> pi(len, 0);
  for( int i = 1 ; i < len ; ++i ){
    int j = pi[i - 1];
    while( j > 0 && s[i] != s[j] ) j = pi[j - 1];
    if( s[i] == s[j] ) j++;
    pi[i] = j;
  }
  return pi;
}
// Returns all 0-based starting positions of pat in s
vector<int> kmp( const string &s, const string &pat ){
  vector<int> pi = prefix(pat + '\0' + s), res;
  int len = pat.sz;
  for( int i = 2 * len ; i < (int)pi.sz ; ++i ){
    if( pi[i] == len ) res.pb(i - 2 * len);
  }
  return res;
}
