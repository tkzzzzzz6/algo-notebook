/*
 * @Author: tkzzzzzz6
 * @Date: 2026-11-28 20:09:51
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-11-28 20:19:47
 */
#include <iostream>
#include <vector>
#include <algorithm>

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
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        for (int j = 0; j < n; ++j) {
            if (a[j] == x) {
                a[j] = y;
                break;
            }
        }
    }
    sort(a.begin(), a.end());
    for (int &x : a) cout << x << ' ';
}

int main() {
    fastio;

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}
