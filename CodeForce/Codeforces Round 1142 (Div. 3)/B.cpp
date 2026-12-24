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
    string str;
    cin >> str;

    if (*(str.end() - 1) == 'L') {
        cout << -1 << endl;
        return;
    }

    ll ans = 1;
    for (int i = str.size() - 1; i >= 0; --i) {
        if (str[i] == 'S')
            ans = ans * 2 + 1;
        else
            ++ans;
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
