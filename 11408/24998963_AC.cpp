#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int S = 0, T = 801;

struct edge {
    int vtx,cap,cost,ridx;
};

int dist[805], work[805];
bool inq[805];
vector<edge> adj[805];

bool bfs() {
    memset(dist, 0x3f, sizeof(dist));
    memset(inq, 0, sizeof(inq));
    queue<int> q;
    dist[S] = 0;
    q.push(S);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        inq[cur] = false;
        for (auto &nxt : adj[cur]) {
            if (nxt.cap > 0 && dist[nxt.vtx] > dist[cur]+nxt.cost) {
                dist[nxt.vtx] = dist[cur]+nxt.cost;
                if (!inq[nxt.vtx]) {
                    q.push(nxt.vtx);
                    inq[nxt.vtx] = true;
                }
            }
        }
    }
    return dist[T] != 0x3f3f3f3f;
}

int dfs(int cur, int curflow) {
    if (cur == T) return curflow;
    inq[cur] = true;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int vtx = adj[cur][i].vtx;
        int cost = adj[cur][i].cost;
        int &cap = adj[cur][i].cap;
        int &rcap = adj[vtx][adj[cur][i].ridx].cap;
        if (inq[vtx] || !cap || dist[vtx] != dist[cur] + cost) continue;
        int ret = dfs(vtx, min(curflow, cap));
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
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        adj[S].pb({i, 1, 0, zmrl(adj[i])});
        adj[i].pb({S, 0, 0, zmrl(adj[S])-1});
    }
    for (int i=n+1; i<=n+m; i++) {
        adj[i].pb({T, 1, 0, zmrl(adj[T])});
        adj[T].pb({i, 0, 0, zmrl(adj[i])-1});
    }
    for (int i=1; i<=n; i++) {
        int k; cin>>k;
        while (k--) {
            int a,b; cin>>a>>b;
            a+=n;
            adj[i].pb({a, 1, b, zmrl(adj[a])});
            adj[a].pb({i, 0, -b, zmrl(adj[i])-1});
        }
    }
    int res1 = 0, res2 = 0;
    while (bfs()) {
        memset(work, 0, sizeof(work));
        memset(inq, 0, sizeof(inq));
        while (1) {
            int ret = dfs(S, 1<<30);
            if (!ret) break;
            res1 += ret;
            res2 += ret*dist[T];
        }
    }
    cout<<res1<<'\n'<<res2<<'\n';
    return 0;
}