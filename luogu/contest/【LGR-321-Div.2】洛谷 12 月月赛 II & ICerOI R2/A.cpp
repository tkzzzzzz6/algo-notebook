/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-12 14:26:13
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-12 15:01:52
 */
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

const ll MOD = 1'000'000'007;

ll mod_pow(ll b, ll e) {
    ll res = 1;

    while (e) {
        if (e & 1) {
            res = res * b % MOD;
        }
        b = b * b % MOD;
        e >>= 1;
    }

    return res;
}

il void solve() {
    int m;
    ll k;
    cin >> m >> k;

    if (k > m) {
        cout << "0\n";
        return;
    }

    int r = m - static_cast<int>(k) + 1;

    ll low = 0, high_exp = 0;

    for (int i = 0; i < m; ++i) {
        ll a;
        cin >> a;

        if (i < r) {
            low = (low + mod_pow(2, a)) % MOD;
        } else {
            high_exp += a;
        }
    }

    int ans = low * mod_pow(2, high_exp) % MOD;
    cout << ans << endl;
}

int main() {
    fastio;

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
