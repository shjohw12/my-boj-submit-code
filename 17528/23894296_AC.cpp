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

int dp[62510];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int A[255],B[255];
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i]>>B[i];
    memset(dp, -1, sizeof(dp));
    dp[0] = 0;

    for (int i=0; i<n; i++) {
        int tdp[62510];
        memset(tdp, -1, sizeof(dp));
        for (int j=0; j<=i*250; j++) {
            if (dp[j] < 0) continue;
            tdp[j+A[i+1]] = tdp[j+A[i+1]] < 0 ? dp[j] : min(dp[j], tdp[j+A[i+1]]);
            tdp[j] = tdp[j] < 0 ? dp[j]+B[i+1] : min(tdp[j], dp[j]+B[i+1]);
        }
        memcpy(dp, tdp, sizeof(int)*(250*(i+1)+5));
    }
    int res = n*250;
    for (int j=0; j<=n*250; j++) {
        if (dp[j] < 0) continue;
        res = min(res, max(j, dp[j]));
    }
    cout << res << '\n';
    return 0;
}