// Time Complexity $O(N\log N)$
// Usage : DISC disc; disc.init(n, arr);
// arr[1..n] becomes rank in [1, distinct.sz]
struct DISC {
  vector<int> distinct;
  void init( int n, int *arr ){
    distinct.as(arr + 1, arr + n + 1);
    sort(ALL(distinct));
    distinct.erase(unique(ALL(distinct)),
                   distinct.end());
    for( int i = 1 ; i <= n ; ++i ){
      arr[i] = get(arr[i]);
    }
  }
  // value ⮕ rank
  int get( int x ){
    return LB(distinct, x) - distinct.begin() + 1;
  }
  // rank ⮕ value
  int raw( int r ){ return distinct[r - 1]; }
};
