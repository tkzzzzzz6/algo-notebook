/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-16 00:14:49
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-16 16:24:28
 */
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

ll prefixXor(ll k) {
    if (k < 0) return 0;
    switch (k % 4) {
    case 0: return k;
    case 1: return 1;
    case 2: return k + 1;
    default: return 0;
    }
}

il void solve() {
    ll n;
    cin >> n;
    ll x = prefixXor(n - 1);
    cout << ((x == n) ? 0 : ((x == 0) ? 1 : 2)) << endl;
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
