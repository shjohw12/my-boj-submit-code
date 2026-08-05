#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

bool dp[5005005][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int T,a,b; cin>>T>>a>>b;

    dp[0][0] = 1;

    for (int i=1; i<=T; i++) {
        if (i >= a) dp[i][0] |= dp[i-a][0];
        if (i >= b) dp[i][0] |= dp[i-b][0];
    }

    for (int i=1; i<=T; i++) {
        dp[i/2][1] |= dp[i][0];
    }

    for (int i=1; i<=T; i++) {
        if (i >= a) dp[i][1] |= dp[i-a][1];
        if (i >= b) dp[i][1] |= dp[i-b][1];
    }

    for (int i=T; i; i--) {
        if (dp[i][0] || dp[i][1]) {
            cout<<i<<'\n';
            return 0;
        }
    }


    return 0;
}