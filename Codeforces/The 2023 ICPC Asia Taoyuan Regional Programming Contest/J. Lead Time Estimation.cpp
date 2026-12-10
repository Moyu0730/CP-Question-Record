/* Question : The 2023 ICPC Asia Taoyuan Regional Programming Contest - J. Lead Time Estimation */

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
const int     MAXN = 1e7 + 50;
const int      Mod = 1e9 + 7;
const int      INF = 0x7FFFFFFF;
const int    LLINF = 0x7FFFFFFFFFFFFFFF;
const int MEMLLINF = 0x3F3F3F3F3F3F3F3F;

int n, m;
vector<int> arr;
vector<vector<pii>> edge;
vector<int> d;
vector<int> fa;
bool dijkstra() {
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    d.cr;
    d.rz(n + 5, INF);
    pq.push({arr[0], 0});
    while(!pq.empty()) {
        auto [dis, u] = pq.top();
        if(dis > d[u]) continue;
        pq.pop();
        for(auto [v, w]: dir) {
            if(d[v] > d[u] + w + arr[v]) {
                d[v] = d[u] + w + arr[v];
                fa[v] = u;
                pq.push({d[v], v});
            }
        }
    }
    cout << d[n - 1] << '\n';
    return 0;
}

inline void solve(){
    while(cin >> n >> m) {
        arr.cr;
        arr.rz(n + 5);
        edge.cr;
        edge.rz(n + 5);
        fa.cr;
        fa.rz(n + 5, -1);
        char dot;
        for(int i = 0; i < n; i++) {
            cin >> arr[i] >> dot;
        }
        for(int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            edge[u].pb({v, w});
        }
        bool flag = dijkstra();
    }
    
    

}

signed main(){
    IO;

    int T = 1;
    // cin >> T;
    while( T-- ){
        solve();
    }
}