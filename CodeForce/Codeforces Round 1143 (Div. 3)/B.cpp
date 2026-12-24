#include <bits/stdc++.h>
#include <utility>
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
    int n, m;
    cin >> n >> m;
    vector<pair<int, string>> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].second;
        a[i].first = count(a[i].second.begin(), a[i].second.end(), '#');
    }

    sort(a.begin(), a.end());

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i].second[j] == '#' && a[i + 1].second[j] == '.') {
                cout << "NO\n";
                return;
            }
        }
    }
    cout << "YES\n";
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
