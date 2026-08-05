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
const int N = 2020;

struct edge {
    int vtx,cap,cost,ridx;
};

int dist[N];
bool visited[N];
vector<edge> adj[N];
int S,T;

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
    for (int i=1; i<=n; i++) addedge(i<<1, i<<1|1, inf, 0);
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        addedge(a<<1|1, b<<1, 1, c);
        addedge(b<<1|1, a<<1, 1, c);
    }
    S=1<<1;
    T=n<<1|1;
    spfa();
    dfs(S,1);
    int res = dist[T];
    spfa();
    dfs(S,1);
    cout<<res+dist[T]<<'\n';
    return 0;
}