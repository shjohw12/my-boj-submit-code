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

int dp[255][62505];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int A[255],B[255];
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i]>>B[i];
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;

    for (int i=0; i<n; i++) {
        for (int j=0; j<=i*250; j++) {
            if (dp[i][j] < 0) continue;
            dp[i+1][j+A[i+1]] = dp[i+1][j+A[i+1]] < 0 ? dp[i][j] : min(dp[i][j], dp[i+1][j+A[i+1]]);
            dp[i+1][j] = dp[i+1][j] < 0 ? dp[i][j]+B[i+1] : min(dp[i+1][j], dp[i][j]+B[i+1]);
        }
    }
    int res = n*250;
    for (int j=0; j<=n*250; j++) {
        if (dp[n][j] < 0) continue;
        res = min(res, max(j, dp[n][j]));
    }
    cout << res << '\n';

    return 0;
}