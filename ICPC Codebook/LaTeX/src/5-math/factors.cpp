// Time Complexity $O(\text{number of factors of } x)$
// Must be used with @{sieve} Linear Sieve
// Usage : SIEVE sv; sv.init(n); auto fac = sv.factor(x);
// Factors are not sorted, sort if needed
// Count of factors of x = prod ( e_i + 1 )
// Sum of factors = $\prod(p^{e+1}-1)/(p-1)$
// For x > n, use trial division up to $\sqrt{x}$
vector<int> fac = sv.factor(x); // x <= n
