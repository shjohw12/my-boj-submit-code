#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dist[1515][1515];
int dp[1515][1515][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>dist[i][j];
    }

    memset(dp, 0x3f, sizeof dp);

    dp[2][1][0] = dp[2][1][1] = dist[1][2];
    for (int i=3; i<=n; i++) {
        for (int j=1; j<i-1; j++) {
            dp[i][j][0] = dp[i-1][j][0] + dist[i][i-1];
            dp[i][j][1] = dp[i-1][j][1] + dist[i][i-1];
        }
        for (int j=1; j<i-1; j++) {
            dp[i][i-1][0] = min(dp[i][i-1][0], dp[i-1][j][1] + dist[i][j]);
            dp[i][i-1][1] = min(dp[i][i-1][1], dp[i-1][j][0] + dist[i][j]);
        }
    }
    int res = inf;
    for (int i=1; i<n; i++) {
        res = min(res, dp[n][i][0]);
        res = min(res, dp[n][i][1]);
    }
    cout<<res<<'\n';
    return 0;
}