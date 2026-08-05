#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int dp[105][100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    pii A[105];
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        A[i] = {a,b};
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=k; j++) {
            if (A[i].fi > j) dp[i][j] = dp[i-1][j];
            else {
                dp[i][j] = max(dp[i-1][j], dp[i-1][j-A[i].fi] + A[i].se);
            }
        }
    }

    cout << dp[n][k] << '\n';

    return 0;
}