#include <iostream>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        bool dp[101] = {};

        int target = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                int x;
                cin >> x;

                if (i == 1 && j == 1) {
                    target = x;
                    dp[j] = true;
                    continue;
                }

                dp[j] = (x == target) && (dp[j - 1] || dp[j]);
            }
        }

        cout << (dp[m] ? "Yes\n" : "No\n");
    }
    return 0;
}
