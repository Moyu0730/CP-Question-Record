// Time Complexity $O(\log P)$ ( mod < 3e9 )
// Usage : int r = ksm(base, p, mod);
// base ^ p % mod, base is reduced first
// base * base must fit in long long : mod < 3e9
// Larger mod : use __int128 multiplication
// a ^ 0 = 1 even when a = 0
int ksm( int base, int p, int mod ){
  int res = 1;
  base %= mod;
  while( p > 0 ){
    if( p & 1 ) res = res * base % mod;
    base = base * base % mod;
    p >>= 1;
  }
  return res;
}
