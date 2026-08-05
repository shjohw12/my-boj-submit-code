#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int dp[10010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    vector<pii> item;
    for (int i=1; i<=n; i++) {
        int a,b,c; cin>>a>>b>>c;
        for (int j=0;; j++) {
            if ((1LL<<j) > c) break;
            item.pb({a*(1LL<<j), b*(1LL<<j)});
        }
    }
    n=zmrl(item);
    for (int i=0; i<n; i++) {
        for (int j=m; j>=item[i].fi; j--) {
            dp[j]=max(dp[j], dp[j-item[i].fi]+item[i].se); 
        }
    }
    cout<<dp[m]<<'\n';

    return 0;
}