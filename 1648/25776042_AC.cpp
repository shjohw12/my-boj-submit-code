#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 9901;

int dp[15*15][1<<14];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    dp[n*m+1][0] = 1;
    for (int i=n*m; i>=1; i--) {
        for (int j=0; j<1<<m; j++) {
            if (j&1) {
                dp[i][j] += dp[i+1][j>>1];
                dp[i][j] %= mod;
            }
            else {
                dp[i][j] += dp[i+1][(j>>1)|(1<<m-1)];
                dp[i][j] %= mod;
                if (~j&2 && i%m) {
                    dp[i][j] += dp[i+1][j>>1|1];
                    dp[i][j] %= mod;
                }
            }
        }
    }
    cout<<dp[1][0]<<'\n';
    return 0;
}