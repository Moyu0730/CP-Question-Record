// Time Complexity $O(N/w)$ (w = 64)
// Usage: bitset<MAXB> b; (MAXB is a const)
//   e.g. const int MAXB = 1e5 + 5;
// Index 0 is the lowest bit, Memory: MAXB / 8 B
// _Find_first / _Find_next are GCC only
b[i]; b.test(i);      // $O(1)$, test() checks range
b.set(i); b.reset(i); // $O(1)$, same as b[i] = 1 / 0
b.flip(i);            // $O(1)$ flip i-th bit
b.set(); b.reset();   // $O(N/w)$ all 1 / all 0
b.flip(); ~b;         // $O(N/w)$ flip all
b.count();            // $O(N/w)$ number of 1s
b.any(); b.none();    // $O(N/w)$ has a 1 / no 1
b.all();              // $O(N/w)$ all are 1
b.size();             // $O(1)$ returns MAXB
b & c; b | c; b ^ c;  // $O(N/w)$ also &= |= ^=
b << k; b >> k;       // $O(N/w)$ i ⮕ i + k / i - k
b == c; b != c;       // $O(N/w)$
b._Find_first();      // $O(N/w)$ first 1, or MAXB
b._Find_next(i);      // $O(N/w)$ first 1 > i, or MAXB
b.to_string();        // $O(N)$ bit 0 is the last char
b.to_ullong();        // throws if a bit >= 64 is 1
bitset<MAXB> d(s);    // string s, s.back() is bit 0