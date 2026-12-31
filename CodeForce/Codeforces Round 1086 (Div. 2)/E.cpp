/*
 * Codeforces Round 1086 (Div. 2) E. Subsegment Inversion
 *
 * 思路：
 *   s_i 一次区间取反能得到 s_j  <=>  s_i ^ s_j 恰好是一段连续的 1。
 *   对串 s 做差分编码 e (长度 M = m+1)：
 *     e[0] = s[0], e[k] = s[k-1] ^ s[k] (1 <= k <= m-1), e[m] = s[m-1]
 *   连续 1 段在 e 编码下恰好贡献 2 个 1（区间两个端点），
 *   于是问题转化为：n 个长度为 M 的向量中，汉明距离恰为 2 的点对数。
 *
 *   距离为 2 的两个向量恰好共享 2 个"翻转一位"的结果 z，
 *   而完全相同的一对向量共享全部 M 个 z，故
 *     sum_z C(c_z, 2) = M * P0 + 2 * P2
 *   P0 为相等向量对数，P2 即答案。
 *
 *   用 64 位随机底数滚动哈希表示向量，翻转第 k 位只需 O(1)：
 *   总复杂度 O(nm log(nm))。
 */
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    const int M = m + 1;

    // 随机奇数底数（结果与种子无关，种子只为让底数不可被针对性构造）
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    const unsigned long long B = rng() | 1ULL;

    vector<unsigned long long> pw(M);
    pw[0] = 1;
    for (int k = 1; k < M; ++k) pw[k] = pw[k - 1] * B;

    vector<unsigned long long> zset;
    zset.reserve((size_t)n * M);
    vector<unsigned long long> vec_hash;
    vec_hash.reserve(n);

    string s;
    vector<int> e(M);
    for (int i = 0; i < n; ++i) {
        cin >> s;
        // 差分编码 e (长度 M)：e[0]=s[0], e[k]=s[k-1]^s[k], e[m]=s[m-1]
        e[0] = s[0] - '0';
        for (int k = 1; k < m; ++k) e[k] = (s[k] != s[k - 1]);
        e[m] = s[m - 1] - '0';
        unsigned long long h = 0;
        for (int k = 0; k < M; ++k)
            if (e[k]) h += pw[k];
        vec_hash.push_back(h);
        // 翻转第 k 位：系数 0->1 加 pw[k]，1->0 减 pw[k]
        for (int k = 0; k < M; ++k)
            zset.push_back(e[k] ? h - pw[k] : h + pw[k]);
    }

    sort(zset.begin(), zset.end());
    sort(vec_hash.begin(), vec_hash.end());

    long long sum_c2 = 0, p0 = 0;
    for (size_t l = 0, r; l < zset.size(); l = r) {
        for (r = l; r < zset.size() && zset[r] == zset[l]; ++r);
        long long c = (long long)(r - l);
        sum_c2 += c * (c - 1) / 2;
    }
    for (size_t l = 0, r; l < vec_hash.size(); l = r) {
        for (r = l; r < vec_hash.size() && vec_hash[r] == vec_hash[l]; ++r);
        long long c = (long long)(r - l);
        p0 += c * (c - 1) / 2;
    }

    cout << (sum_c2 - (long long)M * p0) / 2 << '\n';
    return 0;
}
