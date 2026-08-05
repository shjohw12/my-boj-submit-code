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

int dp[1010][205];
int adj[205][205];
// <at least, exp>
pi A[205];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,T; cin>>n>>T;
    memset(dp, 0xc0, sizeof dp);
    for (int i=1; i<=n; i++) {
        cin>>A[i].x>>A[i].y;
        if (A[i].x==0) dp[0][i] = 0;
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>adj[i][j];
    }
    for (int t=0; t<T; t++) {
        for (int i=1; i<=n; i++) {
            if (dp[t][i] != minf) {
                dp[t+1][i] = max(dp[t+1][i], dp[t][i] + A[i].y);
                for (int j=1; j<=n; j++) {
                    if (i==j) continue;
                    if (t+adj[i][j] <= T && dp[t][i] >= A[j].x) {
                        dp[t+adj[i][j]][j] = max(dp[t+adj[i][j]][j], dp[t][i]);
                    }
                }
            }
        }
    }
    int res = 0;
    for (int i=1; i<=n; i++) res = max(res, dp[T][i]);
    cout<<res<<'\n';
    return 0;
}