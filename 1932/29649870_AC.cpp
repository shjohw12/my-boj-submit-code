#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[505][505];
int dp[505][505];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=i; j++) cin>>A[i][j];
    }
    dp[1][1] = A[1][1];
    for (int i=1; i<n; i++) {
        for (int j=1; j<=i; j++) {
            dp[i+1][j] = max(dp[i+1][j], dp[i][j] + A[i+1][j]);
            dp[i+1][j+1] = max(dp[i+1][j+1], dp[i][j] + A[i+1][j+1]);
        }
    }

    int res = dp[n][1];
    for (int i=2; i<=n; i++) res = max(res, dp[n][i]);
    cout<<res<<'\n';



    return 0;
}