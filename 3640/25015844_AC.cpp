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
const int S = 3, inf = 0x3f3f3f3f3f3f3f3f;

struct edge {
    int vtx,cap,cost,ridx;
};

int T;
int dist[2020];
bool visited[2020];
vector<edge> adj[2020];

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
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n,m; cin>>n>>m;
        if (cin.eof()) break;
        for (int i=2; i<=(n<<1|1); i++) adj[i].clear();
        T=n<<1;
        for (int i=2; i<n; i++) {
            adj[i<<1].pb({i<<1|1, 1, 0, zmrl(adj[i<<1|1])});
            adj[i<<1|1].pb({i<<1, 0, 0, zmrl(adj[i<<1])-1});
        }
        while (m--) {
            int a,b,c; cin>>a>>b>>c;
            if (b==1 || a==n) continue;
            adj[a<<1|1].pb({b<<1, 1, c, zmrl(adj[b<<1])});
            adj[b<<1].pb({a<<1|1, 0, -c, zmrl(adj[a<<1|1])});
        }
        int cnt = 0;
        int res = 0;
        while (spfa()) {
            while (1) {
                int ret = dfs(S, 2-cnt);
                if (!ret) break;
                cnt += ret;
                res += ret*dist[T]; // cost
                if (cnt == 2) break;
            }
            if (cnt == 2) break;
        }
        cout<<res<<'\n';
    }
    return 0;
}