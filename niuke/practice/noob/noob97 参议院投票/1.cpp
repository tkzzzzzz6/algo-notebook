#include <queue>
class Solution {
public:
    /**
     * 代码中的类名、方法名、参数名已经指定，请勿修改，直接返回方法规定的值即可
     *
     * 求出最终获胜帮派的名称
     * @param s string字符串
     * @return string字符串
     */
    string predictVictory(string s) {
        // write code here
        std::queue<int> rq, dq;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] == 'D')
                dq.push(i);
            else
                rq.push(i);
        }

        while (!dq.empty() && !rq.empty()) {
            int r = rq.front();
            rq.pop();
            int d = dq.front();
            dq.pop();
            if (r < d)
                rq.push(r + s.size());
            else
                dq.push(d + s.size());
        }

        if (!rq.empty()) {
            return "Red";
        } else {
            return "Dark";
        }
    }
};
