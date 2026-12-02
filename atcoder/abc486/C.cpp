/*
 * @Author: tkzzzzzz6
 * @Date: 2026-11-28 21:15:15
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-11-28 22:01:28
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
    int n, k, ans = 0;
    cin >> n >> k;
    string s;
    cin >> s;

    for (int i = 0; i < int(s.size()); ++i) {
        if (s[i] == 'o' && (i < k || s[i - k] == '.')) ++ans;
    }

    cout << ans << '\n';
}

int main() {
    fastio;

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}
