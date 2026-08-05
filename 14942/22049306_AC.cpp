#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int A[100100], lv[100100], par[100100][21], dist[100100][21];
vector <pii> adj[100100];

void dfs(int cur) {
    for (const auto &next : adj[cur]) {
        if (lv[next.fi]) continue;
        lv[next.fi] = lv[cur] + 1;
        par[next.fi][0] = cur;
        dist[next.fi][0] = next.se;
        dfs(next.fi);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<n; i++) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb({b, c}); adj[b].pb({a, c});
    }
    lv[1] = 1;
    dfs(1);
    for (int i=1; i<=20; i++) {
        for (int j=1; j<=n; j++) {
            par[j][i] = par[par[j][i-1]][i-1];
            dist[j][i] = dist[j][i-1] + dist[par[j][i-1]][i-1];
        }
    }
    for (int i=1; i<=n; i++) {
        int cur = i, energy = A[i];
        for (int j=20; j>=0; j--) {
            if (energy >= dist[cur][j]) {
                energy -= dist[cur][j];
                cur = par[cur][j];
            }
            if (cur == 0 || cur == 1) break;
        }
        cout<<(!cur ? 1 : cur)<<'\n';
    }
    return 0;
}