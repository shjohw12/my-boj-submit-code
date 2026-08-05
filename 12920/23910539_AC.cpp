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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    vector<pii> item;
    for (int i=1; i<=n; i++) {
        int a,b,c; cin>>a>>b>>c;
        int sum=0;
        for (int j=0;; j++) {
            if (sum+(1LL<<j) > c) break;
            sum+=(1LL<<j);
            item.pb({a*(1LL<<j), b*(1LL<<j)});
        }
        item.pb({a*(c-sum), b*(c-sum)});
    }
    int dp[2][10010];
    memset(dp[0], 0, sizeof(int)*(m+5));
    n=zmrl(item);
    for (int i=0; i<n; i++) {
        memcpy(dp[1], dp[0], sizeof(int)*(m+5));
        for (int j=1; j<=m; j++) {
            if (j-item[i].fi>=0) dp[1][j]=max(dp[1][j], dp[0][j-item[i].fi]+item[i].se);
        }
        memcpy(dp[0], dp[1], sizeof(int)*(m+5));
    }
    cout<<dp[0][m]<<'\n';

    return 0;
}