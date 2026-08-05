#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int mod = int(1e7) + 3;
int A[105];
int dp[105][100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    dp[0][0] = 1;
    for (int i=1; i<=n; i++) {
        memcpy(dp[i], dp[i-1], sizeof(dp[i]));
        for (int j=0; j<=100000; j++) {
            int g = gcd(j, A[i]);
            dp[i][g] += dp[i-1][j];
            if (dp[i][g] >= mod) dp[i][g] -= mod;
        }
    }
    cout<<dp[n][1]<<'\n';


    return 0;
}