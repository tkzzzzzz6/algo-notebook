#include <bits/stdc++.h>
#include <cstdlib>
#include <vector>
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
    vector<ll> a(n + 2);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    for (int i = 1; i < n; ++i) {
        if (abs(a[i] - a[i + 1]) > 1) {
            cout << -1 << endl;
            return;
        }
    }

    a[0] = a[n + 1] = inf;
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] <= a[i + 1] && a[i] <= a[i - 1]) ++ans;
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
