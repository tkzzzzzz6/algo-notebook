#include <bits/stdc++.h>
#define il inline
#define endl '\n'
using namespace std;

#define pb push_back
#define fastio                   \
    ios::sync_with_stdio(false); \
    cin.tie(0);

typedef long long ll;
typedef unsigned long long ull;

const ll N = 5e5 + 5, mod = 998244353, inf = 2e18;
const double eps = 1e-9;
const double PI = 3.1415926;

il void solve() {
    ll n, m;
    cin >> n >> m;
    ll ans = 1;

    for (ll i = 1; i <= n; ++i) {
        ll b;
        cin >> b;
        ll cnt = min(i, m - b + 1);
        ans = ans * cnt % mod;
    }

    cout << ans << endl;
}

int main() {
    fastio;

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
