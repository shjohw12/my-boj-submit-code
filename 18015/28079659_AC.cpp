#include<bits/stdc++.h>
// #define int ll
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
const int mod = 1e9;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,b; cin>>n>>b;

    vector<vector<int> > dp(b, vector<int>(4));
    vector<vector<int> > dp_nxt(b, vector<int>(4));

    dp[0][2] = 1;
    for (int j=1; j<b-1; j++) dp[j][0] = 1;
    dp[b-1][1] = 1;

    for (int i=1; i<n; i++) {

        dp_nxt[0][2] = dp[1][2] + dp[1][0];
        if (dp_nxt[0][2] >= mod) dp_nxt[0][2] -= mod;
        dp_nxt[0][3] = dp[1][1] + dp[1][3];
        if (dp_nxt[0][3] >= mod) dp_nxt[0][3] -= mod;

        for (int j=1; j<b-1; j++) {
            for (int k=0; k<4; k++) {
                dp_nxt[j][k] = dp[j-1][k] + dp[j+1][k];
                if (dp_nxt[j][k] >= mod) dp_nxt[j][k] -= mod;
            }
        }

        dp_nxt[b-1][1] = dp[b-2][1] + dp[b-2][0];
        if (dp_nxt[b-1][1] >= mod) dp_nxt[b-1][1] -= mod;
        dp_nxt[b-1][3] = dp[b-2][2] + dp[b-2][3];
        if (dp_nxt[b-1][3] >= mod) dp_nxt[b-1][3] -= mod;

        swap(dp, dp_nxt);
    }

    int res = 0;
    for (int j=1; j<b; j++) {
        res += dp[j][3];
        if (res >= mod) res -= mod;
    }

    cout<<res<<'\n';

    return 0;
}