#include<bits/stdc++.h>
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
    int n,k;cin >> n >> k;
    
    vector<ll> ans;

    if(k > n + 1){
        cout << "NO\n";
        return;
    }

    if(k == 1){
        ans = {1LL << n};
    }else if(k == 2){
        ans = {1,(1LL << n) + 1};
    }else{
        int len = 0;
        ll x;
        if((n - k) & 1){
            len = k - 1;
            x = (1LL << n) + (1LL << (k - 2));
        }else{
            len = k;
            x = (1LL << n) + (1LL << (k - 1));
        }
        ans.push_back(1);
        ans.push_back(3);
        while((int)ans.size() < len)ans.push_back(ans.back()*2);
        ans.push_back(x);
    }

    cout << "YES\n";
    cout << ans.size() << endl;
    for(int i = 0;i<(int)ans.size();++i){
        if(i)cout << ' ';
        cout << ans[i];
    }
    cout << endl;
    return;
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