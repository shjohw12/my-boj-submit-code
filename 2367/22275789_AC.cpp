#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

int dest, level[305], work[305], cap[305][305], flow[305][305];
vector<int> adj[305];

bool bfs() {
    memset(level, 0, sizeof(int)*(dest+1));
    queue<int> q;
    level[0] = 1;
    q.push(0);
    while (q.size()) {
        int cur = q.front(); q.pop();
        for (auto &next : adj[cur]) {
            if (!level[next] && cap[cur][next] - flow[cur][next] > 0) {
                level[next] = level[cur] + 1;
                q.push(next);
            }
        }
    }
    return level[dest];
}

int dfs(int cur, int curflow) {
    if (cur == dest) return curflow;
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
    int n,k,d; cin>>n>>k>>d;
    dest = n+d+1;
    for (int i=1; i<=n; i++) {
        cap[0][i] = k;
        adj[0].pb(i);
        adj[i].pb(0);
    }
    for (int i=n+1; i<=n+d; i++) {
        int a; cin>>a;
        cap[i][dest] = a;
        adj[i].pb(dest);
        adj[dest].pb(i);
    }
    for (int i=1; i<=n; i++) {
        int cnt; cin>>cnt;
        while (cnt--) {
            int a; cin>>a;
            cap[i][n+a] = 1;
            adj[i].pb(n+a);
            adj[n+a].pb(i);
        }
    }
    int res = 0;
    while (bfs()) {
        memset(work, 0, sizeof(int)*(dest+1));
        while (1) {
            int curflow = dfs(0, inf);
            if (curflow == 0) break;
            res += curflow;
        }
    }
    cout << res << '\n';
    return 0;
}