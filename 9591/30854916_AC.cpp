#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using P = pair<int,pi>;

double dist[205][205];
int dp[205][205];
P A[205];

double getdist(pi a, pi b, int c) {
    a.first -= b.first; a.second -= b.second;
    return sqrt(a.first * a.first + a.second * a.second + c * c);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int i=0; i<n; i++) {
        cin>>A[i].first>>A[i].second.first>>A[i].second.second;
    }

    fill(&dist[0][0], &dist[0][0] + 205 * 205, 1e18);

    while (m--) {
        int a,b; string s; cin>>a>>b>>s;
        if (s[0] == 'w' || s[0] == 's') {
            dist[a][b] = min(dist[a][b], getdist(A[a].second, A[b].second, (A[a].first - A[b].first) * 5));
            dist[b][a] = min(dist[b][a], getdist(A[a].second, A[b].second, (A[a].first - A[b].first) * 5));
        }
        else if (s[0] == 'l') {
            dist[a][b] = min(dist[a][b], 1.);
            dist[b][a] = min(dist[b][a], 1.);
        }
        else {
            dist[a][b] = min(dist[a][b], 1.);
            dist[b][a] = min(dist[b][a], getdist(A[a].second, A[b].second, (A[a].first - A[b].first) * 5) * 3);
        }
    }

    memset(dp, -1, sizeof(dp));


    for (int i=0; i<n; i++) {

    }


    for (int i=0; i<n; i++) dist[i][i] = 0;

    for (int k=0; k<n; k++) {
        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                if (dist[i][j] > dist[i][k] + dist[k][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    dp[i][j] = k;
                }
            }
        }
    }

    int q; cin>>q;

    function<void(int,int)> solve = [&](int st, int en) {
        if (dp[st][en] == -1) return;
        solve(st, dp[st][en]);
        cout<<dp[st][en]<<' ';
        solve(dp[st][en], en);
    };

    while (q--) {
        int a,b; cin>>a>>b;
        cout<<a<<' '; solve(a,b); cout<<b<<'\n';
    }

    return 0;
}