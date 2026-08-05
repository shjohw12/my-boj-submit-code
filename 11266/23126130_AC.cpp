#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
int low[100100], pre[100100];
int pre_cnt;
vector<pii> edge;
vector<int> spr;

void dfs(int cur, int par) {
    int chd = 0;
    bool flag = false;
    low[cur] = pre[cur] = ++pre_cnt;
    for (auto &nxt : adj[cur]) {
        if (nxt == par) continue;
        edge.push_back({cur, nxt});
        // tree edge
        if (!pre[nxt]) {
            chd++;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);
            // bcc
            if (pre[cur] <= low[nxt]) {
                flag = true;
            }
        }
        // back edge
        else {
            low[cur] = min(low[cur], pre[nxt]);
        }
    }
    // spr vtx
    if (par < 0 && chd >= 2) spr.pb(cur);
    else if (par > 0 && flag) spr.pb(cur);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    for (int i=1; i<=n; i++) {
        if (!pre[i]) dfs(i, -1);
    }
    sort(ahen(spr));
    cout << zmrl(spr) << '\n';
    for (auto &cur : spr) {
        cout << cur << ' ';
    }
    cout << '\n';
    return 0;
}