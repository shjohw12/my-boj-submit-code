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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,s; cin>>n>>s;
    pii A[50050];
    for (int i=1; i<=n; i++) cin>>A[n+1-i].fi>>A[n+1-i].se;
    int dp[50050][2];
    vector<int> L, R;
    for (int i=n; i>=1; i--) {
        while (zmrl(L) && A[i].fi <= A[L.back()].fi) L.pop_back();
        if (zmrl(L)) {
            int idx = L.back();
            dp[i][0] = min(A[i].fi-A[idx].fi+dp[idx][0], A[idx].se-A[i].fi+dp[idx][1]);
        }
        else {
            dp[i][0] = abs(A[i].fi);
        }
        L.pb(i);
        while (zmrl(R) && A[i].se >= A[R.back()].se) R.pop_back();
        if (zmrl(R)) {
            int idx = R.back();
            dp[i][1] = min(A[idx].se-A[i].se+dp[idx][1], A[i].se-A[idx].fi+dp[idx][0]);
        }
        else {
            dp[i][1] = abs(A[i].se);
        }
        R.pb(i);
    }
    cout<<min(dp[1][0] + s - A[1].fi, dp[1][1] + A[1].se - s)<<'\n';
    return 0;
}