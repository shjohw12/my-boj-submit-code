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

int dp[100100][30];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    int C[35];
    int A[100100];
    for (int tc=1; tc<=TC; tc++) {
        int n,m,c; cin>>n>>m>>c;
        for (int i=1; i<=m; i++) cin>>C[i];
        for (int i=1; i<=n; i++) cin>>A[i];
        dp[0][0] = 0;
        for (int i=1; i<=m; i++) dp[0][i] = c;
        for (int i=1; i<=n; i++) {
            for (int j=0; j<=m; j++) {
                dp[i][j] = inf;
                for (int k=0; k<=m; k++) {
                    int t = dp[i-1][k] + (j==k ? 0 : c) + (A[i]==j ? 0 : C[A[i]]);
                    dp[i][j] = min(dp[i][j], t);
                }
            }
        }
        int res = dp[n][0];
        for (int i=1; i<=m; i++) res = min(res, dp[n][i]);
        cout<<res<<'\n';
    }
    return 0;
}