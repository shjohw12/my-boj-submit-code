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

int dp[2020][2020];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[2020];
    for (int i=1; i<=n; i++) cin>>A[i];
    memset(dp, 0x40, sizeof(dp));
    dp[1][0] = 0;

    for (int i=1; i<n; i++) {
        dp[i+1][0] = min(dp[i+1][0], dp[i][0]+abs(A[i+1]-A[i]));
        dp[i+1][i] = min(dp[i+1][i], dp[i][0]);
        for (int j=1; j<i; j++) {
            dp[i+1][j] = min(dp[i+1][j], dp[i][j]+abs(A[i+1]-A[i]));
            dp[i+1][i] = min(dp[i+1][i], dp[i][j]+abs(A[i+1]-A[j]));
        }
    }

    int res = dp[n][0];
    for (int i=1; i<n; i++) res=min(res,dp[n][i]);
    cout<<res<<'\n';

    return 0;
}