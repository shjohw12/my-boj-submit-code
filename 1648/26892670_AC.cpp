#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 9901;

int dp[16][16][1<<15];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    for (int i=0; i<1<<(m+1); i++) {
        dp[n+1][1][i] = 1;
    }
    for (int i=n; i; i--) {
        for (int j=m; j; j--) {
            for (int k=0; k<1<<(m+1); k++) {
                if (k & 1) {
                    dp[i][j][k] = j==m ? dp[i+1][1][k>>1] : dp[i][j+1][k>>1];
                    continue;
                }
                if (i != n) {
                    if (~k & (1<<m)) {
                        dp[i][j][k] += j==m ? dp[i+1][1][(k>>1)|(1<<(m-1))] : dp[i][j+1][(k>>1)|(1<<(m-1))];
                        if (dp[i][j][k] >= mod) dp[i][j][k] -= mod;
                    }
                }

                if (j != m) {
                    if (~k & (1<<1)) {
                        dp[i][j][k] += dp[i][j+1][(k>>1)|(1<<0)];
                        if (dp[i][j][k] >= mod) dp[i][j][k] -= mod;
                    }
                }
            }
        }
    }
    cout<<dp[1][1][0]<<'\n';
    return 0;
}