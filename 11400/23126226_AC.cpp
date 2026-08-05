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
vector<pii> brg;

void dfs(int cur, int par) {
    low[cur] = pre[cur] = ++pre_cnt;
    for (auto &nxt : adj[cur]) {
        if (nxt == par) continue;
        // tree edge
        if (!pre[nxt]) {
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);
            // bridge
            if (pre[cur] < low[nxt]) {
                brg.pb({min(cur, nxt), max(cur, nxt)});
            }
        }
        // back edge
        else {
            low[cur] = min(low[cur], pre[nxt]);
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    dfs(1, -1);
    sort(ahen(brg));
    cout << zmrl(brg) << '\n';
    for (auto &cur : brg) {
        cout << cur.fi << ' ' << cur.se << '\n';
    }
    return 0;
}