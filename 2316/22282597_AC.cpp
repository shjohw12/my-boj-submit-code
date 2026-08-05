#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

int n, level[808], work[808], cap[808][808], flow[808][808];
vector<int> adj[808];

bool bfs() {
    memset(level, 0, sizeof(int)*(n*2+5));
    queue<int> q;
    level[1] = 1;
    q.push(1);
    while (q.size()) {
        int cur = q.front(); q.pop();
        for (auto &next : adj[cur]) {
            if (!level[next] && cap[cur][next] - flow[cur][next] > 0) {
                level[next] = level[cur] + 1;
                q.push(next);
            }
        }
    }
    return level[2];
}

int dfs(int cur, int curflow) {
    if (cur == 2) return curflow;
    for (int &i=work[cur]; i<adj[cur].size(); i++) {
        int next = adj[cur][i];
        if (level[next] == level[cur] + 1 && cap[cur][next] - flow[cur][next] > 0) {
            int ret = dfs(next, min(curflow, cap[cur][next] - flow[cur][next]));
            if (ret > 0) {
                flow[cur][next] += ret;
                flow[next][cur] -= ret;
                return ret;
            }
        }
    }
    return 0;
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int cnt; cin>>n>>cnt;
    for (int i=3; i<=n; i++) {
        cap[i*2][i*2+1] = 1;
        adj[i*2].pb(i*2+1);
        adj[i*2+1].pb(i*2);
    }
    while (cnt--) {
        int a,b; cin>>a>>b;
        if (a > b) swap(a, b);
        if (a == 1 || a == 2) {
            cap[b*2+1][a] = cap[a][b*2] = 1;
            adj[a].pb(b*2); adj[b*2+1].pb(a);
            continue;
        }
        cap[b*2+1][a*2] = cap[a*2+1][b*2] = 1;
        adj[b*2+1].pb(a*2); adj[a*2+1].pb(b*2);
        adj[a*2].pb(b*2+1); adj[b*2].pb(a*2+1);
    }
    int res = 0;
    while (bfs()) {
        memset(work, 0, sizeof(int)*(n*2+5));
        while (1) {
            int curflow = dfs(1, inf);
            if (curflow == 0) break;
            res += curflow;
        }
    }
    cout << res << '\n';
    return 0;
}