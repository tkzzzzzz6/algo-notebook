#include<bits/stdc++.h>
#include <unordered_map>
#define il inline
#define endl '\n'
using namespace std;

#define pb push_back
#define fastio \
ios::sync_with_stdio(false); \
cin.tie(0);

typedef long long ll;
typedef unsigned long long ull;

const ll N = 5e5+5, mod = 1e9+7, inf = 2e18;
const double eps = 1e-9;
const double PI = 3.1415926;

il void solve(){
    int n;cin >> n;
    vector<int> a(n + 1);
    vector<int> pre(n+1);

    unordered_map<int, int>last;
    last.reserve(2*n);

    for(int i = 1;i<=n;++i){
        cin >> a[i];
        auto it = last.find(a[i]);
        if(it != last.end())pre[i] = it->second;
        last[a[i]] = i;
    }

    ll ans = 0;
    int l = 0;

    for(int j = 1;j<=n;++j){
        if(j >= 2) l = max(l,pre[j - 1]);

        int i1 = pre[j];
        if(i1 > 0 && i1 >= l)++ans;
        int i2 = (i1 > 0) ? pre[i1] : 0;
        if(i2 > 0 && i2 >= l)++ans;
    }

    cout << ans << endl;

}

int main()
{
    fastio;
    
    int t = 1;
    cin >> t;
    while(t--)
    {
        solve();
    }
    
    return 0;
}