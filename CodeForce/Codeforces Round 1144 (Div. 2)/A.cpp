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
    string s;
    cin >> n >> s;
    int ans = 0;

    for (int i = 0; i < s.size(); ++i) {
        if (s[i] == 'B') {
            ++ans;
        }
        if (s[i] == 'R' && i + 1 < n && s[i + 1] == 'R') {
            ++ans;
            ++i;
        }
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
