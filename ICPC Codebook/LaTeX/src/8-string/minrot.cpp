// Time Complexity $O(N)$
// Usage: int i = min_rot(s); // s.substr(i) + s.substr(0, i)
// Start of the lexicographically smallest rotation
// Two candidates i < j, compare from k: on a mismatch
//   the larger one skips k + 1 starts at once
// Equal rotations (periodic s): the smallest index
// Cyclic string equality: min_rot of both, compare
int min_rot( const string &s ){
  int n = s.sz, i = 0, j = 1, k = 0;
  while( i < n && j < n && k < n ){
    char a = s[( i + k ) % n], b = s[( j + k ) % n];
    if( a == b ){ ++k; continue; }
    if( a > b ) i += k + 1;
    else j += k + 1;
    if( i == j ) ++j;
    k = 0;
  }
  return min(i, j);
}
