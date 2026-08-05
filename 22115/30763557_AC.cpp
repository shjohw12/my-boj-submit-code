#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,K; cin>>n>>K;

    vector<int> A(n+5);
    for (int i=1; i<=n; i++) cin>>A[i];


    vector<int> dp(100100, inf);
    dp[0] = 0;

    for (int i=1; i<=n; i++) {

        auto dp_nxt = dp;

        for (int j=0; j<=1000*(i-1); j++) {
            dp_nxt[j + A[i]] = min(dp[j + A[i]], dp[j] + 1);
        }

        swap(dp, dp_nxt);
    }

    int res = dp[K];
    if (res == inf) res = -1;

    cout<<res<<'\n';


    return 0;
}