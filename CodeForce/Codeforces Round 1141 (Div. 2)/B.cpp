#include <bits/stdc++.h>
#include <climits>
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

map<ll, int> factorize(ll n) {
    map<ll, int> f;
    for (ll p = 2; p * p <= n; ++p) {
        while (n % p == 0) {
            f[p]++;
            n /= p;
        }
    }
    if (n > 1) f[n]++;
    return f;
}

il void solve() {
    ll a, b;
    cin >> a >> b;
    if (a == b) {
        cout << "-1\n";
        return;
    }

    auto fa = factorize(a), fb = factorize(b);
    ll ans = LLONG_MAX;

    for (auto &[p, alpha] : fa) {
        int beta = fb.count(p) ? fb[p] : 0;
        if (alpha == beta) continue;
        ll c = 1;
        for (int i = 0; i <= min(alpha, beta); ++i) c *= p;
        ans = min(ans, c);
    }

    for (auto &[p, beta] : fb) {
        if (!fa.count(p)) ans = min(ans, p);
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
