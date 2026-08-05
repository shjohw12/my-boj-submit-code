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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int dp[105][10][5];
    // 1 1번증가 2 2번증가 3 1번감소 4 2번감소
    memset(dp, 0, sizeof(dp));
    for (int i=0; i<10; i++) {
        dp[1][i][0] = 1;
    }
    for (int i=2; i<=n; i++) {
        for (int j=0; j<10; j++) {
            if (j>=1) dp[i][j][1] = ( (dp[i-1][j-1][0]+dp[i-1][j-1][3])%mod+dp[i-1][j-1][4] )%mod;
            if (j>=1) dp[i][j][2] = dp[i-1][j-1][1];
            if (j<=8) dp[i][j][3] = ( (dp[i-1][j+1][0]+dp[i-1][j+1][1])%mod+dp[i-1][j+1][2] )%mod;
            if (j<=8) dp[i][j][4] = dp[i-1][j+1][3];
        }
    }
    int res = 0;
    for (int j=0; j<10; j++) {
        for (int k=0; k<5; k++) {
            res=(res+dp[n][j][k])%mod;
        }
    }
    cout<<res<<'\n';
    return 0;
}