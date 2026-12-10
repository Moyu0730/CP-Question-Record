// Time Complexity $O(1)$ average per operation
// Anti-hack hash : splitmix64 + random seed
// Usage : unordered_map<int, int, HASH> mp;
//         unordered_map<pii, int, HASH> mp2;
// gp_hash_table : 3~6x faster insert / clear
//   #include<ext/pb_ds/assoc_container.hpp>
//   ( ABOVE #define int long long, else CE )
//   __gnu_pbds::gp_hash_table<int, int, HASH> gp;
// mp.reserve(1 << 20) avoids rehashing
// Custom struct key : also needs operator==
struct HASH {
  static uint64_t splitmix64( uint64_t x ){
    x += 0x9e3779b97f4a7c15;
    x = ( x ^ ( x >> 30 ) ) * 0xbf58476d1ce4e5b9;
    x = ( x ^ ( x >> 27 ) ) * 0x94d049bb133111eb;
    return x ^ ( x >> 31 );
  }
  static uint64_t seed(){
    static const uint64_t s = chrono::steady_clock::
      now().time_since_epoch().count();
    return s;
  }
  size_t operator()( uint64_t x ) const {
    return splitmix64(x + seed());
  }
  size_t operator()( pii p ) const {
    uint64_t h = splitmix64(p.F + seed());
    return splitmix64(h ^ p.S);
  }
};
