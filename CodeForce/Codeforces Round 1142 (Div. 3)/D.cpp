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
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;

    int last_l = -1;
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'l') last_l = i;
    }

    int cnt_o = 0, ans = 0;
    for (int i = 1; i < n - 1; ++i) {
        if (s[i - 1] == 'o') ++cnt_o;

        int cost = (s[i] != 'w');
        if (last_l <= i) ++cost;
        if (cost > k) continue;

        int len = min(i, cnt_o + k - cost);
        if (len >= 1) ans = max(ans, len + 2);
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
