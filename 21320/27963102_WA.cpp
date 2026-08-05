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

int dp[3030];
int dp2[3030];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;

    dp[1] = dp[2] = 0;
    dp2[2] = 1;
    for (int i=3; i<=n; i++) {
        for (int j=i-2; j; j--) {
            dp[i] += 2*dp[j] + 2;
            dp[i] %= mod;
        }
        dp2[i] = dp[i-2] + 2;
        for (int j=i-3; j; j--) {
            dp2[i] += 3*dp[j] + 3;
            dp2[i] %= mod;
        }
    }
    if (k==1) cout<<min(dp2[n], dp[n]+1)%mod<<'\n';
    else cout<<(dp[n] + (k != n))%mod<<'\n';
    return 0;
}