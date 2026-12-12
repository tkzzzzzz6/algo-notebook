#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        if ((int)s.size() <= 5) {
            cout << 0 << '\n';
            continue;
        }

        int c[4] = {}, q = 0;
        for (char ch : s) {
            if (ch == '?')
                q++;
            else if (ch >= 'A' && ch <= 'Z')
                c[0]++;
            else if (ch >= 'a' && ch <= 'z')
                c[1]++;
            else if (ch >= '0' && ch <= '9')
                c[2]++;
            else
                c[3]++;
        }

        int ans = 1;

        int miss = 0;
        for (int i = 0; i < 4; i++)
            if (c[i] == 0) miss++;
        if (q >= miss) ans = 4;

        if (ans != 4) {
            for (int m = 0; m < 8; m++) {
                if (m == 7) continue;
                int need = 0;
                bool ok = true;
                for (int i = 0; i < 3; i++) {
                    if ((m >> i & 1) && c[i] == 0) need++;
                    if (!(m >> i & 1) && c[i] > 0) ok = false;
                }
                if (!ok) continue;
                if (c[3] == 0) need++;
                if (q >= need) {
                    ans = 3;
                    break;
                }
            }
        }

        if (ans < 3) {
            if (c[3] == 0 && (c[0] || c[1] || q) && (c[2] || q))
                ans = 2;
        }

        cout << ans << '\n';
    }
    return 0;
}
