#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int mod = int(1e9)+7;

int dp[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;

    dp[0] = dp[1] = 1;

    for (int i=2; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            dp[j] += dp[j-1];
            if (dp[j] >= mod) dp[j] -= mod;
        }
    }

    cout<<dp[n]<<'\n';

    return 0;
}