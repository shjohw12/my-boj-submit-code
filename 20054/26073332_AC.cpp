#include<bits/stdc++.h>
// #define int long long
#define zmrl(x) (int)(x).size()
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int dp[15][3535];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,K; cin>>n>>K;
    dp[0][0] = dp[1][1] = 1;
    int res = dp[1][n];
    for (int k=2; k<=K; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=0; j<i; j++) {
                for (int kk=0; kk<k; kk++) {
                    dp[k][i] += 1LL*dp[k-1][j]*dp[kk][i-1-j]%mod;
                    if (dp[k][i] >= mod) dp[k][i] -= mod;
                }
                for (int kk=0; kk<k; kk++) {
                    dp[k][i] += 1LL*dp[kk][j]*dp[k-1][i-1-j]%mod;
                    if (dp[k][i] >= mod) dp[k][i] -= mod;
                }
                dp[k][i] -= 1LL*dp[k-1][j]*dp[k-1][i-1-j]%mod;
                if (dp[k][i] < 0) dp[k][i] += mod;
            }
        }
        res += dp[k][n];
        if (res >= mod) res -= mod;
    }
    cout<<res<<'\n';
    return 0;
}