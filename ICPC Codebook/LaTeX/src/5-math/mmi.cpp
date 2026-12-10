// Time Complexity $O(\log MOD)$
// mod MUST be prime ( Fermat's Little Theorem )
// Otherwise use M<int>(x).inv() in @{modstruct}
// Must be used with @{ksm} Digit Exponentiation
// Usage : int x = mmi(a, Mod); // a * x % Mod == 1
// Inverse of 1..n in $O(N)$ ( prime p ) :
//   inv[1] = 1, inv[i] = ( p - p / i ) * inv[p % i] % p
int mmi( int a, int mod ){
  return ksm(a, mod - 2, mod);
}
