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

int A[100100];
int B[100100];
int dp[100100][3];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<n; i++) cin>>B[i];
    dp[1][0] = A[1];
    dp[1][2] = B[1];
    for (int i=2; i<=n; i++) {
        dp[i][0] = (dp[i-1][0]+dp[i-1][1]+dp[i-1][2])%mod*A[i]%mod;
        dp[i][1] = (dp[i-1][0]+dp[i-1][1])%mod*B[i-1]%mod;
        dp[i][1] += dp[i-1][2]*(B[i-1]-1)%mod;
        if (dp[i][1] >= mod) dp[i][1] -= mod;
        dp[i][2] = (dp[i-1][0]+dp[i-1][1]+dp[i-1][2])%mod*B[i]%mod;
    }
    cout<<(dp[n][0]+dp[n][1])%mod<<'\n';
    return 0;
}