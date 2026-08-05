#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct edge {
    int vtx,cap,cost,ridx;
};

int dist[1010];
bool visited[1010];
vector<edge> adj[1010];
int S=1,T;

void addedge(int s, int e, int cap, int cost) {
    adj[s].pb({e, cap, cost, sz(adj[e])});
    adj[e].pb({s, 0, -cost, sz(adj[s])-1});
}

bool spfa() {
    memset(dist, 0x3f, sizeof dist);
    memset(visited, 0, sizeof visited);
    queue<int> q;
    dist[S] = 0;
    q.push(S);
    while (sz(q)) {
        int cur = q.front(); q.pop();
        visited[cur] = 0;
        for (auto &[vtx,cap,cost,ridx] : adj[cur]) {
            if (cap && dist[vtx] > dist[cur]+cost) {
                dist[vtx] = dist[cur]+cost;
                if (!visited[vtx]) {
                    q.push(vtx);
                    visited[vtx] = 1;
                }
            }
        }
    }
    return dist[T] != inf;
}

int dfs(int cur, int flow) {
    if (cur == T) return flow;
    visited[cur] = 1;
    for (auto &[vtx,cap,cost,ridx] : adj[cur]) {
        if (visited[vtx] || !cap || dist[vtx] != dist[cur]+cost) continue;
        int &rcap = adj[vtx][ridx].cap;
        int ret = dfs(vtx, min(flow, cap));
        if (ret) {
            cap -= ret;
            rcap += ret;
            return ret;
        }
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b,cost; cin>>a>>b>>cost;
        addedge(a,b,1,cost);
        addedge(b,a,1,cost);
    }
    T=n;
    spfa();
    dfs(1,1);
    int res = dist[T];
    spfa();
    dfs(1,1);
    cout<<res+dist[T]<<'\n';
    return 0;
}