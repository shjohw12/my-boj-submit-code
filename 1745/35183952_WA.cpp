#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct MCMF {
    struct Edge {
        int nxt, cap, cost, ridx;
    };

    int src, snk;
    vector<int> dist, work;
    vector<bool> vis;
    vector<vector<Edge>> adj;

    MCMF(int n, int src, int snk) : src(src), snk(snk), dist(n + 5), work(n + 5), vis(n + 5), adj(n + 5) {}

    void addedge(int st, int en, int cap, int cost) {
        adj[st].push_back({ en, cap, cost, sz(adj[en]) });
        adj[en].push_back({ st, 0, -cost, sz(adj[st]) - 1 });
    }

    bool spfa() {
        fill(all(dist), inf);
        fill(all(vis), false);
        queue<int> que;
        dist[src] = 0; que.push(src);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            vis[cur] = false;
            for (auto &[nxt, cap, cost, _] : adj[cur]) {
                if (cap > 0 && dist[nxt] > dist[cur] + cost) {
                    dist[nxt] = dist[cur] + cost;
                    if (vis[nxt] == false) {
                        que.push(nxt);
                        vis[nxt] = true;
                    }
                }
            }
        }
        return dist[snk] != inf;
    }

    int dfs(int cur, int flow) {
        if (cur == snk) {
            return flow;
        }
        vis[cur] = true;
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            auto &[nxt, cap, cost, ridx] = adj[cur][i];
            if (vis[nxt] || cap == 0 || dist[nxt] != dist[cur] + cost) {
                continue;
            }
            int &rcap = adj[nxt][ridx].cap;
            int ret = dfs(nxt, min(flow, cap));
            if (ret) {
                cap -= ret;
                rcap += ret;
                return ret;
            }
        }
        return 0;
    }

    int solve(int mv) {
        int ret = 0;
        while (spfa()) {
            fill(all(work), 0);
            for (int flow = dfs(src, inf); flow; flow = dfs(src, inf)) {
                ret = max(ret, dist[snk]);
                if (flow >= mv) {
                    mv = 0;
                    break;
                }
                else {
                    mv -= flow;
                }
            }
        }
        if (mv > 0) {
            ret = -1;
        }
        return ret;
    }
};


int dist[202][202];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int F, P; cin >> F >> P;

    MCMF mcmf(2 * F, 2 * F + 1, 2 * F + 2);

    int mv = 0;

    memset(dist, 0x3f, sizeof(dist));

    for (int i = 1; i <= F; i++) {
        int a, b; cin >> a >> b;
        if (a < b) {
            mcmf.addedge(F + i, mcmf.snk, b - a, 0);
        }
        else if (a > b) {
            mcmf.addedge(mcmf.src, i, a - b, 0);
            mv += a - b;
        }
        dist[i][i] = 0;
    }

    while (P--) {
        int a, b, c; cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b], c);
        dist[b][a] = dist[a][b];
    }


    for (int k = 1; k <= F; k++) {
        for (int i = 1; i <= F; i++) {
            for (int j = 1; j <= F; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    for (int i = 1; i <= F; i++) {
        for (int j = 1; j <= F; j++) {
            if (i == j) {
                continue;
            }
            if (dist[i][j] != inf) {
                mcmf.addedge(i, F + j, inf, dist[i][j]);
            }
        }
    }


    cout << mcmf.solve(mv) << '\n';






    return 0;
}