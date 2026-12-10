// Time Complexity $O(|S|)$
// Usage : vector<int> d = manacher(s);
// t = "#a#b#a#" ( |t| = 2|s| + 1 ), d[i] : radius
//   in t ( center included ), so the palindrome
//   centered at t[i] has length d[i] - 1 in s
// Center s[k] : i = 2k + 1, between s[k - 1] and
//   s[k] : i = 2k ; it starts at s[( i - d[i] + 1 ) / 2]
// [l, r] : rightmost palindrome, mirror i to l + r - i
vector<int> manacher( const string &s ){
  string t = "#";
  for( char c : s ) t += c, t += '#';
  int n = t.sz;
  vector<int> d(n);
  for( int i = 0, l = 0, r = -1 ; i < n ; ++i ){
    int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
    while( i - k >= 0 && i + k < n &&
           t[i - k] == t[i + k] ) k++;
    d[i] = k--;
    if( i + k > r ) l = i - k, r = i + k;
  }
  return d;
}
