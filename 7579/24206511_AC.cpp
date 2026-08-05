#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[105],C[105];
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>C[i];
    int dp[10010];
    memset(dp, 0, sizeof(dp));
    for (int i=1; i<=n; i++) {
        for (int j=100*n; j>=C[i]; j--) {
            dp[j]=max(dp[j], dp[j-C[i]]+A[i]);
        }
    }
    int res = 100*n;
    for (int j=0; j<100*n; j++) {
        if (dp[j]>=m) {
            res=j;
            break;
        }
    }
    cout<<res<<'\n';
    return 0;
}