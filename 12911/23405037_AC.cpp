#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;

int dp[15][100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;

    for (int i=1; i<=k; i++) dp[1][i] = 1;

    for (int i=2; i<=n; i++) {
        int sum = 0;
        for (int j=1; j<=k; j++) sum = (sum+dp[i-1][j])%mod;
        for (int j=1; j<=k; j++) dp[i][j] = sum;
        for (int j=1; j<=k; j++) {
            for (int l=j*2; l<=k; l+=j) {
                dp[i][l] = (dp[i][l]-dp[i-1][j]+mod)%mod;
            }
        }
    }

    int res = 0;
    for (int i=1; i<=k; i++) res = (res+dp[n][i])%mod;

    cout << res << '\n';


    return 0;
}