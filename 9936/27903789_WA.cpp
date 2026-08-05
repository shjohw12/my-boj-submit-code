#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int S = 3002, T = 3003;

struct edge {
    int vtx,cap,cost,ridx;
};

int A[1010][3];

int dist[3030];
vector<edge> adj[3030];
vector<bool> visited(3030);

bool spfa() {
    memset(dist, 0x3f, sizeof(int)*3005);
    fill(visited.begin(), visited.begin()+3005, 0);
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

void addedge(int st, int en, int cap, int cost) {
    adj[st].pb({en, cap, -cost, sz(adj[en])});
    adj[en].pb({st, 0, cost, sz(adj[st])-1});
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;
    for (int i=0; i<n; i++) {
        for (int j=0; j<3; j++) cin>>A[i][j];
    }


    auto idx2xy = [&](int idx) {
        return pi(idx/3, idx%3);
    };

    auto xy2idx = [&](int x, int y) {
        return x*3 + y;
    };

    for (int i=0; i<3*n; i+=2) {
        auto [x,y] = idx2xy(i);
        addedge(S, i, 1, 0);
        if (y != 0) {
            addedge(i, xy2idx(x, y-1), 1, A[x][y] + A[x][y-1]);
        }
        if (y != 2) {
            addedge(i, xy2idx(x, y+1), 1, A[x][y] + A[x][y+1]);
        }
        if (x != n-1) {
            addedge(i, xy2idx(x+1, y), 1, A[x][y] + A[x+1][y]);
        }
    }
    for (int i=1; i<3*n; i+=2) {
        addedge(i, T, 1, 0);
    }

    int flow = 0;
    int cost = 0;
    while (spfa()) {
        while (flow < k) {
            int ret = dfs(S, k-flow);
            if (!ret) break;
            flow += ret;
            cost += ret*dist[T];
        }
        if (flow == k) break;
    }
    cout<<-cost<<'\n';
    return 0;
}