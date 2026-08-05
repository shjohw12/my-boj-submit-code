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
    int n,k,B; cin>>n>>k>>B;
    vector<pii> v;
    v.pb(mp(-1,0));
    for (int i=1; i<=n; i++) {
        int a,b; cin>>b>>a;
        v.pb(mp(a,b));
    }
    sort(ahen(v));
    v.erase(unique(ahen(v)), v.end());
    pii A[1010];
    int idx = 0;
    for (int i=1; i<zmrl(v); i++) {
        if (v[i].fi > v[i-1].fi) {
            idx++;
            A[idx] = mp(v[i].fi, v[i].se == 1 ? 0 : 1);
        }
        else A[idx].se = 2;
    }
    int dp[1010][4];
    memset(dp, -1, sizeof(dp));
    if (A[1].se == 0) {
        for (int j=1; j<=k; j++) {
            dp[j][0] = 1;
            dp[j][3] = 2;
            if (j>=2) dp[j][2] = 2;
        }
    }
    else if (A[1].se == 1) {
        for (int j=1; j<=k; j++) {
            dp[j][1] = 1;
            dp[j][3] = 2;
            if (j>=2) dp[j][2] = 2;
        }
    }
    else {
        for (int j=1; j<=k; j++) {
            dp[j][3] = 2;
            if (j>=2) dp[j][2] = 2;
        }
    }
    for (int i=2; i<=idx; i++) {
        for (int j=k; j>=1; j--) {
            if (A[i].se != 0) dp[j][0] = -1;
            else {
                if (dp[j][0] != -1) dp[j][0] += A[i].fi-A[i-1].fi;
                if (dp[j][2] != -1) {
                    if (dp[j][0] == -1) dp[j][0] = dp[j][2] + A[i].fi-A[i-1].fi;
                    else dp[j][0] = min(dp[j][0], dp[j][2] + A[i].fi-A[i-1].fi);
                }
                for (int it=0; it<4; it++) {
                    if (dp[j-1][it] != -1) {
                        if (dp[j][0] == -1) dp[j][0] = dp[j-1][it] + 1;
                        else dp[j][0] = min(dp[j][0], dp[j-1][it] + 1);
                    }
                }
            }

            if (A[i].se != 1) dp[j][1] = -1;
            else {
                if (dp[j][1] != -1) dp[j][1] += A[i].fi-A[i-1].fi;
                if (dp[j][2] != -1) {
                    if (dp[j][1] == -1) dp[j][1] = dp[j][2] + A[i].fi-A[i-1].fi;
                    else dp[j][1] = min(dp[j][1], dp[j][2] + A[i].fi-A[i-1].fi);
                }
                for (int it=0; it<4; it++) {
                    if (dp[j-1][it] != -1) {
                        if (dp[j][1] == -1) dp[j][1] = dp[j-1][it] + 1;
                        else dp[j][1] = min(dp[j][1], dp[j-1][it] + 1);
                    }
                }
            }

            if (dp[j][2] != -1) dp[j][2] += (A[i].fi-A[i-1].fi)*2;
            if (dp[j-1][0] != -1) {
                if (dp[j][2] == -1) dp[j][2] = dp[j-1][0] + A[i].fi-A[i-1].fi + 1;
                else dp[j][2] = min(dp[j][2], dp[j-1][0] + A[i].fi-A[i-1].fi + 1);
            }
            if (dp[j-1][1] != -1) {
                if (dp[j][2] == -1) dp[j][2] = dp[j-1][1] + A[i].fi-A[i-1].fi + 1;
                else dp[j][2] = min(dp[j][2], dp[j-1][1] + A[i].fi-A[i-1].fi + 1);
            }
            if (j>=2) {
                for (int it=0; it<4; it++) {
                    if (dp[j-2][it] != -1) {
                        if (dp[j][2] == -1) dp[j][2] = dp[j-2][it] + 2;
                        else dp[j][2] = min(dp[j][2], dp[j-2][it] + 2);
                    }
                }
            }

            if (dp[j][3] != -1) dp[j][3] += (A[i].fi-A[i-1].fi)*2;
            for (int it=0; it<4; it++) {
                if (dp[j-1][it] != -1) {
                    if (dp[j][3] == -1) dp[j][3] = dp[j-1][it] + 2;
                    else dp[j][3] = min(dp[j][3], dp[j-1][it] + 2);
                }
            }
        }
    }
    int res = 1e9;
    for (int i=0; i<4; i++) {
        if (dp[k][i] != -1) res = min(res, dp[k][i]);
    }
    cout<<res<<'\n';
    return 0;
}