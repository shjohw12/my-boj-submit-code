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
int maxvtx, maxd;

void dfs(int cur, int d, int par) {
    if (d > maxd) {
        maxd = d;
        maxvtx = cur;
    }
    for (auto &next : adj[cur]) {
        if (next.fi == par) continue;
        dfs(next.fi, d+next.se, cur);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        while (1) {
            int b; cin>>b;
            if (b < 0) break;
            int c; cin>>c;
            adj[a].pb({b, c});
            adj[b].pb({a, c});
        }
    }
    dfs(1, 0, 0);
    maxd = 0;
    dfs(maxvtx, 0, 0);
    cout << maxd << '\n';
    return 0;
}