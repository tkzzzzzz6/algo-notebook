#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x, y;
    cin >> n >> x >> y;

    vector<int> U(n), V(n);
    vector<vector<pair<int, int>>> g(n + 1); // {相邻点, 边编号}

    for (int i = 0; i < n; ++i) {
        cin >> U[i] >> V[i];
        g[U[i]].push_back({V[i], i});
        g[V[i]].push_back({U[i], i});
    }

    // ---------- 1. 删叶子，找出环 ----------
    vector<int> deg(n + 1);
    vector<int> fa(n + 1, -1); // 被删除点指向环的父节点
    vector<int> fe(n + 1, -1); // 与父节点之间的边编号
    vector<bool> removed(n + 1, false);
    vector<int> order;

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        deg[i] = (int)g[i].size();
        if (deg[i] == 1) q.push(i);
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        removed[v] = true;
        order.push_back(v);

        // 被删除时，剩下的唯一邻居就是朝向环的父节点
        for (auto [to, id] : g[v]) {
            if (removed[to]) continue;

            fa[v] = to;
            fe[v] = id;

            if (--deg[to] == 1) q.push(to);
            break;
        }
    }

    // ---------- 2. 求每个点挂在哪个环上结点 ----------
    vector<int> bel(n + 1, -1);

    // 没被删除的点都在环上
    for (int i = 1; i <= n; ++i) {
        if (!removed[i]) bel[i] = i;
    }

    // 逆序处理删除顺序，保证父节点的 bel 已经求出
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int v = order[i];
        bel[v] = bel[fa[v]];
    }

    int a = bel[x];
    int b = bel[y];

    // x、y 挂在同一个环上位置，只有一条简单路径
    if (a == b) {
        cout << -1 << '\n';
        return 0;
    }

    // 默认所有边保持输入方向，之后修改两条路径上的边
    vector<pair<int, int>> ans(n);
    for (int i = 0; i < n; ++i) {
        ans[i] = {U[i], V[i]};
    }

    // ---------- 3. 定向 x -> a 的树枝路径 ----------
    for (int v = x; v != a; v = fa[v]) {
        ans[fe[v]] = {v, fa[v]};
    }

    // ---------- 4. 定向 b -> y 的树枝路径 ----------
    // 从 y 向 b 爬，但边的方向应当是从父节点指向当前节点
    for (int v = y; v != b; v = fa[v]) {
        ans[fe[v]] = {fa[v], v};
    }

    // ---------- 5. 按顺序遍历环 ----------
    // cv[i] -> cv[(i+1)%L] 对应边 ce[i]
    vector<int> cv = {a};
    vector<int> ce;

    int pre = -1;
    int cur = a;

    while (true) {
        int nxt = -1;
        int edgeId = -1;

        for (auto [to, id] : g[cur]) {
            // 只走环上的边，并且不返回上一个环上结点
            if (!removed[to] && to != pre) {
                nxt = to;
                edgeId = id;
                break;
            }
        }

        ce.push_back(edgeId);

        if (nxt == a) break; // 已经绕环一周

        cv.push_back(nxt);
        pre = cur;
        cur = nxt;
    }

    int L = (int)cv.size();
    int k = 0;
    while (cv[k] != b) ++k;

    // ---------- 6. 定向环上第一条 a -> b 的弧 ----------
    for (int i = 0; i < k; ++i) {
        ans[ce[i]] = {cv[i], cv[i + 1]};
    }

    // ---------- 7. 定向环上第二条 a -> b 的弧 ----------
    // 从 a 沿反方向走到 b
    int pos = 0;
    while (pos != k) {
        int p = (pos - 1 + L) % L;

        // ce[p] 连接 cv[p] 和 cv[pos]
        ans[ce[p]] = {cv[pos], cv[p]};
        pos = p;
    }

    for (auto [u, v] : ans) {
        cout << u << ' ' << v << '\n';
    }

    return 0;
}
