#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // n = 2 时删掉末尾，只剩 1 个元素，平滑值为 0
    if (n == 2) {
        cout << "2\n";
        return 0;
    }

    // 环上的 n 条边
    vector<long long> e(n);
    for (int i = 0; i < n - 1; i++) e[i] = llabs(a[i] - a[i + 1]);
    e[n - 1] = llabs(a[n - 1] - a[0]);

    // 全局最大的 min(n, 4) 条边的下标
    vector<int> T(n);
    iota(T.begin(), T.end(), 0);
    sort(T.begin(), T.end(), [&](int i, int j) { return e[i] > e[j]; });
    T.resize(min(n, 4));

    long long bestVal = LLONG_MAX;
    string bestSeq;

    for (int d = 0; d < n; d++) {
        int leftIdx = (d - 1 + n) % n;
        int rightIdx = (d + 1) % n;

        // 在 S_d（排除 e[d-1], e[d]）中找最大值 M、次大值 M2 及最大边下标
        long long M = -1, M2 = -1;
        int maxEdgeIdx = -1;
        for (int j : T) {
            if (j == leftIdx || j == d) continue;
            if (e[j] > M) {
                M2 = M;
                M = e[j];
                maxEdgeIdx = j;
            } else if (e[j] > M2) {
                M2 = e[j];
            }
        }
        if (M2 == -1) M2 = 0; // n = 3 时 S_d 只有 1 条边

        long long w = llabs(a[leftIdx] - a[rightIdx]);
        int p = (d + 1) % n; // 先转 p 次，再删末尾的 a[d]

        // 方案一：r = 0，删完直接结束
        if (M < bestVal) {
            bestVal = M;
            bestSeq = string(p, '1') + "2";
        }

        // 方案二：r >= 1，删完再转 r 次，消去 S_d 中的最大边
        int r = (maxEdgeIdx - d + n) % n;
        long long val = max(w, M2);
        if (val < bestVal) {
            bestVal = val;
            bestSeq = string(p, '1') + "2" + string(r, '1');
        }
    }

    cout << bestSeq << '\n';
    return 0;
}
