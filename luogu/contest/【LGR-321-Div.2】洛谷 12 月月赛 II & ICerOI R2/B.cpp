/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-12 16:26:53
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-12 16:44:55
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

void strikeMin(string &s, int from) {
    int n = s.size(), j = from;
    while (j < n && s[j] == 'a') ++j;
    if (j == n) return;
    int e = j;
    while (e + 1 < n && s[e + 1] == s[j]) ++e;
    for (int i = j; i <= e; ++i) s[i] = 'a';
    return;
}

il void solve() {
    ll n;
    string s;
    cin >> n >> s;
    int m = s.size();

    if (n & 1) {
        strikeMin(s, 0);
    } else if (s[0] != 'z') {
        if (m == 1) {
            s[0] = 'z';
        } else {
            char f = s[0], c = s[1];
            int l = 1;
            while (l + 1 < m && s[l + 1] == c) ++l;
            if (c == f) {
                for (int i = 1; i <= l; ++i) s[i] = 'a';
            } else {
                char x = (f == 'a') ? 'b' : 'a';
                if (x < c) {
                    for (int i = 1; i <= l; ++i) s[i] = x;
                } else {
                    strikeMin(s, 2);
                }
            }
            s[0] = 'z';
        }
    }
    cout << s << endl;
    return;
    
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
