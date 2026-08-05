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
using pp = pair<pii, pii>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    char A[22][22];
    pii dist[22][22];
    memset(dist, 0, sizeof(dist));
    for (int i=0; i<n; i++) cin>>A[i];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (A[i][j] != '.') {
                dist[i][j].fi = A[i][j]-'0';
            }
        }
    }
    for (int i=0; i<n; i++) cin>>A[i];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (A[i][j] != '.') {
                dist[i][j].se = A[i][j]-'0';
            }
        }
    }
    vector<pp> edge;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (dist[i][j].fi) {
                edge.pb(mp(mp(i, j),mp(dist[i][j].fi, dist[i][j].se)));
            }
        }
    }
    int dp[22][200];
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int i=1; i<n; i++) {
        for (auto &e : edge) {
            int a = e.fi.fi, b = e.fi.se, w1 = e.se.fi, w2 = e.se.se;
            for (int j=w1; j<200; j++) {
                if (dp[a][j-w1] == -1) continue;
                if (dp[b][j] == -1) dp[b][j] = dp[a][j-w1]+w2;
                else dp[b][j] = min(dp[b][j], dp[a][j-w1]+w2);
            }
        }
    }
    int res = -1;
    for (int j=0; j<200; j++) {
        if (dp[1][j] == -1) continue;
        if (res == -1) res = j*dp[1][j];
        else res = min(res, j*dp[1][j]);
    }
    cout<<res<<'\n';
    return 0;
}