#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int dp[105][105];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,p; cin>>n>>m>>p;
    dp[0][0] = 1;
    for (int i=1; i<=p; i++) {
        for (int j=1; j<=n; j++) {
            dp[i][j] += dp[i-1][j-1]*(n-j+1)%mod;
            if (dp[i][j] >= mod) dp[i][j] -= mod;
            if (j > m) dp[i][j] += dp[i-1][j]*(j-m)%mod;
            if (dp[i][j] >= mod) dp[i][j] -= mod;
        }
    }
    cout<<dp[p][n]<<'\n';
    return 0;
}