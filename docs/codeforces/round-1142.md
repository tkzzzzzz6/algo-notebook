# Codeforces 第 1142 轮中文题解

根据 MikeMirzayanov 发布的[官方题解](https://codeforces.com/blog/entry/160082)整理。正文按题目归纳，补充了中文题意和部分示例。每道题的解法后都附有原文的完整 C++ 程序，仅增加中文注释。各程序独立编译，建议使用 GNU C++17 或更高版本。

## 作者前言（译文）

感谢大家参加 Codeforces 第 1142 轮比赛，尤其感谢参与出题和测试的朋友！赛前我请大家赛后聊聊题目难度安排得怎么样。你觉得这次平衡得好吗？如果能把你所在组别的两道题调换顺序，你会选哪两道？为什么？下面是全部 16 道题的题解。欢迎在评论区提问，也欢迎分享你的做法。

<a id="round-index"></a>

## 题目索引

点击中文题名跳转到解法和代码，点击各组题号打开原题。同一道题在多个组别出现时，共用一份题解。

[Div. 3 比赛入口](https://codeforces.com/contest/2304) | [Div. 2 比赛入口](https://codeforces.com/contest/2303) | [Div. 1 比赛入口](https://codeforces.com/contest/2302)

| 中文题解 | Div. 3 | Div. 2 | Div. 1 |
| --- | --- | --- | --- |
| [疲惫的骑士](#cf2304a) | [2304A](https://codeforces.com/contest/2304/problem/A) | — | — |
| [最后一块巧克力](#cf2304b) | [2304B](https://codeforces.com/contest/2304/problem/B) | [2303A](https://codeforces.com/contest/2303/problem/A) | — |
| [最小极差](#cf2304c) | [2304C](https://codeforces.com/contest/2304/problem/C) | — | — |
| [猫头鹰子序列](#cf2304d) | [2304D](https://codeforces.com/contest/2304/problem/D) | [2303B](https://codeforces.com/contest/2303/problem/B) | [2302A](https://codeforces.com/contest/2302/problem/A) |
| [一步换座](#cf2304e) | [2304E](https://codeforces.com/contest/2304/problem/E) | [2303C](https://codeforces.com/contest/2303/problem/C) | — |
| [猴子跳树（简单版）](#cf2304f1) | [2304F1](https://codeforces.com/contest/2304/problem/F1) | [2303D1](https://codeforces.com/contest/2303/problem/D1) | — |
| [猴子跳树（困难版）](#cf2304f2) | [2304F2](https://codeforces.com/contest/2304/problem/F2) | [2303D2](https://codeforces.com/contest/2303/problem/D2) | [2302B](https://codeforces.com/contest/2302/problem/B) |
| [二阶差分（排列，小数据）](#cf2304g1) | [2304G1](https://codeforces.com/contest/2304/problem/G1) | — | — |
| [二阶差分（排列）](#cf2304g2) | [2304G2](https://codeforces.com/contest/2304/problem/G2) | [2303F1](https://codeforces.com/contest/2303/problem/F1) | [2302D1](https://codeforces.com/contest/2302/problem/D1) |
| [二阶差分（任意数组）](#cf2303f2) | — | [2303F2](https://codeforces.com/contest/2303/problem/F2) | [2302D2](https://codeforces.com/contest/2302/problem/D2) |
| [受人尊敬的上司](#cf2304h) | [2304H](https://codeforces.com/contest/2304/problem/H) | [2303E](https://codeforces.com/contest/2303/problem/E) | [2302C](https://codeforces.com/contest/2302/problem/C) |
| [无环图之间的转换](#cf2303g) | — | [2303G](https://codeforces.com/contest/2303/problem/G) | [2302E](https://codeforces.com/contest/2302/problem/E) |
| [唯一出价拍卖（简单版）](#cf2302f1) | — | — | [2302F1](https://codeforces.com/contest/2302/problem/F1) |
| [唯一出价拍卖（困难版）](#cf2302f2) | — | — | [2302F2](https://codeforces.com/contest/2302/problem/F2) |
| [反转树边](#cf2302g) | — | — | [2302G](https://codeforces.com/contest/2302/problem/G) |
| [天平博弈](#cf2302h) | — | — | [2302H](https://codeforces.com/contest/2302/problem/H) |

## CF2304A

**疲惫的骑士** · Tired Knights · 贪心 · 上下界

[Div. 3 A](https://codeforces.com/contest/2304/problem/A)

**题意** 一排骑士的初始实力依次是 $a_1,\ldots,a_n$。每次挑相邻两人决斗，强者获胜，平手时任选一人获胜。实力为 $x,y$ 的两人决斗后，胜者的实力变为 $\max(x,y)-1$，败者离场。求最后一名骑士能达到的最大实力。

**思路** 假设第 $i$ 名骑士笑到最后。他还在场时，左边和右边的人无法交手，所以每个非空的方向都至少要由他亲自打一次。用 $[P]$ 表示条件成立时取 $1$，否则取 $0$。答案的上界为

$$
\max_{1\le i\le n}\bigl(a_i-[i>1]-[i<n]\bigr).
$$

**为什么能取到** 选使上式最大的 $i$，先让他左右两边各自决斗到最多剩一人，再处理最后一两场。即使他中途落败，接替他的胜者也至少有 $x-1$ 点实力，其中 $x$ 是他上场前的实力。每场至多损失一点，最终结果便能达到上界。

**复杂度** 时间 $O(n)$，额外空间 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, ans = -1;
        cin >> n;
        // 枚举最后留下的骑士。只要他还在，左右两边就不能直接交手。
        for (int i = 1; i <= n; ++i) {
            int a;
            cin >> a;
            // 每个非空方向至少要打一场，两个布尔表达式分别扣掉这两份消耗。
            // 先让两侧各自决出胜者。即使第 i 人落败，接替者的实力也至多比他低 1。
            ans = max(ans, a - (i > 1) - (i < n));
        }
        cout << ans << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304B

**最后一块巧克力** · The Last Piece · 逆向贪心

[Div. 3 B](https://codeforces.com/contest/2304/problem/B) · [Div. 2 A](https://codeforces.com/contest/2303/problem/A)

**题意** 每次把巧克力掰成不等长且非空的两段，留下短段记作 `S`，留下长段记作 `L`。最后恰好剩一格。根据记录求最少需要多少格巧克力，无解输出 $-1$。

**倒着推** 从最后一格出发，令 $x=1$。从右往左读记录，每步补回当时吃掉的部分。

- 遇到 `S`，吃掉的那段比 $x$ 长，至少有 $x+1$ 格，更新 $x\gets 2x+1$。
- 遇到 `L`，吃掉一格就够了，更新 $x\gets x+1$。若此时 $x=1$，就没有更短的非空段，无解。这只会发生在原记录以 `L` 结尾时。

**为什么可行** 两种补法都能实际做到，而且留下的格数越多，所需的原长度越大。因此每一步都取最小值就能得到全局最小值。例如 `SLS` 逆推得到 $1\to3\to4\to9$。最多 $50$ 次操作，使用 64 位有符号整数即可。

**复杂度** 时间 $O(|s|)$，额外空间 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        string s;
        cin >> s;
        // 最后剩一格，不可能还存在比它更短的非空巧克力段。
        if (s.back() == 'L') {
            cout << -1 << endl;
            continue;
        }
        // 从最后一格倒推，x 表示完成剩余记录至少需要的格数。
        reverse(s.begin(), s.end());
        // 连续 50 次 S 会得到 2^51 - 1，需用 64 位整数。
        long long x = 1;
        // 留下短段时最少补回 x+1 格，留下长段时只需补回 1 格。
        for (char c : s)
            x = (c == 'S' ? 2 * x + 1 : x + 1);
        cout << x << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304C

**最小极差** · Minimum Difference · 构造 · 整除

[Div. 3 C](https://codeforces.com/contest/2304/problem/C)

**题意** 构造 $n$ 个互不相同、总和为 $s$ 的正整数，让最大值与最小值之差尽量小。无解输出 $-1$。

**做法** 先写下 $1,2,\ldots,n$，它们的和 $T=n(n+1)/2$ 已是可能的最小值。若 $s<T$，则无解。否则把多出来的部分写成 $s-T=qn+r$，其中 $0\le r<n$。每个数先加 $q$，再给最大的 $r$ 个数各加 $1$，从而保持严格递增。

**例子** 若 $n=5,s=23$，就多出 $8=5\times1+3$。先得到 $2,3,4,5,6$，再把最后三个数各加一，得到 $2,3,5,6,7$。

**为什么最优** 极差至少为 $n-1$，取等当且仅当这 $n$ 个数连续。连续整数只能由初始序列整体平移得到，因而要求 $r=0$。当 $r>0$ 时，极差至少为 $n$，上述构造恰好达到它。

**复杂度** 时间 $O(n)$，边算边输出时额外空间 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <iostream>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, s;
        cin >> n >> s;
        // 互异正整数的最小总和是 1+2+…+n，d 为还需分配的增量。
        int d = s - n * (n + 1) / 2;
        if (d < 0) {
            cout << -1 << endl;
            continue;
        }
        // 全部加 q 不改变极差。若 r 非零，就不可能让所有数连续。
        int q = d / n, r = d % n;
        for (int i = 1; i <= n; ++i) {
            if (i > 1)
                cout << ' ';
            // 若有余数，只给最大的 r 个数再加 1，保持严格递增且极差只增加 1。
            cout << i + q + (i > n - r);
        }
        cout << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304D

**猫头鹰子序列** · Ooowl · 枚举 · 前缀计数

[Div. 3 D](https://codeforces.com/contest/2304/problem/D) · [Div. 2 B](https://codeforces.com/contest/2303/problem/B) · [Div. 1 A](https://codeforces.com/contest/2302/problem/A)

**题意** 给定长度为 $n$ 的小写字母串 $s$，最多替换 $k$ 个字符。求修改后最长的猫头鹰子序列的长度，要求至少有一个 `o`，随后恰好是 `w` 和 `l`。找不到时输出 $0$。

**先固定结尾** 下标从 $0$ 开始。记 $p$ 为最后一个 `l` 的位置，没有就取 $-1$。从左到右枚举用作 `w` 的位置 $i$，直到 $n-2$。令 $c$ 为拼出结尾 `wl` 所需的最少修改次数。

- 如果 $s_i$ 不是 `w`，就要改一次。
- 如果 $p\le i$，右侧没有现成的 `l`，还要改一次。由于右侧至少有一个字符，这一步总能做到。

**再补前缀** 设 $t$ 为 $i$ 左侧已有的 `o` 的个数。仅当 $c\le k$ 时考虑更新答案。剩下的每次修改都能多得到一个 `o`，但左侧总共只有 $i$ 个位置，故最多可取

$$
m=\min(i,t+k-c).
$$

当 $m>0$ 时，用 $m+2$ 更新最大长度。无论本轮预算是否足够，处理完当前位置后，若它原本是 `o`，再把 $t$ 加一。

**复杂度** 时间 $O(n)$，额外空间 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, k;
        string s;
        cin >> n >> k >> s;
        // 记录最后一个 'l' 的下标。若不存在，-1 会让任意位置都需要补一个 'l'。
        int last = -1;
        for (int i = 0; i < n; ++i)
            if (s[i] == 'l')
                last = i;

        int cnt = 0, ans = 0;
        // 尝试把第 i 位用作 'w'，右侧必须为 'l' 留出至少一个位置。
        for (int i = 0; i + 1 < n; ++i) {
            // 分别计算改出 'w' 和在它右侧补出 'l' 的代价。
            int cost = (s[i] != 'w') + (last <= i);
            // 把剩余次数都用来增加 'o'，最多只能占满左边的 i 个位置。
            int len = min(i, cnt + k - cost);
            // 先保证预算足够且至少有一个 'o'，再加上结尾 'wl' 的长度。
            if (cost <= k && len > 0)
                ans = max(ans, len + 2);
            // 最后才更新 cnt，避免本轮把同一位置同时用作 'o' 和 'w'。
            cnt += (s[i] == 'o');
        }
        cout << ans << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304E

**一步换座** · One-Step Shuffle · 前缀动态规划

[Div. 3 E](https://codeforces.com/contest/2304/problem/E) · [Div. 2 C](https://codeforces.com/contest/2303/problem/C)

**题意** 一排学生同时换座，每人只能留在原位或移动一格，每个座位最终恰好一人。给定原身高序列 $a$，求换座后相邻身高差的绝对值之和的最小值。

**从第一个座位看** 如果第一人去了第二个座位，只有第二人能补上他的空位。去掉排好的部分，剩余队伍依然遵循同样的规则。因此整排可以切成若干块，每块要么一人不动，要么两人互换。

**为什么要同时考虑多次交换** 对 $[1,2,5,4,3,6]$，原来的代价是 $9$，单独交换任意相邻两人都无法降低代价。但同时交换第 $3,4$ 人和第 $5,6$ 人，得到 $[1,2,4,5,6,3]$，代价降到 $8$。

**前缀动态规划** 把前 $i$ 个人排好，最后一块只有一人时的最小代价记为 $f_i$，最后一块两人互换时的最小代价记为 $g_i$。这两种排法的末尾身高分别为 $a_i,a_{i-1}$，因此只要知道最后一块的类型，就能算出接上新身高 $x$ 的代价。记这个最小总代价为 $C(i,x)$，对应代码中的 `add(i, x)`。

$$
C(i,x)=\min\bigl(f_i+|a_i-x|,\ g_i+|a_{i-1}-x|\bigr).
$$

上式用于 $i\ge2$。边界为 $C(0,x)=0$、$C(1,x)=|a_1-x|$，初始 $f_1=0$、$g_1=+\infty$。

**转移** 一人块直接接上 $a_i$。两人块依次接上 $a_i,a_{i-1}$，还需计入块内的身高差。对 $i\ge2$ 有

$$
\begin{aligned}
f_i&=C(i-1,a_i),\\
g_i&=C(i-2,a_i)+|a_i-a_{i-1}|.
\end{aligned}
$$

两种结尾覆盖了所有合法排法。答案为 $\min(f_n,g_n)$，累计代价要用 64 位整数。

**复杂度** 时间 $O(n)$，额外空间 $O(n)$。只保留最近两个前缀的状态可将额外空间降至 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        // 前 i 人排好后，f[i] 表示末人未动时的最小代价，g[i] 表示最后两人互换时的最小代价。
        // 只有一人时无法互换，g[1] 保持为足够大的值。累计代价用 64 位整数。
        vector<long long> f(n + 1), g(n + 1, 1LL << 60);
        // 试着把身高 x 接到已排好的前 i 人之后，返回新的最小总代价。
        auto add = [&](int i, int x) {
            // 接到空队列时不会产生相邻身高差。
            if (i == 0) return 0LL;
            // 两种结尾的最后一个身高分别是 a[i] 和 a[i-1]，只需补上新边界的代价。
            return min(f[i] + abs(a[i] - x), g[i] + abs(a[i - 1] - x));
        };
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            // 第 i 人不动，直接接在前 i-1 人后面。
            f[i] = add(i - 1, a[i]);
            // 若末两人互换，先把 a[i] 接到前 i-2 人之后，再计入与 a[i-1] 的身高差。
            if (i > 1)
                g[i] = add(i - 2, a[i]) + abs(a[i] - a[i - 1]);
        }
        cout << min(f[n], g[n]) << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304F1

**猴子跳树（简单版）** · Monkey on Trees (Easy Version) · 逆向扫描

[Div. 3 F1](https://codeforces.com/contest/2304/problem/F1) · [Div. 2 D1](https://codeforces.com/contest/2303/problem/D1)

**题意** 树按横坐标从小到大排列，第 $i$ 棵树的横坐标和高度分别为 $x_i,h_i$。猴子从第 $1$ 棵树出发，只能向右跳。由树 $i$ 跳到树 $j$ 要求 $x_j-x_i+h_j\le h_i$，若起跳前休息一次，右端可加 $1$。求到达树 $n$ 的最少休息次数，无法到达则输出 $-1$。

**把坐标和树高相加** 令 $a_i=x_i+h_i$。移项后，不休息时能跳到任意满足 $a_j\le a_i$ 的右侧树，休息后则放宽至 $a_j\le a_i+1$。

**倒序判断能否到达** 把能到终点的树称为可达树。扫描右侧所有可达树时，只需记住其中最小的 $a$ 值 $m$，初始 $m=a_n$。从 $n-1$ 枚举到 $1$，若 $m\le a_i+1$，树 $i$ 也能到终点，更新 $m\gets\min(m,a_i)$。否则连要求最低的树都跳不到，跳过它。

**最少休息次数** 若起点不可达，输出 $-1$。若 $a_n\le a_1$，直接跳到终点即可。否则每次休息至多让 $a$ 增加 $1$，至少要休息 $a_n-a_1$ 次。任取一条可行路线，上升途中必然依次经过所有中间整数值。每个中间值仅保留第一次出现的树，再接上终点，就得到一条每跳恰好上升 $1$ 的路线，达到下界。

**复杂度** 时间 $O(n)$，存下 $a$ 数组后扫描只需额外空间 $O(1)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int& v : a) {
            int x, h;
            cin >> x >> h;
            // 将坐标和树高相加。不休息时 x+h 不能增大，休息后最多增加 1。
            v = x + h;
        }
        // mn 只统计右侧能到终点的树，从中取最小的 x+h。起初只有终点。
        int mn = a[n - 1];
        // 能跳到要求最低的那棵树，就能从 i 到达终点，否则跳到其他候选树也不行。
        for (int i = n - 2; i >= 0; i -= 1)
            if (mn <= a[i] + 1) mn = min(mn, a[i]);
        // 若起点可达，即使它刚刚更新了 mn，这个条件仍成立。若不可达，mn 保持原值。
        if (mn <= a[0] + 1)
            // 上升时只保留每个中间整数值首次出现的树，恰好每升一级休息一次。
            cout << max(0, a[n - 1] - a[0]) << endl;
        else
            cout << -1 << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304F2

**猴子跳树（困难版）** · Monkey on Trees (Hard Version) · 子序列 · 动态规划

[Div. 3 F2](https://codeforces.com/contest/2304/problem/F2) · [Div. 2 D2](https://codeforces.com/contest/2303/problem/D2) · [Div. 1 B](https://codeforces.com/contest/2302/problem/B)

**题意** 猴子要从第 $1$ 棵树跳到第 $n$ 棵树，$x_i,h_i$ 分别为第 $i$ 棵树的横坐标和高度。大风先吹倒恰好 $k$ 棵中间的树，猴子再选路线。求无论哪些树倒下都足以到达终点的最少休息次数。只要有一种倒法使终点不可达，就输出 $-1$。

**化成子序列** 记 $a_i=x_i+h_i$，$d=a_n-a_1$。每次向右跳，不休息时 $a$ 不能增加，休息后最多增加 $1$。若 $d\le1$，直接跳，答案为 $\max(0,d)$。若 $d\ge n$，连跳 $n-1$ 次也不够，输出 $-1$。

其余情况把所有 $a_i$ 减去 $a_1$。可行路线必须依次经过 $1,2,\ldots,d-1$，找到这个子序列后沿它跳也恰好只需休息 $d$ 次。现在的问题是，最少删几棵树能让这个子序列消失？

**把贪心匹配的进度作为状态** 从左到右尽早匹配下一个所需值，越早选就给后面留下越多机会。设 $f_t$ 为处理过的前缀中，恰好匹配了前 $t$ 项所需的最少删除数。初始 $f_0=0$，其余为 $+\infty$。代码中的 `cost[t]` 对应 $f_t$。

遇到值为 $j$ 的中间树，只有 $1\le j<d$ 时才需要处理。只有匹配进度为 $j-1$ 的状态在等它。保留这棵树就免费前进一步，想停在原地就得删掉它。按以下顺序更新，确保先用旧值。

$$
\begin{aligned}
f_j&\gets\min(f_j,f_{j-1}),\\
f_{j-1}&\gets f_{j-1}+1.
\end{aligned}
$$

若 $\min_{0\le t\le d-2} f_t\le k$，则能破坏所有匹配，再多删几棵也无法恢复，输出 $-1$。否则输出 $d$。

**例子** 若 $d=3$，中间序列为 $[1,2,1,2]$，删一项仍有一对 $1,2$。删掉两个 $1$ 就能阻断路线，所以 $k=1$ 时答案为 $3$，$k=2$ 时答案为 $-1$。

**复杂度** 时间 $O(n)$，额外空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int solve(const vector<int>& a, int k) {
    int n = static_cast<int>(a.size());
    int d = a.back() - a[0];
    // 首尾两树不会倒。能直接跳到终点时，无须考虑中间树。
    if (d <= 1) return max(0, d);
    // 即使树全在，最多也只能跳 n-1 次，每次最多上升一级。
    if (d >= n) return -1;
    // 将起点设为 0，沿途必须依次经过 1 到 d-1。每次都尽早匹配下一个值。
    // cost[t] 表示让贪心匹配恰好停在第 t 项所需的最少删树数。用 n 表示不可达。
    vector<int> cost(d, n);
    cost[0] = 0;
    for (int i = 1; i < n - 1; ++i) {
        // j 是相对起点的级别，目标序列以外的值不会推进匹配。
        int j = a[i] - a[0];
        if (j <= 0 || j >= d) continue;
        // 保留当前树，可以从 j-1 免费前进一步。先读取旧代价，再更新 j-1。
        cost[j] = min(cost[j], cost[j - 1]);
        // 若还想停在 j-1，就必须删除这棵树。其他进度无需删树也能保持不变。
        ++cost[j - 1];
    }
    // 末项代表已匹配完整序列，求最小值时将它排除。
    // 若至多删 k 棵就能破坏匹配，再补删也无法恢复。否则总能休息 d 次到达。
    return *min_element(cost.begin(), cost.end() - 1) <= k ? -1 : d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int& v : a) {
            int x, h;
            cin >> x >> h;
            // 将跳跃条件改写成比较 x+h，只有休息后才可能让它增加 1。
            v = x + h;
        }
        cout << solve(a, k) << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2304G1

**二阶差分（排列，小数据）** · Second Derivative (Permutation, Small Constraints) · 枚举 · 构造

[Div. 3 G1](https://codeforces.com/contest/2304/problem/G1)

**题意** 把 $1$ 到 $n$ 排成一个排列 $p$，使它的二阶差分等于给定数组 $b$。本题 $n\le 2500$，可以逐一尝试前两项的差值。

**思路** 整个排列同时加上一个常数，相邻两项的差不会变，二阶差分也不会变。因此可以先让首项为 $0$，最后再把最小值移到 $1$。

**做法** 从 $0$ 开始编号。枚举 $y=p_1-p_0$，范围是 $[1-n,n-1]$。令 $p_0=0,\ p_1=y$，由二阶差分的定义依次算出后面的数。

$$
p_{i+2}=2p_{i+1}-p_i+b_i
$$

每项加上 $1-\min p$，再用布尔数组检查每个数是否都在 $[1,n]$ 内且互不重复。若通过就输出，否则继续枚举。全部失败则输出 $-1$。递推时用 64 位有符号整数。

**例子** 取 $n=4$、$b=[5,-5]$。尝试 $y=-2$ 时得到 $[0,-2,1,-1]$，每项加 $3$ 就得到 $[3,1,4,2]$。

**为什么可行** 真正的首差一定在枚举范围内。选对首差后，递推得到的数组与答案只差一个平移量，而排列的最小值恰好确定了这个量。

**复杂度** 时间 $O(n^2)$，空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n - 2);
    for (ll& x : a)
        cin >> x;
    for (ll& x : b)
        cin >> x;

    // 原数组恰好是 1 到 n。任意排列的首差 y = p[1] - p[0] 都落在这个范围内。
    // 每个候选只需线性检查一次，总时间为 O(n²)。
    for (int y = 1 - n; y <= n - 1; ++y) {
        // 整体平移不改变差分，所以先令 p[0] = 0。vector 会将各项初始化为 0。
        vector<ll> p(n);
        p[1] = y;
        // 已知前两项后，由二阶差分 b[i-2] 唯一确定下一项。中间结果可能很大。
        for (int i = 2; i < n; ++i)
            p[i] = 2 * p[i - 1] - p[i - 2] + b[i - 2];

        // 排列的最小值必须为 1，因此唯一可能的平移量是 1 - low。
        ll low = *min_element(p.begin(), p.end());
        vector<bool> seen(n + 1);
        bool ok = true;
        for (ll& x : p) {
            x += 1 - low;
            // 平移后 x 至少为 1。先判断上界，利用短路求值避免数组越界。
            if (x > n || seen[int(x)]) {
                ok = false;
                break;
            }
            seen[int(x)] = true;
        }
        // n 个数都在 [1,n] 内且互不重复，必然构成一个排列。
        if (ok) {
            cout << p[0];
            for (int i = 1; i < n; ++i)
                cout << ' ' << p[i];
            cout << endl;
            return;
        }
    }
    cout << -1 << endl;
}

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc)
        solve();
}
```

[返回题目索引](#round-index)

## CF2304G2

**二阶差分（排列）** · Second Derivative (Permutation) · 等差数列 · 构造

[Div. 3 G2](https://codeforces.com/contest/2304/problem/G2) · [Div. 2 F1](https://codeforces.com/contest/2303/problem/F1) · [Div. 1 D1](https://codeforces.com/contest/2302/problem/D1)

**题意** 把 $1$ 到 $n$ 重排为一个二阶差分等于 $b$ 的排列。现在 $n$ 可达 $2\cdot 10^5$，利用首尾两项的差就能把首差的候选值缩减到三个。

**构造基准数组** 下标从 $0$ 开始。令 $q_0=q_1=0$，依次计算

$$
q_{i+2}=2q_{i+1}-q_i+b_i.
$$

两个数组若二阶差分相同，一阶差分就相差一个常数，原数组逐项相减便是等差数列。因此任意答案都形如 $p_i=q_i+x+iy$，其中 $x$ 是首项，$y$ 是首差。

**为什么只试三个值** 排列中任意两项之差的绝对值最多为 $n-1$。代入首尾两项，得到

$$
|q_{n-1}+(n-1)y|\le n-1.
$$

所以 $y$ 离 $-q_{n-1}/(n-1)$ 至多为 $1$。把这个商向零取整为 $m$，只试 $m-1,m,m+1$ 即可。比如 $n=4$、$q_3=5$ 时，商为 $-5/3$，候选就是 $-2,-1,0$。

**检验** 每次先算 $q_i+iy$，把最小值平移到 $1$，用布尔数组验证是否恰好得到 $1$ 到 $n$ 各一次。输出任一通过的排列，若都失败则输出 $-1$。

**防止溢出** 因为 $|p_i-p_0|$ 和 $|y|$ 都不超过 $n-1$，每算出一个 $q_i$ 就检查 $|q_i|\le(i+1)(n-1)$。越界立即判无解，避免无解时的后续递推超出 64 位整数范围。

**复杂度** 时间 $O(n)$，空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n - 2);
    for (ll& x : a)
        cin >> x;
    for (ll& x : b)
        cin >> x;

    // r 是排列中两项之差的最大绝对值。以两个零开头，构造二阶差分为 b 的数组 q。
    ll r = n - 1;
    vector<ll> q(n);
    for (int i = 2; i < n; ++i) {
        q[i] = 2 * q[i - 1] - q[i - 2] + b[i - 2];
        // 同二阶差分的数组相差一个等差数列。设首差为 y，则 q[i] = p[i] - p[0] - i*y。
        // 首差和 p[i] - p[0] 的绝对值都不超过 r。越界即可判无解，防止继续递推导致溢出。
        if (abs(q[i]) > (i + 1) * r) {
            cout << -1 << endl;
            return;
        }
    }

    // 首尾之差满足 |q[n-1] + r*y| ≤ r，所以 y 距离实数商 -q[n-1]/r 至多 1。
    // C++ 整数除法向零取整。只试商及左右相邻的两个整数，就能覆盖所有候选。
    ll mid = -q.back() / r;
    for (ll y = mid - 1; y <= mid + 1; ++y) {
        // 加上公差为 y 的等差数列不会改变二阶差分，此时还差一个整体平移量。
        vector<ll> p(n);
        for (int i = 0; i < n; ++i)
            p[i] = q[i] + i * y;

        // 把最小值移到 1。用 seen 检查每个值是否在 [1,n] 内且只出现一次。
        ll low = *min_element(p.begin(), p.end());
        vector<bool> seen(n + 1);
        bool ok = true;
        for (ll& x : p) {
            x += 1 - low;
            // 先排除超过 n 的值，再用 x 作下标。
            if (x > n || seen[int(x)]) {
                ok = false;
                break;
            }
            seen[int(x)] = true;
        }
        if (ok) {
            cout << p[0];
            for (int i = 1; i < n; ++i)
                cout << ' ' << p[i];
            cout << endl;
            return;
        }
    }
    cout << -1 << endl;
}

int main() {
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc)
        solve();
}
```

[返回题目索引](#round-index)

## CF2303F2

**二阶差分（任意数组）** · Second Derivative (Arbitrary Array) · 二分查找 · 排序

[Div. 2 F2](https://codeforces.com/contest/2303/problem/F2) · [Div. 1 D2](https://codeforces.com/contest/2302/problem/D2)

**题意** 给定可含重复值的数组 $a$，求一种重排 $p$，使其二阶差分为 $b$。记极差 $r=\max a-\min a$。

**拆出首差** 从下标 $0$ 开始，取 $q_0=q_1=0$，按 $q_{i+2}=2q_{i+1}-q_i+b_i$ 递推。二阶差分相同的数组之差是等差数列，因此 $p_i=q_i+x+iy$，其中 $y=p_1-p_0$。有 $|y|\le r$，若递推中出现 $|q_i|>(i+1)r$，立即判无解，也能避免后续溢出。

**二分最大的可行值** 分别尝试 $s=1$ 和 $s=-1$。对每种符号，在 $[-r,r]$ 内二分最大的整数 $t$，使数组 $z_i=sq_i+it$ 中任意后项减前项都不超过 $r$。扫描时用当前数减去此前最小值即可检查。由于 $i<j$ 时

$$
z_j-z_i=s(q_j-q_i)+(j-i)t,
$$

每一对的差都随 $t$ 严格增大，所以可行的 $t$ 构成一个前缀。若无解就跳过该符号。

**为什么要试两个符号** 设答案存在。若最小值在最大值之前，就取正号，否则取负号。例如 $[9,9,2,6]$ 取负后，$-9$ 到 $-2$ 的增量恰好为 $7$。在选对符号时，$t=sy$ 使 $z$ 与 $sp$ 只差一个常数，且某对增量正好等于 $r$。再增大 $t$ 就会越界，所以二分恰能找到这个值。若 $r=0$，只需试 $t=0$。

**检验** 取 $y=st$，算出 $q_i+iy$，平移到最小值等于 $\min a$。将副本排序后与排好序的 $a$ 比较，连同重复次数一起检查。相同就输出未排序的构造结果，两次均失败则输出 $-1$。

**复杂度** 时间 $O(n\log n+n\log(r+2))$，空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n - 2);
    for (ll& x : a)
        cin >> x;
    for (ll& x : b)
        cin >> x;

    // r 是原数组的极差，排序后还可以核对构造结果中每个数的出现次数。
    sort(a.begin(), a.end());
    ll r = a.back() - a[0];
    // 取 q[0] = q[1] = 0。具有相同二阶差分的所有答案都形如 p[i] = q[i] + x + i*y。
    vector<ll> q(n);
    for (int i = 2; i < n; ++i) {
        q[i] = 2 * q[i - 1] - q[i - 2] + b[i - 2];
        // 首差 y 和 p[i] - p[0] 的绝对值都不超过 r。及时判无解，避免后续递推溢出。
        if (abs(q[i]) > (i + 1) * r) {
            cout << -1 << endl;
            return;
        }
    }

    // 分别试原序列和逐项取负的序列，至少有一种能让最小值出现在最大值之前。
    for (int s : {1, -1}) {
        // 检查 z[i] = s*q[i] + i*t 的任意后项减前项是否都不超过 r。
        auto fits = [&](ll t) {
            // low 是当前位置之前的最小值，初始只有 z[0] = 0。
            ll low = 0;
            for (int i = 1; i < n; ++i) {
                ll v = s * q[i] + i * t;
                if (v - low > r)
                    return false;
                low = min(low, v);
            }
            return true;
        };

        // 对任意 i < j，t 每增加 1，z[j] - z[i] 就增加 j - i，因此能二分最大的可行 t。
        // 两端是搜索范围外的哨兵。即使 r = 0，也会检查唯一候选 0。
        ll lo = -r - 1, hi = r + 1;
        while (hi - lo > 1) {
            ll m = lo + (hi - lo) / 2;
            if (fits(m))
                lo = m;
            else
                hi = m;
        }
        // lo 仍是左哨兵，说明当前符号下没有可行值。
        if (lo < -r)
            continue;

        // 符号选对时，t = s*y 恰使某对增量达到 r，继续增大就会超限。故首差 y = s*lo。
        vector<ll> p(n);
        for (int i = 0; i < n; ++i)
            p[i] = q[i] + i * (s * lo);
        // 平移构造结果，使它的最小值与原数组相同。
        ll low = *min_element(p.begin(), p.end());
        for (ll& x : p)
            x += a[0] - low;
        // 用副本检查元素及其重复次数，保留 p 的原始顺序用于输出。
        auto sorted = p;
        sort(sorted.begin(), sorted.end());
        if (sorted == a) {
            cout << p[0];
            for (int i = 1; i < n; ++i)
                cout << ' ' << p[i];
            cout << endl;
            return;
        }
    }
    cout << -1 << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc)
        solve();
}
```

[返回题目索引](#round-index)

## CF2304H

**受人尊敬的上司** · Respected Bosses · 换根 · 广度优先搜索

[Div. 3 H](https://codeforces.com/contest/2304/problem/H) · [Div. 2 E](https://codeforces.com/contest/2303/problem/E) · [Div. 1 C](https://codeforces.com/contest/2302/problem/C)

**题意** 给树上 $n$ 名员工分配互不相同的职级 $1$ 到 $n$。以某人为根时，职级高于自己所有后代的员工受到尊敬，叶子也算。要求每个点 $v$ 当根时，受尊敬的人数都恰为给定的 $c_v$。

**观察换根** 假设职级最高的是 $m$。先以 $m$ 为根，标记所有受尊敬的点。改以 $v$ 为根时，只有 $m$ 到 $v$ 这条路径上的点会改变下属。路径上除 $m$ 外的点都成了 $m$ 的上司，因而都不再受尊敬。沿路径每经过一个原来带标记的非根点，人数就少一。

**选根** 若 $n=1$，直接输出 $1$。否则选 $c$ 最大的点 $r$，优先选度为 $1$ 的点。因为原根 $m$ 以外的叶子一定带标记，其 $c$ 比父亲小，所以度为 $1$ 的最大值点只能是 $m$。若最大值点全是内部点，$m$ 到 $r$ 的路径上 $c$ 恒定，把根标记从 $m$ 移到 $r$ 也不会漏标叶子。

**检查与构造** 标记 $r$，按广度优先顺序访问。对父亲 $v$ 和孩子 $u$，若 $c_v-c_u=1$ 就标记 $u$，若差为 $0$ 就要求 $u$ 至少有一个孩子。其余差值均无解。最后标记总数必须等于 $c_r$，任一检查失败都输出 $-1$。

带标记的点取剩余最高职级，其他点取剩余最低职级。由于祖先先于后代分配，前者必高于所有后代，后者必低于自己的孩子。根的总数和每条边的人数变化都正确，所有根的要求便同时成立。

**复杂度** 时间 $O(n)$，空间 $O(n)$。

[查看官方配图](https://espresso.codeforces.com/a9c765507860f49a3bd7a05824cda5c6d9958e73.png)

**原文 C++ 代码（中文注释）**

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t, n;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        cin >> n;
        vector<int> c(n + 1), a(n + 1);
        vector<vector<int>> g(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> c[i];
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // 职级最高的人当根时，受尊敬的人数最多。其他度为 1 的点必比父亲少一人，
        // 所以若某个度为 1 的点也达到最大值，它就必须是根。
        int r = 1;
        for (int v = 2; v <= n; ++v)
            if (c[v] > c[r] || (c[v] == c[r] && g[v].size() == 1))
                r = v;

        // 用 q 做广度优先遍历，保证给父亲分配职级时，其所有后代都还没有分配。
        vector<int> q{r};
        a[r] = n;
        // [lo, hi] 是尚未使用的职级范围。根已拿到最高职级 n。
        int lo = 1, hi = n - 1;
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            int v = q[i];
            for (int u : g[v]) {
                // 职级从 1 开始，非零表示已经访问过。
                if (a[u])
                    continue;
                // 把根从 v 移到孩子 u 后，u 的后代中就有职级最高的 r。
                // 人数恰好减少 1，当且仅当以 r 为根时 u 原本受到尊敬。
                int d = c[v] - c[u];
                // 非根叶子没有下属，一定受到尊敬。因此 d 为 0 时，u 至少要有一个孩子。
                ok &= d == 1 || (d == 0 && g[u].size() > 1);
                // 取 hi 就高于所有后代，取 lo 就低于自己的孩子。
                a[u] = d ? hi : lo;
                if (d)
                    hi -= 1;
                else
                    ++lo;
                q.push_back(u);
            }
        }
        // n - hi 统计所有从高端分配的职级，包含根。核对根的总数后，边上的差就确定了其余计数。
        if (!ok || n - hi != c[r])
            cout << -1 << endl;
        else {
            cout << a[1];
            for (int i = 2; i <= n; ++i)
                cout << ' ' << a[i];
            cout << endl;
        }
    }
}
```

[返回题目索引](#round-index)

## CF2303G

**无环图之间的转换** · Acyclic to Acyclic · 拓扑排序 · 构造

[Div. 2 G](https://codeforces.com/contest/2303/problem/G) · [Div. 1 E](https://codeforces.com/contest/2302/problem/E)

**题意** 同一张无向图有两种无环定向。每次可以反转一条有向边，且操作后仍须无环。要求用至多 $m$ 次操作把第一张图变成第二张图，其中 $m$ 为边数。

**思路** 分别对两张图做拓扑排序。想象把第一个序列改成第二个序列，依次把目标顶点向左移动，放到已经排好的前缀之后。每次只交换相邻的两个点 $u,v$，因此只有这两个点的相对顺序改变。若它们之间有边，就同时反转 $u\to v$。这样所有边依旧从前指向后，图中不会出现环。

**直接排出反转顺序** 记 $p[u]$ 和 $q[u]$ 分别为顶点 $u$ 在两个拓扑序中的位置。只收集第一张图中与目标方向相反的边 $u\to v$，按 $q[v]$ 升序排列，相同时按 $p[u]$ 降序排列。先输出边数，再依次输出原方向的端点 $(u,v)$。

**为什么可行** 顶点 $v$ 按目标顺序依次就位。尚未就位的点保持原来的相对顺序，所以 $v$ 左移时会先经过原位置更靠右的点。排序恰好复现了这些反转，省去了无边相连的交换。每对点至多交换一次，故总能在 $m$ 次内完成。

**例子** 把拓扑序 $[1,2,3]$ 变成 $[3,1,2]$，若三对点间都有边，应先反转 $2\to3$，再反转 $1\to3$。若先反转后者，就会出现环 $1\to2\to3\to1$。

**复杂度** 时间 $O(n+m\log(m+1))$，空间 $O(n+m)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <bits/stdc++.h>

using namespace std;

// 用入度为 0 的点依次构造拓扑序，返回每个顶点在序列中的位置 pos[v]。
vector<int> topo(int n, const vector<pair<int, int>>& e) {
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1), pos(n + 1), q;
    for (auto [u, v] : e) {
        g[u].push_back(v);
        deg[v]++;
    }
    for (int v = 1; v <= n; v++) {
        if (deg[v] == 0) {
            q.push_back(v);
        }
    }
    // 题目保证图无环，所以所有点都会入队。q 同时记录处理顺序，i 是当前队首。
    for (int i = 0; i < n; i++) {
        pos[q[i]] = i;
        for (int v : g[q[i]]) {
            // 移除当前点的出边。v 的最后一个前驱被处理后，它就可以入队。
            deg[v] -= 1;
            if (deg[v] == 0) {
                q.push_back(v);
            }
        }
    }
    return pos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> a(m), b(m);
        for (auto& [u, v] : a) {
            cin >> u >> v;
        }
        for (auto& [u, v] : b) {
            cin >> u >> v;
        }
        // p、q 分别记录初始和目标拓扑序中各点的位置。
        vector<int> p = topo(n, a), q = topo(n, b);
        vector<array<int, 4>> ops;
        for (int i = 0; i < m; i++) {
            // 两图的第 i 条边对应同一对端点，方向不一致时只需反转一次。
            if (a[i] != b[i]) {
                auto [u, v] = a[i];
                // 按目标顺序依次把 v 向左移到位。其余点保持原相对顺序，v 先越过 p[u] 较大的点。
                // 前两项是排序键，后两项记录反转前的边 u → v。
                ops.push_back({q[v], -p[u], u, v});
            }
        }
        // 交换相邻顶点只改变它们的相对顺序，同步反转两点间的边后仍有拓扑序。
        // 排序直接给出这些反转的先后顺序，无须模拟没有边的顶点对之间的交换。
        sort(ops.begin(), ops.end());
        cout << ops.size() << endl;
        for (auto& o : ops) {
            cout << o[2] << ' ' << o[3] << endl;
        }
    }
    return 0;
}
```

[返回题目索引](#round-index)

## CF2302F1

**唯一出价拍卖（简单版）** · Unique Bid Auction (Easy Version) · 二分图匹配

[Div. 1 F1](https://codeforces.com/contest/2302/problem/F1)

**题意** 第 $i$ 位玩家只能在整数区间 $[l_i,r_i]$ 内出价。只要有价格恰好出现一次，就会产生赢家。能否安排所有人的出价，让每种实际报出的价格都至少出现两次？若能，给出一组方案。简单版有 $n\le 100$。

**从出价到匹配** 把每个玩家拆成左右两个副本。若 $i\ne j$ 且两人的区间相交，就允许左侧的 $i$ 匹配右侧的 $j$。在任何可行方案中，把出价相同的人排成一个环，每人指向下一人。每个人恰好指向一人，也恰好被指向一次，因此一定存在完美匹配。

**从匹配还原出价** 用 Kuhn 算法逐个为左侧顶点找增广路。找不到完美匹配就输出 NO。否则，每人指向自己匹配到的人，得到若干长度至少为二的环。

- 偶数环中，按环上的顺序两两配对。
- 奇数环中，找到右端点最小的区间，把它和前后邻居分成三人组。剩下的人再顺次配对。

**为什么三个人能出同一个价** 设中间区间的右端点为 $r$。两个邻居都和它相交，故左端点都不超过 $r$。又因为 $r$ 最小，两者的右端点都不小于 $r$。三人都能出价 $r$。对每个组，统一取组内最大的左端点即可。

**复杂度** 在搜索时直接判断区间是否相交，无需存整张图。时间 $O(n^3)$，额外空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <bits/stdc++.h>

using namespace std;

int n;
long long l[100], r[100];
// mt[u] 记录右侧玩家 u 匹配到的左侧玩家，-1 表示尚未匹配。
int mt[100], used[100];

bool kuhn(int v) {
    // 同一轮增广中，重复访问左侧顶点只会再次走到相同的分支。
    if (used[v]) {
        return false;
    }
    used[v] = 1;
    for (int u = 0; u < n; u++) {
        // 两人不同且区间相交，才可能报同一个价。直接检查就不必存邻接矩阵。
        // 若 u 已匹配，先尝试为原来的搭档另找位置，成功后才能把 u 让给 v。
        if (u != v && max(l[u], l[v]) <= min(r[u], r[v]) &&
            (mt[u] < 0 || kuhn(mt[u]))) {
            mt[u] = v;
            return true;
        }
    }
    return false;
}

int main() {
    int t;
    scanf("%d", &t);
    for (int tc = 0; tc < t; ++tc) {
        scanf("%d", &n);
        for (int i = 0; i < n; i++) {
            scanf("%lld %lld", &l[i], &r[i]);
        }
        fill(mt, mt + n, -1);
        bool ok = true;
        for (int i = 0; i < n; i++) {
            // 每次从新的左侧玩家出发，都要重新标记本轮访问过的顶点。
            fill(used, used + n, 0);
            ok &= kuhn(i);
        }
        // 任意合法方案都能把同价的人连成环，所以不存在完美匹配时一定无解。
        if (!ok) {
            puts("NO");
            continue;
        }
        // 出价必须为正，故 x[s] 为 0 可以用来判断这个环还没有处理。
        vector<long long> x(n, 0);
        for (int s = 0; s < n; s++) {
            if (x[s]) {
                continue;
            }
            // 完美匹配使 mt 成为排列。沿 mt 走一圈，相邻玩家的区间一定相交。
            vector<int> cyc;
            int v = s;
            do {
                cyc.push_back(v);
                v = mt[v];
            } while (v != s);
            // 找右端点最小的区间，它的两个邻居都覆盖这个右端点。
            int k = 0;
            for (int i = 0; i < (int)cyc.size(); i++) {
                if (r[cyc[i]] < r[cyc[k]]) {
                    k = i;
                }
            }
            // 从它的前一个位置开始旋转，让它成为环上的第二个人。
            int start = (k + int(cyc.size()) - 1) % int(cyc.size());
            rotate(cyc.begin(), cyc.begin() + start, cyc.end());
            int i = 0;
            while (i < (int)cyc.size()) {
                // 奇数环的第一组取三人，消去奇数个位置后，其余全都相邻配对。
                int g = i == 0 ? int(cyc.size()) % 2 + 2 : 2;
                // 组内有公共点，所以最大的左端点也落在所有人的区间内。
                long long val = 0;
                for (int j = i; j < i + g; j++) {
                    val = max(val, l[cyc[j]]);
                }
                for (int j = i; j < i + g; j++) {
                    x[cyc[j]] = val;
                }
                i += g;
            }
        }
        puts("YES");
        for (int i = 0; i < n; i++) {
            if (i)
                putchar(' ');
            printf("%lld", x[i]);
        }
        puts("");
    }
    return 0;
}
```

[返回题目索引](#round-index)

## CF2302F2

**唯一出价拍卖（困难版）** · Unique Bid Auction (Hard Version) · 区间贪心 · 堆

[Div. 1 F2](https://codeforces.com/contest/2302/problem/F2)

**题意** 让每位玩家在自己的整数区间 $[l_i,r_i]$ 内出价，且没有任何价格只出现一次。这次 $n$ 可达 $2\cdot10^5$，需要直接利用区间的包含关系。

**先留出可以跟价的玩家** 按左端点降序、左端点相同时按右端点升序排列。若当前右端点比此前的最小值还小，就把区间放入 $S$，其余放入 $W$。把两个列表分别反转。此时 $S$ 的左右端点都严格递增，$W$ 中的每个区间都包含至少一个 $S$ 中的区间，随时可以跟着它出价。

**沿着相交区间分组** 把 $S$ 切成若干条尽量长的链，链内相邻区间相交，不同链互不相交。每条链从 1 开始编号。

1. 若链长为偶数，相邻区间两两配对。
2. 若链长为奇数，检查每个奇数位置 $i$ 能否与后两个区间组成三人组。只需判断 $l_{i+2}\le r_i$。若能，左右各剩偶数人，可以分别配对。
3. 若没有这样的三人组，就从 $W$ 中选一个与这条链相交且尚未使用的区间 $h$，让它和链中第一个与它相交的奇数位置配对。其余人仍可在两边分别配对。

**第三步为何必要** 没有合适的三人组时，第一个人若想与第三个或更远的人同价，前三个区间就会有公共点，产生矛盾。于是前两人必须配对，重复下去必然落单一人。借来的 $h$ 一定能碰到奇数位。若它包含本链的偶数位区间，它也会碰到前一个区间。若它包含另一条链中的区间，它会碰到本链的首项或末项。

**怎样选备用区间** 从左到右处理各链。对需要备用区间且覆盖 $[A,B]$ 的链，将 $W$ 中尚未入堆、左端点不超过 $B$ 的区间放进按右端点排序的小根堆，弹出右端点小于 $A$ 的堆顶。堆空则无解，否则取右端点最小的区间。这样做保留了能延伸得更远的区间。若某方案把堆顶留给更靠右的链，交换两条链的备用区间仍然可行，因为原本分给当前链的区间起点足够靠左，终点也不早于堆顶的终点。

每组都取组内最大的左端点作为出价。对 $W$ 中没用到的区间，在 $S$ 中二分找到首个左端点不小于它左端点的区间，复制其出价即可。

**复杂度** 时间 $O(n\log n)$，空间 $O(n)$。

[查看官方配图](https://espresso.codeforces.com/22a12c999bf0f2c3b9dad072d7036c00ca98fb0c.png)

**原文 C++ 代码（中文注释）**

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    for (int tc = 0; tc < t; ++tc) {
        int n;
        scanf("%d", &n);
        vector<int> l(n), r(n), x(n), id(n), s, w;
        for (int i = 0; i < n; i++) {
            scanf("%d %d", &l[i], &r[i]);
        }
        // 按左端点从大到小扫描。同左端点时先看较短区间，方便识别包含关系。
        iota(id.begin(), id.end(), 0);
        sort(id.begin(), id.end(), [&](int a, int b) {
            return make_pair(-l[a], r[a]) < make_pair(-l[b], r[b]);
        });
        // 只有右端点严格刷新最小值时才加入 s，否则当前区间包含 s.back()，可先留作备用。
        for (int v : id) {
            (s.empty() || r[v] < r[s.back()] ? s : w).push_back(v);
        }
        // 反转后，s 中的左右端点分别严格递增，w 也按左端点非降排列。
        reverse(s.begin(), s.end());
        reverse(w.begin(), w.end());
        // 同组的区间有公共点，所有人统一报最大的左端点。
        auto put = [&](vector<int> g) {
            int v = 0;
            for (int u : g) {
                v = max(v, l[u]);
            }
            for (int u : g) {
                x[u] = v;
            }
        };
        using P = pair<int, int>;
        // 候选区间按右端点从小到大出堆。p 指向 w 中尚未入堆的第一个区间。
        priority_queue<P, vector<P>, greater<>> free;
        size_t p = 0;
        bool ok = true;
        for (int a = 0, b = 0, m = (int)s.size(); a < m && ok; a = ++b) {
            // 在 s 中找出一条相邻区间相交的极大链，两端下标 a、b 都包含在内。
            while (b + 1 < m && l[s[b + 1]] <= r[s[b]]) {
                b++;
            }
            // 链长是 b-a+1。奇数链中从 a 起每次跳两格，保证三人组左右各剩偶数人。
            // 只要第一个区间的右端点能覆盖第三个区间的左端点，这三人就能同价。
            int c = a;
            while ((b - a) % 2 == 0 && c < b && l[s[c + 2]] > r[s[c]]) {
                c += 2;
            }
            vector<int> g = {s[c], s[min(c + 1, b)], s[min(c + 2, b)]};
            // 奇数链没有合适的三人组，必须向 w 借一个与本链相交的区间。
            if ((b - a) % 2 == 0 && c == b) {
                // 先加入起点不晚于链尾的区间，再淘汰终点早于链首的区间。
                for (; p < w.size() && l[w[p]] <= r[s[b]]; p++) {
                    free.push({r[w[p]], w[p]});
                }
                while (!free.empty() && free.top().first < l[s[a]]) {
                    free.pop();
                }
                ok = !free.empty();
                if (!ok) {
                    break;
                }
                // 优先取最早结束的区间，给后面的链保留能延伸得更远的候选。
                int h = free.top().second;
                free.pop();
                // h 一定能碰到链内某个奇数位置。跳过的偶数个人可以两两配对。
                c = a;
                while (max(l[h], l[s[c]]) > min(r[h], r[s[c]]))
                    c += 2;
                g = {s[c], h};
            }
            for (int i = a; i <= b;) {
                // 偶数链只做普通配对。奇数链在 c 处使用事先找到的特殊组 g。
                bool special = i == c && (b - a) % 2 == 0;
                put(special ? g : vector<int>{s[i], s[i + 1]});
                // 三人组消耗链内三项，借用 h 的二人组只消耗链内一项。
                i += special ? 2 * (int)g.size() - 3 : 2;
            }
        }
        if (!ok) {
            puts("NO");
            continue;
        }
        for (int v : w) {
            if (!x[v]) {
                // v 至少包含一个 s 中的区间。找左端点不小于 l[v] 的第一项，
                // 其右端点也最小，因此一定能直接复制它的出价。
                auto it = lower_bound(s.begin(), s.end(), l[v],
                    [&](int a, int b) {
                        return l[a] < b;
                    });
                x[v] = x[*it];
            }
        }
        puts("YES");
        for (int i = 0; i < n; i++) {
            if (i)
                putchar(' ');
            printf("%d", x[i]);
        }
        puts("");
    }
}
```

[返回题目索引](#round-index)

## CF2302G

**反转树边** · Reversing Tree Edges · 树形动态规划 · 扫描线

[Div. 1 G](https://codeforces.com/contest/2302/problem/G)

**题意** 一棵树的每条边都已定向。每次操作可以反转一条边，求让所有有向路径都不超过 $k$ 条边所需的最少操作次数。

**把路径长度换成层数** 给每个点赋一个 $0$ 到 $k$ 的整数，让每条边都从低层指向高层。这样每条路径至多有 $k$ 条边。反过来，任何合法定向都可以用“以该点结尾的最长有向路径长度”作为层数。

**树形动态规划** 任选根。令 $f_v(x)$ 表示顶点 $v$ 在第 $x$ 层时，其子树内部的最少反转次数，不含父边。若原边为父亲 $v$ 指向孩子 $u$，孩子贡献为

$$
g(x)=\min\left(\min_{y>x} f_u(y),\,1+\min_{y<x}f_u(y)\right).
$$

第一项保留方向，第二项反转方向。给定 $x$ 后，各个孩子的贡献可以直接相加。

**每个点只存五个数** 对 $f_u$ 记最小值为 $m$，第一次和最后一次取到它的层数为 $l,r$。再记 $L=\min_{y<l}f_u(y)$，$R=\min_{y>r}f_u(y)$。空集的最小值取 $+\infty$。叶子的五元组为 $(0,0,k,+\infty,+\infty)$。

- 原边为 $v\to u$ 时，分界点是 $r$。左侧取 $m$，右侧取 $m+1$。恰在 $r$ 处取 $\min(R,A+1)$，其中 $l<r$ 时 $A=m$，否则 $A=L$。
- 原边为 $u\to v$ 时，分界点是 $l$。左侧取 $m+1$，右侧取 $m$。恰在 $l$ 处取 $\min(L,B+1)$，其中 $l<r$ 时 $B=m$，否则 $B=R$。

以第一种方向为例，$x<r$ 时可以把孩子放在 $r$，无需反转。$x>r$ 时反转一次即可取到子树最小值，而不反转就只能选代价至少为 $m+1$ 的层。$x=r$ 时父子不能同层，因此要单独比较两侧。

**合并贡献** 如果分界点 $p$ 左边、点上、右边的贡献依次为 $a,b,c$，先把 $a$ 计入初值，在 $p$ 记录增量 $b-a$，若 $p<k$ 再在 $p+1$ 记录 $c-b$。补上第 0 层的零事件，排序后按层合并增量，就得到若干常值段。扫描这些段可求出新的五元组。自底向上处理，根的 $m$ 即为答案。

**复杂度** 每条边至多产生两个增量，时间 $O(n\log n)$，空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <bits/stdc++.h>
using namespace std;
const int INF = 1 << 29;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 0; tc < t; ++tc) {
        int n, k;
        cin >> n >> k;
        vector<vector<int>> g(n);
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            // e / 2 是邻点编号。最低位为 0 表示原边从当前点出发，为 1 表示指向当前点。
            g[u - 1].push_back(2 * (v - 1));
            g[v - 1].push_back(2 * (u - 1) + 1);
        }
        // 从 0 号点建根树，ord 中父节点先于孩子出现。倒序处理就能先算完子树。
        vector<int> par(n), ord{0};
        for (int i = 0; i < n; i++)
            for (int e : g[ord[i]])
                if (e / 2 != par[ord[i]]) {
                    par[e / 2] = ord[i];
                    ord.push_back(e / 2);
                }
        // 依次存最小代价 m、首次和末次取到它的层 l、r，以及 l 左边和 r 右边的最低代价 L、R。
        vector<array<int, 5>> dp(n);
        vector<pair<int, int>> ev;
        for (int i = n - 1; i >= 0; i -= 1) {
            int v = ord[i];
            // 即使没有孩子，也从第 0 层开始扫描，叶子的整段 [0,k] 代价均为 0。
            ev.assign(1, {0, 0});
            int cur = 0;
            for (int e : g[v]) {
                if (e / 2 == par[v])
                    continue;
                int d = e % 2;
                auto [m, l, r, L, R] = dp[e / 2];
                // 原边向下时，孩子能取到最小代价的最高层 r 是分界点。原边向上时对称地取 l。
                int p = d ? l : r;
                // 父子不能同层。恰在分界点时，比较保留原方向和反转一次两种选择。
                // 若 l < r，反转后还能选到另一处最优层，否则只能用另一侧的次优代价。
                int mid = min(d ? L : R, (l < r ? m : (d ? R : L)) + 1);
                // 分界点左边的贡献为 m+d，点上为 mid，右边为 m+1-d。
                // 用两次差分记录贡献的变化，避免枚举全部 k+1 层。
                cur += m + d;
                ev.push_back({p, mid - m - d});
                if (p < k)
                    ev.push_back({p + 1, m + 1 - d - mid});
            }
            sort(ev.begin(), ev.end());
            dp[v] = {INF, 0, k, INF, INF};
            for (int j = 0; j < (int) ev.size(); ) {
                int x = ev[j].first;
                // 合并同一层的全部增量。到下个事件之前，闭区间 [x,y] 的代价都等于 cur。
                while (j < (int) ev.size() && ev[j].first == x)
                    cur += ev[j++].second;
                int y = j < (int) ev.size() ? ev[j].first - 1 : k;
                if (cur < dp[v][0]) {
                    // 出现严格更优的一段，旧最小值就是新 l 左侧的最优代价，右侧还未扫描。
                    dp[v] = {cur, x, y, dp[v][0], INF};
                } else if (cur == dp[v][0]) {
                    // 最小值再次出现时更新最右位置。原来计入 R 的段已不在新 r 右侧。
                    dp[v][2] = y;
                    dp[v][4] = INF;
                } else {
                    // 这一段在当前最右最优层之后，尝试降低 R。
                    dp[v][4] = min(dp[v][4], cur);
                }
            }
        }
        // 根没有父边，也没有层数限制之外的约束，直接取根的最小代价。
        cout << dp[0][0] << endl;
    }
}
```

[返回题目索引](#round-index)

## CF2302H

**天平博弈** · Scales Game · 博弈 · 栈 · 线段树

[Div. 1 H](https://codeforces.com/contest/2302/problem/H)

**题意** Alice 先将一段非空前缀的砝码送到 Bob 的秤盘上。随后 Alice 先手，两人轮流从剩余序列的任一端拿一枚砝码放到自己的秤盘上，放完必须比对方重，无法行动者输。Alice 最多能送出多少总重量且仍能保证获胜？无解输出 0。

**把胜负写成一个阈值** 设第 $i$ 枚砝码重 $a_i$。令 $b_i=a_i-1$，用 $F(B)$ 表示面对序列 $B$ 时，当前玩家还能赢的最大正整数落后量。空序列的阈值为 0。若 $x,z$ 分别是 $B$ 的左右端，$B_l,B_r$ 分别表示删掉左端、右端后的序列，则

$$
F(B)=\max(0,\,x-F(B_l),\,z-F(B_r)).
$$

若当前落后 $d$，拿走左端后，对手落后 $x+1-d$。想让对手输，这个量就要大于 $F(B_l)$，即 $d\le x-F(B_l)$。右端同理。由此归纳可知，恰好在 $1\le d\le F(B)$ 时必胜。

**如何算出所有后缀** 从右向左把 $b_i$ 加进栈，栈顶代表当前后缀最左边的数。设新数是 $x$，栈顶依次为 $y,z$。只要栈中至少有两项且 $y\ge x$、$y\ge z$，弹出 $y,z$，并令

$$
x\leftarrow\max(0,x+z-y).
$$

重复到无法合并，再把 $x$ 压栈，哪怕它为 0。这条规则保持整个序列的胜负阈值不变。

**为什么可以合并** 递推式给出两个性质。一个数改变 $h$，阈值最多改变 $|h|$。如果全局最大值 $M$ 在一端，取它即可达到最优，所以 $F(M,R)=M-F(R)$。利用这两个性质，先对三元组两侧的元素总数归纳，可证中间为全局最大值的三元组能按上式合并。再考虑一般的局部最大值。若它和全局最大值对应的三元组不相交，合并顺序可以互换。若它们共用一个数，如 $(x,y,z,M,v)$，两种顺序都得到 $\max(0,x+z+v-y-M)$。因此可以先处理局部最大值。详细归纳见原文。

**用线段树维护交错和** 合并结束后，内部没有局部最大值，所以最大值必在一端。不断取走最大值，就得到栈中各数按降序排列后的交错和 $v_1-v_2+v_3-\cdots$。例如后缀对应的 $b$ 为 $(5,2,6,5)$ 时，后三项合并为 1，阈值为 $5-1=4$。

预先记录每次出栈和入栈的值并离散化，再按原顺序在线段树上重放。每个节点保存区间内元素个数的奇偶性 $p$ 和降序交错和 $s$。相同数两两抵消，叶子每次只需翻转奇偶性。较大的数在右子树，所以

$$
p=(p_L+p_R)\bmod 2,\qquad s=s_R+(-1)^{p_R}s_L.
$$

每处理完一个后缀，若对应的非空前缀总重量不超过根节点的 $s$，就用它更新答案。前缀和用 64 位整数。

**复杂度** 每个数至多入栈、出栈各一次。时间 $O(n\log n)$，空间 $O(n)$。

**原文 C++ 代码（中文注释）**

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    for (int tc = 0; tc < t; ++tc) {
        int n;
        scanf("%d", &n);
        vector<int> a(n + 1), st, ev;
        // 先累加总重量，稍后从右向左减去后缀。最多有 5×10^5 枚砝码，需要 64 位整数。
        long long pre = 0;
        for (int i = 1; i <= n; i++) {
            scanf("%d", &a[i]);
            pre += a[i];
        }
        // 从右向左扩展后缀，栈顶对应后缀化简后的最左端。
        for (int i = n; i >= 1; i -= 1) {
            // 必须严格超过对方，重量 a[i] 至多能让落后 a[i]-1 的玩家反超。
            int x = a[i] - 1;
            // 新数 x 与栈顶两项 y、z 构成局部峰值时，合并三项不会改变必胜阈值。
            while (st.size() > 1 && st.back() >= x &&
                   st.back() >= st[st.size() - 2]) {
                int y = st.back();
                st.pop_back();
                int z = st.back();
                st.pop_back();
                // 记下移出栈的两个值。合并后的 x 还可能和新的栈顶构成另一个峰值。
                ev.push_back(y);
                ev.push_back(z);
                x = max(0, x + z - y);
            }
            // 合并结果为 0 也要保留，以维持后续三元组的相邻关系。
            st.push_back(x);
            ev.push_back(x);
            // 所有有效值都非负，用 -1 标记当前后缀的事件结束。
            ev.push_back(-1);
        }
        // 先收集全部事件再离散化，这样合并产生的新值也有对应的线段树叶子。
        vector<int> vals(ev.begin(), ev.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = 1;
        while (m < (int)vals.size()) {
            m *= 2;
        }
        // p 记录区间内元素个数的奇偶性，s 记录从大到小排列后的交错和。
        vector<long long> s(2 * m);
        vector<int> p(2 * m);
        long long ans = 0;
        int j = 0;
        for (int i = n; i >= 1; i -= 1) {
            // 本轮处理后缀 [i,n]，pre 是 Alice 起初送给 Bob 的前 i-1 枚砝码总重。
            pre -= a[i];
            for (; ev[j] >= 0; j++) {
                auto it = lower_bound(vals.begin(), vals.end(), ev[j]);
                int q = int(it - vals.begin()) + m;
                // 两个相同的数在交错和里相互抵消，插入和删除都只需翻转奇偶性。
                p[q] ^= 1;
                s[q] = p[q] * ev[j];
                for (q /= 2; q > 0; q /= 2) {
                    // 降序时先取右子树的大数。若右边项数为奇数，左边每一项的符号都要翻转。
                    p[q] = p[2 * q] ^ p[2 * q + 1];
                    s[q] = s[2 * q + 1] +
                           (p[2 * q + 1] ? -s[2 * q] : s[2 * q]);
                }
            }
            // 跳过本轮的 -1 分隔符，此时根节点 s[1] 就是当前后缀的必胜阈值。
            j++;
            // 送出的前缀不能为空，且初始落后量不能超过必胜阈值。
            if (i > 1 && pre <= s[1]) {
                ans = max(ans, pre);
            }
        }
        printf("%lld", ans);
        puts("");
    }
    return 0;
}
```

[返回题目索引](#round-index)
