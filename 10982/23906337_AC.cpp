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

int dp[2][100100];
int A[10010], B[10010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        for (int i=1; i<=n; i++) cin>>A[i]>>B[i];
        dp[0][0] = 0;

        for (int i=0; i<n; i++) {
            memset(dp[1], -1, sizeof(int)*(100*(i+1)+1));
            for (int j=0; j<=100*i; j++) {
                if (dp[0][j]<0) continue;
                dp[1][j+A[i+1]] = dp[1][j+A[i+1]] < 0 ? dp[0][j] : min(dp[0][j], dp[1][j+A[i+1]]);
                dp[1][j] = dp[1][j] < 0 ? dp[0][j]+B[i+1] : min(dp[1][j], dp[0][j]+B[i+1]);
            }
            memcpy(dp[0],dp[1], sizeof(int)*(100*(i+1)+1));
        }

        int res = 100*n;
        for (int j=0; j<=100*n; j++) {
            if (dp[0][j] < 0) continue;
            res = min(res, max(j, dp[0][j]));
        }

        cout<<res<<'\n';

    }
    return 0;
}