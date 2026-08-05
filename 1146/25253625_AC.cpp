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
const int mod = 1e6;

int dp[105][105][2];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    if (n<=2) {
        cout<<n<<'\n';
        return 0;
    }
    dp[1][1][0] = dp[1][1][1] = 1;
    dp[2][2][0] = dp[2][1][1] = 1;
    for (int i=3; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            for (int k=1; k<=i; k++) {
                if (j==k) continue;
                if (j<k) {
                    for (int it=j; it<=i-2; it++) {
                        dp[i][k][0] = (dp[i][k][0]+dp[i-2][it][0])%mod;
                    }
                }
                else {
                    for (int it=1; it<=j-2; it++) {
                        dp[i][k][1] = (dp[i][k][1]+dp[i-2][it][1])%mod;
                    }
                }
            }
        }
    }
    int res = 0;
    for (int i=1; i<=n; i++) {
        res=(res+(dp[n][i][0]+dp[n][i][1])%mod)%mod;
    }
    cout<<res<<'\n';
    return 0;
}