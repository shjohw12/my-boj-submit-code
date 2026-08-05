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
    vector<pii> L, R;
    for (int i=n; i>=1; i--) {
        auto it = lower_bound(ahen(L), mp(A[i].fi, 0LL), greater<pii>());
        if (it == L.end()) {
            dp[i][0] = abs(A[i].fi);
        }
        else {
            int idx = it->se;
            dp[i][0] = min(A[i].fi-A[idx].fi+dp[idx][0], A[idx].se-A[i].fi+dp[idx][1]);
        }
        it = lower_bound(ahen(R), mp(A[i].se, n+1));
        if (it == R.end()) {
            dp[i][1] = abs(A[i].se);
        }
        else {
            int idx = it->se;
            dp[i][1] = min(A[idx].se-A[i].se+dp[idx][1], A[i].se-A[idx].fi+dp[idx][0]);
        }
        while (zmrl(L) && L.back().fi >= A[i].fi) L.pop_back();
        L.pb(mp(A[i].fi, i));
        while (zmrl(R) && R.back().fi <= A[i].se) R.pop_back();
        R.pb(mp(A[i].se, i));
    }
    cout<<min(dp[1][0] + s - A[1].fi, dp[1][1] + A[1].se - s)<<'\n';
    return 0;
}