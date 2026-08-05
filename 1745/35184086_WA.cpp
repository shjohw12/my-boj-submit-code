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
        adj[st].push_back({ en, cap, sz(adj[en]) });
        adj[en].push_back({ st, 0, sz(adj[st]) - 1 });

        // adj[st].push_back({ en, cap, sz(adj[en]) });
        // adj[en].push_back({ st, cap, sz(adj[st]) - 1 });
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


int dist[202][202];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int F, P; cin >> F >> P;

    int mv = 0;

    memset(dist, 0x3f, sizeof(dist));

    vector<pi> t;

    vector<pi> st, en;

    for (int i = 1; i <= F; i++) {
        int a, b; cin >> a >> b;
        if (a < b) {
            en.emplace_back(i, b - a);
        }
        else if (a > b) {
            st.emplace_back(i, a - b);
            mv += a - b;
        }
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


    int res = -1;

    for (int le = 0, ri = 2e11; le <= ri;) {
        int mid = (le + ri) / 2;

        Dinic dinic(F, F + 1, F + 2);

        for (auto [s, cap] : st) {
            dinic.addedge(dinic.src, s, cap);
        }
        for (auto [e, cap] : en) {
            dinic.addedge(e, dinic.snk, cap);
        }

        for (auto [s, _] : st) {
            for (auto [e, __] : en) {
                if (dist[s][e] <= mid) {
                    dinic.addedge(s, e, inf);
                }
            }
        }

        if (dinic.solve() == mv) {
            res = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }
    }



    cout << res << '\n';



    return 0;
}