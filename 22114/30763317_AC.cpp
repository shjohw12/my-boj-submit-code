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

    for (int i=1; i<n; i++) cin>>A[i];


    vector<vector<int>> dp(n+5, vector<int>(2));

    dp[n][0] = dp[n][1] = 1;

    int res = 1;

    for (int i=n-1; i; i--) {
        if (A[i] <= K) {
            res = max(res, dp[i][0] = 1 + dp[i+1][0]);
            res = max(res, dp[i][1] = 1 + dp[i+1][1]);
        }
        else {
            res = max(res, dp[i][0] = 1 + dp[i+1][1]);
            dp[i][1] = 1;
        }
    }

    cout<<res<<'\n';


    return 0;
}