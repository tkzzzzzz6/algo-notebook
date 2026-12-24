#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<array<ll, 2>> dp(n + 1);

    // 初始化
    dp[1] = {0, 1LL << 60};
    dp[2][0] = dp[2][1] = abs(a[1] - a[2]);

    for (int i = 3; i <= n; ++i) {
        // 情况一：第 i 个学生不交换
        dp[i][0] = min(
            dp[i - 1][0] + abs(a[i - 1] - a[i]),
            dp[i - 1][1] + abs(a[i - 2] - a[i]));

        // 情况二：第 i 个学生与第 i-1 个学生交换

        // 第 i-2 个学生没有交换
        dp[i][1] = dp[i - 2][0] + abs(a[i - 2] - a[i]);

        // 第 i-2 个学生与第 i-3 个学生交换
        if (i >= 4) {
            dp[i][1] = min(
                dp[i][1],
                dp[i - 2][1] + abs(a[i - 3] - a[i]));
        }

        // 加上最后两个学生之间的身高差
        dp[i][1] += abs(a[i] - a[i - 1]);
    }

    cout << min(dp[n][0], dp[n][1]) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
