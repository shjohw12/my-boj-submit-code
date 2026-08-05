#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n,sero; cin>>n>>sero;

    pii A[300300];

    for (int i=1; i<=n; i++) cin>>A[i].fi>>A[i].se;

    sort(A+1, A+n+1);

    int dp[300300];

    memset(dp, 0, sizeof(int)*(n+5));

    dp[n] = A[n].se;

    for (int i=n-1; i>=1; i--) {

        int idx = lower_bound(A+i+1, A+n+1, make_pair(A[i].fi+sero, 0LL)) - A;

        dp[i] = max(dp[i+1], A[i].se + dp[idx]);

    }

    cout << dp[1] << '\n';

    return 0;
}