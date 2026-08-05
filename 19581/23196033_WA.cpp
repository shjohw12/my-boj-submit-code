#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<pii> adj[100100];
int maxd, maxv;

void dfs(int cur, int par, int dist, int ex) {
    if (dist > maxd) {
        maxd = dist;
        maxv = cur;
    }
    for (auto &nxt : adj[cur]) {
        if (nxt.fi == par || nxt.fi == ex) continue;
        dfs(nxt.fi, cur, dist+nxt.se, ex);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb({b,c});
        adj[b].pb({a,c});
    }
    dfs(1, 0, 0, 0);
    int a = maxv;
    maxd = 0;
    dfs(maxv, 0, 0, 0);
    int b = maxv;
    maxd = 0;
    if (a==1) dfs(2, 0, 0, a);
    else dfs(1, 0, 0, a);
    maxd = 0;
    dfs(maxv, 0, 0, a);
    int res = maxd;
    maxd = 0;
    if (b==1) dfs(2, 0, 0, b);
    else dfs(1, 0, 0, b);
    maxd = 0;
    dfs(maxv, 0, 0, b);
    res = max(res, maxd);
    cout << maxd << '\n';
    return 0;
}