#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;
const int inf = 1e6+5;

vector <pii> g[nsize];
bool visited[nsize];
int lca[nsize][21];
pii dist[nsize][21];
int lev[nsize];

void dfs(int node, int l) {
    visited[node] = true;
    lev[node] = l;
    for (pii next : g[node]) {
        if (!visited[next.se]) {
            lca[next.se][0] = node;
            dist[next.se][0] = {next.fi, next.fi};
            dfs(next.se, l+1);
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        g[a].pb({c, b});
        g[b].pb({c, a});
    }
    dfs(1, 1);
    for (int i = 0; i <= 20; i++) dist[0][i] = {inf, 0};
    dist[1][0] = {inf, 0};
    for (int i = 1; i <= 20; i++) {
        for (int j = 1; j <= n; j++) {
            int p = lca[j][i-1];
            lca[j][i] = lca[p][i-1];
            dist[j][i] = {min(dist[j][i-1].fi, dist[p][i-1].fi),
            max(dist[j][i-1].se, dist[p][i-1].se)};
        }
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int d, e;
        scanf("%d%d", &d,&e);
        if (lev[d] > lev[e]) swap(d, e);
        int resmin = inf, resmax = 0;
        for (int i = 20; i >= 0; i--) {
            if (lev[d] <= lev[lca[e][i]]) {
                resmin = min(resmin, dist[e][i].fi);
                resmax = max(resmax, dist[e][i].se);
                e = lca[e][i];
            }
        }
        if (d != e) {
            for (int i = 20; i >= 0; i--) {
                if (lca[d][i] != lca[e][i]) {
                    d = lca[d][i];
                    e = lca[e][i];
                    resmin = min(resmin, min(dist[d][i].fi, dist[d][i].fi));
                    resmax = max(resmax, max(dist[e][i].se, dist[e][i].se));
                }
            }
            if (d != e) {
                for (int i = 0;; i++) {
                    if (lca[d][i] == lca[e][i]) {
                        resmin = min(resmin, min(dist[d][i].fi, dist[d][i].fi));
                        resmax = max(resmax, max(dist[e][i].se, dist[e][i].se));
                        break;
                    }
                }
            }

        }
        printf("%d %d\n", (resmin == inf) ? 0 : resmin, resmax);
    }
    return 0;
}