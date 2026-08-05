#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

bool A[1010][1010];
int dp[1010][1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m;
    while (1) {
        memset(dp, 0, sizeof(dp));
        cin>>n>>m;
        if (n == 0) break;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) cin>>A[i][j];
        }
        int res = 0;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (A[i][j] == 0) continue;
                dp[i][j] = min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]}) + 1;
                res = max(res, dp[i][j]);
            }
        }
        cout<<res<<'\n';

    }
    return 0;
}