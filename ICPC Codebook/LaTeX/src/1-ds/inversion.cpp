// Time Complexity $O(N\log N)$
// Must be used with @{bit} BIT and @{disc} Discretization
// Usage : INVERSION inv; inv.run(n, arr);
// Pairs i < j with arr[i] > arr[j], arr is modified
// Idea : scan from left, count earlier values
//        that are greater than arr[i]
// ( i - 1 ) - query(arr[i]) = # j < i, a[j] > a[i]
// Equal values are not counted ( strict > )
// Answer can reach $n(n-1)/2$ ( int is long long )
// Without DISC, values must be in [1, n]
// Alternative : merge sort, count when a right
//               element is taken before left ones
// Min adjacent swaps to sort = inversion count
// arr is overwritten by ranks, copy it if needed
struct INVERSION {
  BIT<int> bit;
  DISC disc;
  int run( int n, int *arr ){
    disc.init(n, arr);
    bit.init(n);
    int res = 0;
    for( int i = 1 ; i <= n ; ++i ){
      res += ( i - 1 ) - bit.query(arr[i]);
      bit.update(arr[i], 1);
    }
    return res;
  }
};
