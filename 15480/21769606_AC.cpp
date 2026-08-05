#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

const int N = 2e5+5;

vector<int> adj[N], tree[N];
int lev[N], par[N][20], cnt;
pii euler[N];

void dfs(int node) {
    int le, ri;
    le=ri=++cnt;
    for (int next : adj[node]) {
        if (lev[next]) continue;
        par[next][0] = node;
        lev[next] = lev[node] + 1;
        dfs(next);
        ri=++cnt;
    }
    euler[node] = {le, ri};
}

int lca(int a, int b) {
    if (lev[a] > lev[b]) swap(a, b);
    int dif = lev[b] - lev[a];
    for (int i=19; i>=0; i--) {
        if (lev[a] <= lev[par[b][i]]) {
            b = par[b][i];
        }
    }
    if (a == b) return a;
    for (int i=19; i>=0; i--) {
        if (par[a][i] != par[b][i]) {
            a = par[a][i];
            b = par[b][i];
        }
    }
    return par[a][0];
}

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<n; i++) {
        int a,b; scanf("%d%d", &a,&b);
        adj[a].pb(b); adj[b].pb(a);
    }
    lev[1] = 1;
    dfs(1);
    for (int j=0; j<19; j++) {
        for (int i=1; i<=n; i++) {
            par[i][j+1] = par[par[i][j]][j];
        }
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int root,a,b; scanf("%d%d%d", &root,&a,&b);
        int cnt = 0;
        if (euler[root].fi < euler[a].fi && euler[a].se < euler[root].se) cnt++;
        if (euler[root].fi < euler[b].fi && euler[b].se < euler[root].se) cnt++;
        if (cnt == 1) {
            printf("%d\n", root);
            continue;
        }
        if (cnt == 2) {
            printf("%d\n", lca(a, b));
            continue;
        }
        int l = lca(a, b);
        a = lca(a, root); b = lca(b, root);
        if (a == b) printf("%d\n", l);
        else printf("%d\n", lev[a] > lev[b] ? a : b);
    }
    return 0;
}