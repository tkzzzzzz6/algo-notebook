/*
 * @Author: tkzzzzzz6
 * @Date: 2026-12-14 09:32:10
 * @LastEditors: tkzzzzzz6
 * @LastEditTime: 2026-12-14 09:32:17
 */
#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353, N = 3e5 + 5;
long long fac[N];

int main() {
    fac[0] = 1;
    for (int i = 1; i < N; i++) fac[i] = fac[i - 1] * i % MOD;
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        unordered_map<long long, long long> cnt;
        cnt.reserve(n * 2);
        for (int i = 0; i < n; i++) {
            long long x;
            scanf("%lld", &x);
            cnt[x]++;
        }
        long long s = 0;
        for (auto &[v, c] : cnt) s = (s + c * (c - 1)) % MOD;
        long long ans = (1LL * n % MOD * fac[n] % MOD
                         - (n > 1 ? fac[n - 1] * s % MOD : 0) + MOD)
                        % MOD;
        printf("%lld\n", ans);
    }
}