/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-16 17:21:57
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-16 22:51:00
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
    int n;
    cin >> n;
    vector<pair<int, int>> papers(n + 1);
    int max_h = 0;
    for (int i = 0; i < n; ++i) {
        cin >> papers[i].first >> papers[i].second;
        max_h = max(max_h, papers[i].second);
    }

    int k;
    cin >> k;
    auto check = [&](int x) {
        ll cnt = 0;
        for (int i = 0; i < n; ++i) {
            cnt += (1LL * papers[i].first / x) * (papers[i].second / x);
        }
        if (cnt >= k)
            return true;
        else
            return false;
    };

    ll left = 1, right = max_h, ans = 0;
    while (left <= right) {
        ll mid = left + (right - left) / 2;
        if (check(mid)) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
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
