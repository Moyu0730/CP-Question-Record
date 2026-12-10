// Time Complexity $O(|S|)$
// Usage : vector<int> z = z_func(s);
// z[i] : longest common prefix of s and s[i..], z[0] = |s| here
// [l, r) : rightmost match box, reuse z[i - l]
// Search : z of pat + '\0' + s, pat starts at s[j]
//   when z[j + |pat| + 1] == |pat| ( or @{kmp} )
// Period p of s : p + z[p] == |s|
vector<int> z_func( const string &s ){
  int n = s.sz;
  vector<int> z(n, 0);
  if( n ) z[0] = n;
  for( int i = 1, l = 0, r = 0 ; i < n ; ++i ){
    if( i < r ) z[i] = min(r - i, z[i - l]);
    int &k = z[i];
    while( i + k < n && s[k] == s[i + k] ) k++;
    if( i + z[i] > r ) l = i, r = i + z[i];
  }
  return z;
}
