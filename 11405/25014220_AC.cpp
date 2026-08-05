#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int S = 0, T = 201, inf = 0x3f3f3f3f3f3f3f3f;

struct edge {
    int vtx,cap,cost,ridx;
};

int dist[205];
bool visited[205];
vector<edge> adj[205];

bool spfa() {
    memset(dist, 0x3f, sizeof(dist));
    memset(visited, 0, sizeof(visited));
    queue<int> q;
    dist[S] = 0;
    q.push(S);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        visited[cur] = false;
        for (auto &nxt : adj[cur]) {
            if (nxt.cap && dist[nxt.vtx] > dist[cur]+nxt.cost) {
                dist[nxt.vtx] = dist[cur]+nxt.cost;
                if (!visited[nxt.vtx]) {
                    q.push(nxt.vtx);
                    visited[nxt.vtx] = true;
                }
            }
        }
    }
    return dist[T] != inf;
}

int dfs(int cur, int flow) {
    if (cur == T) return flow;
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        int vtx = nxt.vtx;
        int cost = nxt.cost;
        int &cap = nxt.cap;
        int &rcap = adj[vtx][nxt.ridx].cap;
        if (visited[vtx] || !cap || dist[vtx] != dist[cur]+cost) continue;
        int ret = dfs(vtx, min(flow, cap));
        if (ret > 0) {
            cap -= ret;
            rcap += ret;
            return ret;
        }
    }
    return 0;
}

signed main() {
    // ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;

    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        adj[S].pb({i, a, 0, zmrl(adj[i])});
        adj[i].pb({S, 0, 0, zmrl(adj[S])-1});
    }
    for (int i=n+1; i<=n+m; i++) {
        int a; cin>>a;
        adj[i].pb({T, a, 0, zmrl(adj[T])});
        adj[T].pb({i, 0, 0, zmrl(adj[i])-1});
    }
    for (int i=n+1; i<=n+m; i++) {
        for (int j=1; j<=n; j++) {
            int a; cin>>a;
            adj[j].pb({i, inf, a, zmrl(adj[i])});
            adj[i].pb({j, 0, -a, zmrl(adj[j])-1});
        }
    }
    int res = 0;
    while (spfa()) {
        while (1) {
            int ret = dfs(S, inf);
            if (!ret) break;
            res += ret*dist[T];
        }
    }
    cout<<res<<'\n';
    return 0;
}