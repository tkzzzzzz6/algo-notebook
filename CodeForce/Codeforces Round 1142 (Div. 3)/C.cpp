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
    int n, s;
    cin >> n >> s;
    int remain = s - n * (n + 1) / 2;
    if (remain < 0) {
        cout << -1 << endl;
        return;
    }
    int k = remain / n;
    int r = remain % n;

    for (int i = 1; i <= n; ++i) {
        if (i + r > n)
            cout << i + k + 1;
        else
            cout << i + k;
        if (i < n) cout << ' ';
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
