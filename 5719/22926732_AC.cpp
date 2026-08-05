#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, int>;
const int inf = 1e9;

int st,dst,dist[505];
vector<pii> adj[505];
bool visited[505];

void dfs(int cur, int d) {
    if (cur == dst) return;
    for (auto &next : adj[cur]) {
        if (d + next.se + dist[next.fi] == dist[st]) {
            next.se = inf;
            if (!visited[next.fi]) {
                visited[next.fi] = true;
                dfs(next.fi, dist[st]-dist[next.fi]);
            }
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n,m; cin>>n>>m;
        if (!n) break;
        for (int i=0; i<n; i++) {
            dist[i] = inf;
            adj[i].clear();
            visited[i] = false;
        }
        cin>>st>>dst;
        vector<pii> rev[505];
        for (int i=1; i<=m; i++) {
            int a,b,c; cin>>a>>b>>c;
            adj[a].pb({b,c});
            rev[b].pb({a,c});
        }
        vector<bool> inq(n+5, false);
        queue<int> q;
        dist[dst] = 0;
        q.push(dst);
        while (zmrl(q)) {
            int cur = q.front(); q.pop();
            inq[cur] = false;
            for (auto &next : rev[cur]) {
                if (dist[next.fi] > dist[cur] + next.se) {
                    dist[next.fi] = dist[cur] + next.se;
                    if (!inq[next.fi]) {
                        q.push(next.fi);
                        inq[next.fi] = true;
                    }
                }
            }
        }
        dfs(st, 0);
        for (int i=0; i<n; i++) dist[i] = inf;
        dist[st] = 0;
        q.push(st);
        while (zmrl(q)) {
            int cur = q.front(); q.pop();
            inq[cur] = false;
            for (auto &next : adj[cur]) {
                if (dist[next.fi] > dist[cur] + next.se) {
                    dist[next.fi] = dist[cur] + next.se;
                    if (!inq[next.fi]) {
                        q.push(next.fi);
                        inq[next.fi] = true;
                    }
                }
            }
        }
        cout << (dist[dst] >= inf ? -1 : dist[dst]) << '\n';
    }
    return 0;
}