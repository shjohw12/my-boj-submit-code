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

int dp[1<<17][17];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[20][20];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) cin>>A[i][j];
    }

    memset(dp, 0x40, sizeof(dp));

    for (int j=0; j<n-1; j++) {
        if (A[n-1][j] > 0) dp[1LL<<j][j] = A[n-1][j];
    }


    for (int i=1; i<((1LL<<(n-1))-1); i++) {
        for (int j=0; j<n-1; j++) {
            if (!(i&(1LL<<j))) continue;
            for (int k=0; k<n-1; k++) {
                if ( (i&(1LL<<k)) || (!A[j][k]) ) continue;
                dp[i|(1LL<<k)][k] = min(dp[i|(1LL<<k)][k], dp[i][j]+A[j][k]);
            }
        }
    }

    int res = 1LL<<29;

    for (int j=0; j<n-1; j++) {
        if (A[j][n-1] > 0) res = min(res, dp[(1LL<<(n-1))-1][j] + A[j][n-1]);
    }

    cout<<res<<'\n';

    return 0;
}