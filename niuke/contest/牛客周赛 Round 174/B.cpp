#include <bits/stdc++.h>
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

il void solve() {
    ll x;
    cin >> x;
    if (x & 1)
        cout << 4 << ' ' << 9 << ' ' << x - 13 << endl;
    else
        cout << 4 << ' ' << 4 << ' ' << x - 8 << endl;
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
