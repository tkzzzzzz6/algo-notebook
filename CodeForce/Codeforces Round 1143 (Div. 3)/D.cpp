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

ll lowbit(ll x) {
    return x & (-x);
}

il void solve() {
    int n;
    cin >> n;
    map<ll, ll> cnt;
    ll ans = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;
        cnt[x]++;
    }

    while (cnt.size() > 1) {
        auto [x, c] = *cnt.begin();
        cnt.erase(cnt.begin());

        if (c == 1) continue;

        cnt[x + lowbit(x)] += c - 1;

        ans += c - 1;
    }

    ll k = cnt.begin()->second;
    ans += k * (k - 1) / 2;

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
