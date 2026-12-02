/*
 * @Author: tkzzzzzz6
 * @Date: 2026-11-28 20:29:55
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-11-28 21:14:23
 */
#include <climits>
#include <limits.h>
#include <vector>
#include <algorithm>
#include <iostream>
#include <climits>

#define il inline
#define endl '\n'
using namespace std;

#define pb push_back
#define fastio                   \
    ios::sync_with_stdio(false); \
    cin.tie(0);

typedef long long ll;

il void solve() {
    int n;
    cin >> n;

    vector<ll> l(n), p(n);
    for (int i = 0; i < n; ++i) cin >> l[i] >> p[i];
    vector<ll> dp(n + 1, LONG_LONG_MAX);
    dp[0] = 0;

    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j >= 1; --j) {
            if (l[i] <= j && dp[j - 1] != LONG_LONG_MAX) {
                dp[j] = min(dp[j], dp[j - 1] + p[i]);
            }
        }
    }

    ll need = l[n - 1] - 1;
    if (need > n - 1 || dp[need] == LONG_LONG_MAX)
        cout << "-1\n";
    else {
        cout << dp[need] + p[n - 1] << '\n';
    }
}

int main() {
    fastio;

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}
