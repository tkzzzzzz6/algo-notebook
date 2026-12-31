/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-23 02:39:16
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-23 03:01:10
 */
#include <iostream>
#include <queue>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    bool vis[1001] = {};
    queue<int> cache;
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (vis[x]) continue;

        if (cache.size() < m) {
            cache.push(x);
        } else {
            vis[cache.front()] = false;
            cache.pop();
            cache.push(x);
        }

        ++ans;
        vis[x] = true;
    }

    cout << ans << endl;
}
// 64 位输出请用 printf("%lld")
