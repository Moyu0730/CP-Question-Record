// Time Complexity $O(N)$
// Usage : int s = josephus(n, k) + 1; ( 1-based )
// num people ( 0-based ), every k-th is removed
// Returns the survivor, +1 for 1-based answer
// Recurrence : J(1) = 0, J(i) = ( J(i - 1) + k ) % i
// After one removal, renumber from the next one,
//   so the answer shifts by k
// k = 2 : $n=2^m+L$, answer = $2L+1$ ( 1-based )
// Removal order : BIT lower_bound, $O(n\log n)$
int josephus( int num, int k ){
  int res = 0;
  for( int i = 2 ; i <= num ; ++i ){
    res = ( res + k ) % i;
  }
  return res;
}
