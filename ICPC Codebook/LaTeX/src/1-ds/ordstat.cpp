// Time Complexity $O(\log N)$
// Must be used with @{bit} BIT ( + @{disc} if large values )
// Usage : BIT<int> bit; bit.init(n); then the calls below
// Values must be in [1, n] ( BIT index )
// Multiset : update(x, 1) twice keeps 2 copies
bit.update(x, 1);     // insert x
bit.update(x, -1);    // erase x
bit.lower_bound(k);   // k-th smallest ( 1-based )
bit.query(x - 1);     // number of elements < x
// pb_ds tree : #include<ext/pb_ds/assoc_container.hpp>
//   ( ABOVE #define int long long, else CE )
//   using namespace __gnu_pbds;
//   tree<int, null_type, less<int>, rb_tree_tag,
//     tree_order_statistics_node_update> t;
//   t.find_by_order(k) : k-th ( 0-based ) iterator
//   t.order_of_key(x)  : number of elements < x
//   multiset : store pii {x, unique id}
