#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

int Set[305];
vector<int> scc[305], adj[305];

int Find(int x) {
    return Set[x] == x ? x : Set[x] = Find(Set[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        char A[305][305];
        for (int i=1; i<=n; i++) {
            cin>>(A[i]+1);
            Set[i] = i;
            scc[i].clear();
            adj[i].clear();
        }
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                if (A[i][j] == '1' && A[j][i] == '1') {
                    int a = Find(i), b = Find(j);
                    if (a != b) Set[a] = b;
                }
            }
        }
        for (int i=1; i<=n; i++) {
            scc[Find(i)].pb(i);
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (i == j || A[i][j] == '0') continue;
                int a = Find(i), b = Find(j);
                if (a != b) adj[a].pb(b);
            }
        }
        vector<vector<int> > dist(n+5, vector<int>(n+5, inf));
        set<pii> s;
        for (int i=1; i<=n; i++) {
            sort(ahen(adj[i]));
            adj[i].erase(unique(ahen(adj[i])), adj[i].end());
            for (auto &nxt : adj[i]) {
                dist[i][nxt] = 1;
                s.insert({i, nxt});
            }
        }
        for (int k=1; k<=n; k++) {
            for (int i=1; i<=n; i++) {
                for (int j=1; j<=n; j++) {
                    if (i==j) continue;
                    if (dist[i][j] == 1) {
                        if (dist[i][k] < inf && dist[k][j] < inf) s.erase({i, j});
                    }
                    else if (dist[i][j] == inf) {
                        if (dist[i][k] < inf && dist[k][j] < inf) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                        }
                    }
                }
            }
        }
        vector<pii> res;
        for (int i=1; i<=n; i++) {
            if (zmrl(scc[i]) <= 1) continue;
            for (int j=0; j<zmrl(scc[i])-1; j++) {
                res.pb({scc[i][j], scc[i][j+1]});
            }
            res.pb({scc[i][zmrl(scc[i])-1], scc[i][0]});
        }
        cout << zmrl(res) + zmrl(s) << '\n';
        for (auto &cur: s) {
            cout << cur.fi << ' ' << cur.se << '\n';
        }
        for (auto &cur: res) {
            cout << cur.fi << ' ' << cur.se << '\n';
        }
    }
    return 0;
}