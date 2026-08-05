#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[505][505];
pi A[505];

inline int dist(pi x, pi y) {
    return abs(x.first - y.first) + abs(x.second - y.second);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,K; cin>>n>>K;
    for (int i=1; i<=n; i++) {
        cin>>A[i].first>>A[i].second;
    }

    memset(dp, 0x3f, sizeof(dp));

    dp[1][0] = 0;

    for (int i=2; i<=n; i++) {
        for (int j=1; j<=i-1; j++) {
            for (int k=0; k<=max(0LL, j-2); k++) {
                dp[i][k + i-j-1] = min(dp[i][k + i-j-1], dp[j][k] + dist(A[i], A[j]));
            }
        }
    }

    int res = dp[n][0];
    for (int i=1; i<=K; i++) {
        res = min(res, dp[n][i]);
    }

    cout<<res<<'\n';

    return 0;
}