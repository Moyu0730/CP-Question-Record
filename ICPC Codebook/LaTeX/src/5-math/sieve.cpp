/* 12721, 13331, 14341, 75577, 123457, 222557, 556679
 * 999983, 1097774749, 1076767633, 100102021, 999997771
 * 1001010013, 1000512343, 987654361, 999991231,
 * 999888733, 98789101, 987777733, 999991921,
 * 1010101333, 1010102101, 1000000000039,
 * 1000000000000037, 2305843009213693951,
 * 4611686018427387847, 9223372036854775783,
 * 18446744073709551557 */
// Time Complexity $O(N)$
// Usage: SIEVE sv; sv.init(n); (n < MAXN)
// primes, mpf (min prime factor), phi, mu
// Memory: 3 arrays of size MAXN (8 bytes each)
struct SIEVE {
  bitset<MAXN> is_prime;
  vector<int> primes;
  int n, mpf[MAXN], phi[MAXN], mu[MAXN];
  void init( int _n ){
    n = _n;
    is_prime.set();
    is_prime[0] = is_prime[1] = 0;
    mu[1] = phi[1] = 1;
    primes.cr;
    for( int i = 2 ; i <= n ; ++i ){
      if( is_prime[i] ){
        mpf[i] = i;
        primes.pb(i);
        phi[i] = i - 1;
        mu[i] = -1;
      }
      for( auto p : primes ){
        if( p > mpf[i] || i * p > n ) break;
        is_prime[i * p] = 0;
        mpf[i * p] = p;
        if( i % p == 0 ){
          phi[i * p] = phi[i] * p;
          mu[i * p] = 0;
        }else{
          phi[i * p] = phi[i] * ( p - 1 );
          mu[i * p] = -mu[i];
        } } } }
  // Get Factors: all factors of x (x <= n), unsorted,
  //   x > n: trial division up to sqrt(x)
  vector<int> factor( int x ){
    vector<int> res = {1};
    while( x > 1 ){
      int p = mpf[x];
      vector<int> cur = {1};
      while( x % p == 0 ){
        x /= p;
        cur.pb(cur.back() * p);
      }
      vector<int> tmp;
      for( auto i : res ){
        for( auto j : cur ) tmp.pb(i * j);
      }
      res.swap(tmp);
    }
    return res;
  } };
