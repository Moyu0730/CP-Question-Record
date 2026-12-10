// Time Complexity $O(log(\min (a, b)))$
// Usage : auto [s, u, g] = exgcd(a, b);
// Returns {s, u, g} : s * a + u * b == g == gcd(a, b)
// g may be negative when a < 0 or b < 0
// Solve a * x + b * y = c :
//   no solution if c % g != 0, else scale by c / g
// Inverse of a ( mod m ) : s from exgcd(a, m),
//   exists iff g == 1, use ( s % m + m ) % m
tuple<int, int, int> exgcd( int a, int b ){
  int s = 1, t = 0, u = 0, v = 1;
  while( b ){
    int q = a / b;
    swap(a -= q * b, b);
    swap(s -= q * t, t);
    swap(u -= q * v, v);
  }
  return {s, u, a};
}
