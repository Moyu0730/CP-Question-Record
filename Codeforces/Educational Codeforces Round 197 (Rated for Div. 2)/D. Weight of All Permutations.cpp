/* Question : Educational Codeforces Round 197 (Rated for Div. 2) - D. Weight of All Permutations */

#include<bits/stdc++.h>
using namespace std;

/* Pragma */
#pragma GCC optimize("Ofast")
#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

/* Self Define */
#define IO ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
#define MEM(_A, _V) memset(_A, _V, sizeof(_A))
#define ALL(_A) _A.begin(), _A.end()
#define LB(_A, _V) lower_bound(ALL(_A), _V)
#define UB(_A, _V) upper_bound(ALL(_A), _V)
#define pii pair<int, int>
#define sz size()
#define cr clear()
#define rz resize
#define pb push_back
#define F first
#define S second
#define int long long
#define tpn typename

/* Self Define Template Function */
template<tpn T> void pV( vector<T> _A ){
    for( auto _I : _A ) cout << _I << " ";
    cout << "\n";
}

template<tpn A, tpn B> ostream& operator<<( ostream& _OS, pair<A, B> _P ){
    return _OS << "(" << _P.F << ", " << _P.S << ")";
}

/* Self Define Const */
const auto dir = vector<pii> { {1, 0}, {0, 1},  {-1, 0}, {0, -1},
                               {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };
const int     MAXN = 3e5 + 50;
const int        M = 998244353;
const int      INF = 0x7FFFFFFF;
const int    LLINF = 0x7FFFFFFFFFFFFFFF;
const int MEMLLINF = 0x3F3F3F3F3F3F3F3F;

int fac[MAXN];
int n, tmp, res;

inline void solve(){
    cin >> n;

    map<int, int> mp;
    for( int i = 0 ; i < n ; ++i ){
        cin >> tmp;

        ++mp[tmp];
    }

    res = 0;
    for( auto [x, y] : mp ) res = ( res + y * y ) % M;

    res = ( ( ( n * n ) % M - res ) % M + M ) % M;
    res = ( res * ( n - 1 ) ) % M;
    res = ( res * fac[n-2] ) % M;
    res = ( res + fac[n] ) % M;

    cout << res << "\n";
}

signed main(){
    IO;

    fac[0] = 1;
    fac[1] = 1;
    for( int i = 2 ; i < MAXN ; ++i ) fac[i] = ( i * fac[i-1] ) % M;

    int T = 1;
    cin >> T;
    while( T-- ){
        solve();
    }
}