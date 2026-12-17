/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-15 23:03:07
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-15 23:23:01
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

const ll N = 5e5 + 5, mod = 1e9 + 7, inf = 2e18;
const double eps = 1e-9;
const double PI = 3.1415926;

il void solve() {
    int n, x;
    cin >> n >> x;
    vector<ll> mx(n + 1), cost(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        ll v;
        cin >> v;
        mx[i] = max(mx[i - 1], v);
        cost[i] = cost[i - 1] + mx[i];
    }

    for (int i = 1; i <= n; ++i) {
        int p = i + 1;
        for (int j = 1; j <= i; ++j) {
            if (mx[j] >= x) {
                p = j;
                break;
            }
        }
        ll ans = cost[i] + max(p * x - cost[p - 1], mx[i]);
        cout << ans << ' ';
    }
    cout << endl;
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
