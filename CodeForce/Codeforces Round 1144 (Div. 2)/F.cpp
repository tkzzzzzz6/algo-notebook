/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-26 09:41:36
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-26 10:06:53
 */
#include <bits/stdc++.h>
using namespace std;

struct Block {
    char side;
    int bound; // L 段取最大位置，R 段取最小位置
};

int solve(int n, const vector<int> &a, const vector<int> &b) {
    if (a == b) return 0;

    // 找 b 改变升降方向的位置
    int p = 0;
    for (int i = 2; i < n; ++i) {
        bool before = b[i - 1] < b[i];
        bool after = b[i] < b[i + 1];
        if (before != after) {
            if (p != 0) return -1;
            p = i;
        }
    }
    if (p == 0) return 1; // 整体单调

    vector<int> pos(n + 1);
    vector<char> side(n + 1, 'R');
    for (int i = 1; i <= n; ++i) pos[a[i]] = i;
    for (int i = 1; i < p; ++i) side[b[i]] = 'L';

    // 按数值顺序分段，峰顶或谷底不用标记
    vector<Block> g;
    for (int x = 1; x <= n; ++x) {
        if (x == b[p]) continue;
        if (g.empty() || g.back().side != side[x]) {
            g.push_back({side[x], pos[x]});
        } else if (side[x] == 'L') {
            g.back().bound = max(g.back().bound, pos[x]);
        } else {
            g.back().bound = min(g.back().bound, pos[x]);
        }
    }

    int m = g.size();
    int l = 0, best = 0;
    deque<int> qL, qR; // 存段的下标
    for (int r = 0; r < m; ++r) {
        int v = g[r].bound;
        if (g[r].side == 'L') {
            while (!qL.empty() && g[qL.back()].bound <= v)
                qL.pop_back();
            qL.push_back(r);
        } else {
            while (!qR.empty() && g[qR.back()].bound >= v)
                qR.pop_back();
            qR.push_back(r);
        }

        // 没有切口能同时满足当前窗口，移除最左段
        while (!qL.empty() && !qR.empty() && g[qL.front()].bound >= g[qR.front()].bound) {
            if (qL.front() == l) qL.pop_front();
            if (qR.front() == l) qR.pop_front();
            ++l;
        }
        best = max(best, r - l + 1);
    }
    return 1 + m - best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= n; ++i) cin >> b[i];
        cout << solve(n, a, b) << '\n';
    }
    return 0;
}
