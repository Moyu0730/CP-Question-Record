// Time Complexity $O(\sqrt{M})$ with a hash map
// Must be used with @{ksm} Digit Exponentiation
// Usage : int x = bsgs(a, b, m); ( -1 if no solution )
// Smallest x >= 0 with $a^x \equiv b \pmod{m}$,
//   gcd(a, m) must be 1 ( m prime is fine ), m < 3e9
// Baby steps : b * a^j for j < n, giant steps : a^(i n),
//   a^(i n) = b * a^j  ⮕  x = i n - j
// The largest j is kept, so the first hit is smallest
// gcd(a, m) > 1 : divide out g = gcd(a, m) first
//   ( extended BSGS ), or check small x by brute force
// Discrete root / order : combine with primitive root
int bsgs( int a, int b, int m ){
  a %= m, b %= m;
  if( b == 1 % m ) return 0;
  int n = sqrtl(m) + 1;
  unordered_map<int, int> mp;
  for( int j = 0, cur = b ; j < n ; ++j ){
    mp[cur] = j, cur = cur * a % m;
  }
  int an = ksm(a, n, m);
  for( int i = 1, cur = an ; i <= n ; ++i ){
    if( mp.count(cur) ) return i * n - mp[cur];
    cur = cur * an % m;
  }
  return -1;
}
