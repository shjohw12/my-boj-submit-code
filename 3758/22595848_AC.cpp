#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, pii>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,k,t,m; cin>>n>>k>>t>>m;
        int score[105][105]; memset(score, 0, sizeof(score));
        pp rank[105];
        for (int i=1; i<=n; i++) {
            rank[i] = {{10000, 0}, {0, i}};
        }
        for (int i=1; i<=m; i++) {
            int a,b,s; cin>>a>>b>>s;
            int cur = 10000 - rank[a].fi.fi;
            if (s > score[a][b]) {
                cur += s - score[a][b];
                score[a][b] = s;
            }
            rank[a] = {{10000-cur, rank[a].fi.se+1}, {i, a}};
        }
        sort(rank+1, rank+n+1);
        for (int i=1;; i++) {
            if (rank[i].se.se == t) {
                cout << i << '\n';
                break;
            }
        }
    }
    return 0;
}