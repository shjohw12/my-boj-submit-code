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
const int mod = 1e9+9;

int A[1010];
int B[1010];
int dp[15][1010][1010];
int psum[15][1010][1010];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m,K; cin>>n>>m>>K;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=m; i++) cin>>B[i];
    dp[0][0][0] = 1;
    for (int k=1; k<=K; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (A[i] > B[j]) dp[k][i][j] = k==1 ? 1 : psum[k-1][i-1][j-1];
            }
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) psum[k][i][j] = (psum[k][i-1][j] + psum[k][i][j-1] - psum[k][i-1][j-1] + mod + dp[k][i][j])%mod;
        }
    }
    cout<<psum[K][n][m]<<'\n';
    return 0;
}