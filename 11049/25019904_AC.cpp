#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using pp = pair<int, pii>;
const int inf = 0x3f3f3f3f3f3f3f3f;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    pp dp[505][505];
    memset(dp, 0x3f, sizeof(dp));
    for (int i=1; i<=n; i++) {
        dp[1][i].fi = 0;
        cin>>dp[1][i].se.fi>>dp[1][i].se.se;
    }
    for (int i=2; i<=n; i++) {
        for (int j=1; i+j-1<=n; j++) {
            for (int k=1; k<=i-1; k++) {
                if (dp[i][j].fi > dp[k][j].fi + dp[i-k][j+k].fi + dp[k][j].se.fi*dp[k][j].se.se*dp[i-k][j+k].se.se) {
                    dp[i][j].fi =  dp[k][j].fi + dp[i-k][j+k].fi + dp[k][j].se.fi*dp[k][j].se.se*dp[i-k][j+k].se.se;
                    dp[i][j].se.fi = dp[k][j].se.fi;
                    dp[i][j].se.se = dp[i-k][j+k].se.se;
                }
            }
        }
    }
    cout<<dp[n][1].fi<<'\n';
    return 0;
}