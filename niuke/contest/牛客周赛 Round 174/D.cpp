/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-13 20:42:36
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-13 20:44:44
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

const ll MOD = 1E9 + 7;

il void solve() {
    int n;
    string s, t;
    cin >> n >> s >> t;
    ll total = 1, good = 1, ans = 0;
    int cntS = 0, cntT = 0;

    for (int i = 0; i < n - 1; ++i) {
        cntS += s[i] - '0';
        cntT += t[i] - '0';

        total = total * 2 % MOD;

        if (cntS == cntT) good = good * 2 % MOD;
    }

    ans = (total - good + MOD) % MOD;
    cout << ans << endl;
    return;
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
