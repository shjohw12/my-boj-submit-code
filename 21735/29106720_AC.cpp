#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[105];
int dp[105][20];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>A[i];
    memset(dp, 0xc0, sizeof dp);
    int res = dp[0][0] = 1;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            dp[i+1][j+1] = max(dp[i+1][j+1], dp[i][j] + A[i+1]);
            res = max(res, dp[i+1][j+1]);
            if (i < n-1) {
                dp[i+2][j+1] = max(dp[i+2][j+1], dp[i][j]/2 + A[i+2]);
                res = max(res, dp[i+2][j+1]);
            }
        }
    }
    cout<<res<<'\n';

    return 0;
}