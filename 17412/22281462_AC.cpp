#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

int n, level[405], work[405], cap[405][405], flow[405][405];
vector<int> adj[405];

bool bfs() {
    memset(level, 0, sizeof(int)*(n+1));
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
    while (cnt--) {
        int a,b; cin>>a>>b;
        cap[a][b] = 1;
        adj[a].pb(b); adj[b].pb(a);
    }
    int res = 0;
    while (bfs()) {
        memset(work, 0, sizeof(int)*(n+1));
        while (1) {
            int curflow = dfs(1, inf);
            if (curflow == 0) break;
            res += curflow;
        }
    }
    cout << res << '\n';
    return 0;
}