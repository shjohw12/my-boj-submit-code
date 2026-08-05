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
using pp = pair<pii, pii>;

int dp[10010][105];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        vector<pp> edge;
        int n,m,k; cin>>n>>m>>k;
        for (int i=0; i<=m; i++) {
            for (int j=1; j<n; j++) dp[i][j]=1LL<<60;
            dp[i][n]=0;
        }
        while (k--) {
            int a,b,c,d; cin>>a>>b>>c>>d;
            edge.pb({ {a,b}, {c,d} });
        }
        for (int i=1; i<=m; i++) {
            for (auto &cur : edge) {
                if (i>=cur.se.fi && dp[i][cur.fi.fi] > dp[i-cur.se.fi][cur.fi.se] + cur.se.se) {
                    dp[i][cur.fi.fi] = dp[i-cur.se.fi][cur.fi.se] + cur.se.se;
                }
            }
        }
        if (dp[m][1]==1LL<<60) cout<<"Poor KCM\n";
        else cout<<dp[m][1]<<'\n';
    }
    return 0;
}