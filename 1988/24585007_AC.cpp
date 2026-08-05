#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int minf = -1e9;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,B; cin>>n>>B;
    int A[3030];
    for (int i=1; i<=n; i++) cin>>A[i];
    int dp[3030][2];
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int i=1; i<=n; i++) {
        for (int j=min(B,i); j>=1; j--) {
            dp[j][0] = max(dp[j][0], dp[j][1]);
            dp[j][1] = max((dp[j-1][1] == -1 ? minf : dp[j-1][1]) + A[i], dp[j-1][0]);
        }
    }
    cout<<max(dp[B][0], dp[B][1])<<'\n';
    return 0;
}