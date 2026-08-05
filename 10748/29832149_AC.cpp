#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[105][105];
int dp[105][105];

const int mod = 1000000007;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,K; cin>>n>>m>>K;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin>>A[i][j];
    }

    dp[1][1] = 1;

    for (int i=2; i<=n; i++) {
        for (int j=2; j<=n; j++) {

            for (int ii=1; ii<i; ii++) {
                for (int jj=1; jj<j; jj++) {
                    if (A[i][j] != A[ii][jj]) {
                        dp[i][j] += dp[ii][jj];
                        if (dp[i][j] >= mod) dp[i][j] -= mod;
                    }
                }
            }
        }
    }

    cout<<dp[n][m]<<'\n';


    return 0;
}