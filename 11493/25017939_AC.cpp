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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int S = 0;

struct edge {
    int vtx,cap,cost,ridx;
};

int n,T;
int cost[505];
bool visited[505];
vector<edge> adj[505];

bool spfa() {
    memset(cost, 0x3f, sizeof(int)*(n+5));
    memset(visited, 0, sizeof(bool)*(n+5));
    queue<int> q;
    cost[S] = 0;
    q.push(S);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        visited[cur] = false;
        for (auto &nxt : adj[cur]) {
            if (nxt.cap && cost[nxt.vtx] > cost[cur]+nxt.cost) {
                cost[nxt.vtx] = cost[cur]+nxt.cost;
                if (!visited[nxt.vtx]) {
                    q.push(nxt.vtx);
                    visited[nxt.vtx] = true;
                }
            }
        }
    }
    return cost[T] != inf;
}

int dfs(int cur, int flow) {
    if (cur == T) return flow;
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        int vtx = nxt.vtx;
        int c = nxt.cost;
        int &cap = nxt.cap;
        int &rcap = adj[vtx][nxt.ridx].cap;
        if (visited[vtx] || !cap || cost[vtx] != cost[cur]+c) continue;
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
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    int dist[505][505];
    int state[505];
    for (int tc=1; tc<=TC; tc++) {
        int m; cin>>n>>m;
        T=n+1;
        for (int i=1; i<=n; i++) {
            adj[i].clear();
            memset(dist[i], 0x3f, sizeof(int)*(n+5));
        }
        adj[S].clear(); adj[T].clear();
        while (m--) {
            int a,b; cin>>a>>b;
            dist[a][b] = dist[b][a] = 1;
        }
        for (int k=1; k<=n; k++) {
            for (int i=1; i<=n; i++) {
                for (int j=1; j<=n; j++) {
                    if (dist[i][k]+dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k]+dist[k][j];
                    }
                }
            }
        }
        for (int i=1; i<=n; i++) cin>>state[i];
        for (int i=1; i<=n; i++) {
            int a; cin>>a;
            state[i] += a<<1;
        }
        for (int i=1; i<=n; i++) {
            if (state[i] == 1) {
                adj[S].pb({i, 1, 0, zmrl(adj[i])});
                adj[i].pb({S, 0, 0, zmrl(adj[S])-1});
            }
            else if (state[i] == 2) {
                adj[i].pb({T, 1, 0, zmrl(adj[T])});
                adj[T].pb({i, 0, 0, zmrl(adj[i])-1});
            }
        }
        for (int i=1; i<=n; i++) {
            if (state[i] != 1) continue;
            for (int j=1; j<=n; j++) {
                if (state[j] == 2) {
                    adj[i].pb({j, 1, dist[i][j], zmrl(adj[j])});
                    adj[j].pb({i, 0, -dist[i][j], zmrl(adj[i])-1});
                }
            }
        }
        int res = 0;
        while (spfa()) {
            while (1) {
                int ret = dfs(S, inf);
                if (!ret) break;
                res += ret*cost[T];
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}