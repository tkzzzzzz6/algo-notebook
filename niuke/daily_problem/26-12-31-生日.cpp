#include <bits/stdc++.h>

using namespace std;

const int MOD = 1000000007;
using ll = long long;

int main() {
    int n;
    cin >> n;
    vector<int> a(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<ll> p(n + 1);
    p[0] = 1;
    for (int i = 1; i <= n; ++i) {
        p[i] = p[i - 1] * 2 % MOD;
    }

    ll ans = 0;
    for (int d = 1; d * 2 <= n; ++d) {
        int x = a[d];
        int y = a[d * 2];

        if (2 * d + 1 > n) {
            ll sum = x ^ y;
            ans = (ans + sum * p[n - 2]) % MOD; 
        } else {
            int z = a[2 * d + 1];
            ll sum = (x ^ y) + (y ^ z) + (x ^ z) + (x ^ y ^ z);
            ans = (ans + sum * p[n - 3]) % MOD;
        }
    }

    cout << ans << endl;
    return 0;
}
