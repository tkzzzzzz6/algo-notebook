#include <bits/stdc++.h>
#include <ostream>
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

il int ask(int i, int j) {
    cout << "? " << i << ' ' << j << endl
         << flush;
    int res;
    if (!(cin >> res) || res == -1) exit(0);

    return res;
}

il void solve() {
    int n;
    if (!(cin >> n) || n == -1) exit(0);

    vector<int> L, H;
    for (int i = 2; i <= n; ++i) {
        if (ask(1, i)) {
            H.pb(i);
        } else {
            L.pb(i);
        }
    }

    if (L.empty()) {
        cout << "! 1" << endl
             << flush;
        return;
    }

    while (!L.empty() && H.size() > 1) {
        if (ask(H.back(), L.back())) {
            L.pop_back();
        } else {
            H.pop_back();
        }
    }

    cout << "! " << H.back() << endl
         << flush;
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
