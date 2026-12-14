/* Question : AtCoder Beginner Contest 438 - D. Tail of Snake */

#include<bits/stdc++.h>
using namespace std;

/* Pragma */
#pragma GCC optimize("Ofast")
#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

/* Self Define */
#define IO ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
#define MEM(_A, _V) memset(_A, _V, sizeof(_A))
#define ALL(_A) _A.begin(), _A.end()
#define LB(_A, _V) lower_bound(ALL(_A), _V)
#define UB(_A, _V) upper_bound(ALL(_A), _V)
#define pii pair<int, int>
#define sz size()
#define cr clear()
#define as assign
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
const int     MAXN = 1e7 + 50;
const int      Mod = 1e9 + 7;
const int      INF = 0x7FFFFFFF;
const int    LLINF = 0x7FFFFFFFFFFFFFFF;
const int MEMLLINF = 0x3F3F3F3F3F3F3F3F;

int n;
vector<int> a, b, c, pA, pB, pC, difAB, difBC;

inline void solve(){
    cin >> n;

    a.rz(n + 5);  b.rz(n + 5);  c.rz(n + 5);
    pA.rz(n + 5); pB.rz(n + 5); pC.rz(n + 5);
    for( int i = 1 ; i <= n ; ++i ){
        cin >> a[i];
        pA[i] = pA[i-1] + a[i];
    }
    for( int i = 1 ; i <= n ; ++i ){
        cin >> b[i];
        pB[i] = pB[i-1] + b[i];
    }
    for( int i = 1 ; i <= n ; ++i ){
        cin >> c[i];
        pC[i] = pC[i-1] + c[i];
    }

    difAB.rz(n + 5);
    difAB[1] = pA[1] - pB[1];
    for( int i = 2 ; i <= n ; ++i ) difAB[i] = max(difAB[i-1], pA[i] - pB[i]);
    
    int res = LLONG_MIN;
    for( int i = 2 ; i <= n - 1 ; ++i ) res = max(res, difAB[i-1] + pB[i] - pC[i]);

    cout << pC[n] + res << "\n";
}

signed main(){
    IO;

    int T = 1;
    // cin >> T;
    while( T-- ){
        solve();
    }
}