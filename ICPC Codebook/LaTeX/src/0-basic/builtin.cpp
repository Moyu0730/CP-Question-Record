// Time Complexity $O(1)$ each ( one CPU instruction )
// Usage : x is long long, call the ll versions
__builtin_popcountll(x) // number of 1s
__builtin_clzll(x) // leading zeros
__builtin_ctzll(x) // trailing zeros
__builtin_parityll(x) // 0 even, 1 odd
__builtin_ffsll(x) // 1-based lowest set bit
__lg(x) // $\left\lfloor {\log }_{2}(x)\right\rfloor$
// clz / ctz / __lg are UNDEFINED when x == 0
// true if overflow, else r is the result
__builtin_mul_overflow(a, b, &r)
__builtin_add_overflow(a, b, &r)
__builtin_sub_overflow(a, b, &r)
// 32-bit versions : __builtin_popcount(x) etc.
//   pass long long only to the ll versions
// __lg(x) == 63 - __builtin_clzll(x) for x > 0
// Bit tricks
x & -x                  // lowest set bit ( lowbit )
x & ( x - 1 )           // remove lowest set bit
x >> k & 1              // k-th bit of x
x | ( 1LL << k )        // set k-th bit
x & ~( 1LL << k )       // clear k-th bit
x ^ ( 1LL << k )        // flip k-th bit
x && !( x & ( x - 1 ) ) // x is a power of 2
63 - __builtin_clzll(x) // index of highest set bit
// 1 << k overflows when k >= 31, use 1LL << k
// Enumerate all masks of n bits
for( int mask = 0 ; mask < ( 1LL << n ) ; ++mask )
// Enumerate all non-empty subsets of mask ( $3^n$ )
for( int s = mask ; s ; s = ( s - 1 ) & mask )
// Gray code of i : i ^ ( i >> 1 )
// __gcd(a, b), lcm = a / __gcd(a, b) * b
