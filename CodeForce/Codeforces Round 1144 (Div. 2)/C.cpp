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
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    set<pair<int, int>> st;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        st.insert({a[i], i});
    }

    for (int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        if (op == 1) {
            int p, v;
            cin >> p >> v;
            st.erase({a[p], p});
            a[p] = v;
            st.insert({a[p], p});
        } else {
            int x;
            cin >> x;
            auto [mn, lo] = *st.begin();
            auto [mx, hi] = *st.rbegin();

            if (x < mn || x > mx) {
                cout << -1 << endl;
                continue;
            }

            while (abs(hi - lo) > 1) {
                int mid = lo + (hi - lo) / 2;

                if (a[mid] <= x) {
                    lo = mid;
                } else {
                    hi = mid;
                }
            }

            cout << min(lo, hi) << endl;
        }
    }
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
