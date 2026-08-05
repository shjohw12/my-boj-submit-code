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

int dp[3030][3030];
int psum[3030];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    dp[1][1] = dp[2][2] = 0;
    dp[2][1] = 1;
    psum[2] = 1;
    for (int i=3; i<=n; i++) {
        for (int j=i-2; j; j--) {
            dp[i][i] += 2*dp[j][j] + 2;
            dp[i][i] %= mod;
        }
        for (int j=i-1, t=0; j; j--, t++) {
            dp[i][j] = (dp[i][i] + 1 - dp[t][t] + psum[t-1] + mod)%mod;
        }
        psum[i] = psum[i-1] + dp[i][i];
        if (psum[i] >= mod) psum[i] -= mod;
    }
    cout<<dp[n][k]<<'\n';
    return 0;
}