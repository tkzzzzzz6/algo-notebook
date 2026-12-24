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

const ll N = 5e5 + 5, mod = 1e9 + 7, inf = 2e18;
const double eps = 1e-9;
const double PI = 3.1415926;

il void solve() {
    int n;
    cin >> n;

    map<pair<int, ll>, ll> cnt;

    int rev = 0;
    ll s = 0;
    ll ans = 0;

    cnt[{0, 0}] = 1;

    for (int i = 1; i <= n; ++i) {
        char op;
        cin >> op;

        if (op == 'T') {
            ll x;
            cin >> x;
            s += x;
        } else {
            rev ^= 1;
            s = -s;
        }

        ans += cnt[{rev, s}];

        cnt[{rev, s}]++;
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
