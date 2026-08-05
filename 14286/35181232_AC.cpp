#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct Dinic {
    struct Edge {
        int nxt, cap, ridx;
    };

    int src, snk;
    vector<int> lv, work;
    vector<vector<Edge>> adj;

    Dinic(int n, int src, int snk) : src(src), snk(snk), lv(n + 5), work(n + 5), adj(n + 5) {}

    void addedge(int st, int en, int cap) {
        // adj[st].push_back({ en, cap, sz(adj[en]) });
        // adj[en].push_back({ st, 0, sz(adj[st]) - 1 });

        adj[st].push_back({ en, cap, sz(adj[en]) });
        adj[en].push_back({ st, cap, sz(adj[st]) - 1 });
    }

    bool bfs() {
        fill(all(lv), -1);
        queue<int> que;
        lv[src] = 0; que.push(src);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            for (auto &[nxt, cap, _] : adj[cur]) {
                if (lv[nxt] != -1 || cap == 0) {
                    continue;
                }
                lv[nxt] = lv[cur] + 1;
                que.push(nxt);
            }
        }
        return lv[snk] != -1;
    }

    int dfs(int cur, int flow) {
        if (cur == snk) {
            return flow;
        }
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            auto &[nxt, cap, ridx] = adj[cur][i];
            if (lv[nxt] != lv[cur] + 1 || cap == 0) {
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

    int solve() {
        int ret = 0;
        while (bfs()) {
            fill(all(work), 0);
            for (int flow = dfs(src, inf); flow; flow = dfs(src, inf)) {
                ret += flow;
            }
        }
        return ret;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;
    vector<tuple<int, int, int>> E(m);
    for (auto &[i, j, k] : E) {
        cin >> i >> j >> k;
    }
    int S, T; cin >> S >> T;

    Dinic dinic(n, S, T);
    for (auto [i, j, k] : E) {
        dinic.addedge(i, j, k);
    }

    cout << dinic.solve() << '\n';




    return 0;
}