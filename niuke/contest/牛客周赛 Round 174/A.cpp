/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-13 19:10:51
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-13 19:17:14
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

string opt = "ABCD";

il void solve() {
    int x;
    cin >> x;
    string s;
    cin >> s;
    int i = opt.find(s[x - 1]);
    s[x - 1] = opt[(i + 1) % 4];
    cout << s;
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
