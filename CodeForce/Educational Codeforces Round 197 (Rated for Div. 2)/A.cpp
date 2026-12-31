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
    int n;cin >> n;
    string s;cin >> s;
    int ans = 0;
    for(int i = 0;i+1<s.size();++i){
        if(s[i] == s[i+1] && (i == 0 || s[i] != s[i-1]))++ans;
    }
    cout << ans << endl;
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