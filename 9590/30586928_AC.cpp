#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct MCMF {
    struct edge {
        int nxt,cap,cost,ridx;
    };

    int S,T;
    vector<int> dist,work;
    vector<bool> vis;
    vector<vector<edge>> adj;

    MCMF(int S, int T, int n) : S(S), T(T) {
        dist.resize(n+5); work.resize(n+5); vis.resize(n+5); adj.resize(n+5);
    }

    void addedge(int st, int en, int cap, int cost) {
        adj[st].push_back({en, cap, cost, sz(adj[en])});
        adj[en].push_back({st, 0, -cost, sz(adj[st])-1});
    }

    bool spfa() {
        fill(all(dist), inf);
        fill(all(vis), 0);
        queue<int> que;
        dist[S] = 0; que.push(S);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            vis[cur] = 0;
            for (auto &[nxt,cap,cost,ridx] : adj[cur]) {
                if (cap > 0 && dist[nxt] > dist[cur] + cost) {
                    dist[nxt] = dist[cur] + cost;
                    if (!vis[nxt]) {
                        que.push(nxt);
                        vis[nxt] = 1;
                    }
                }
            }
        }
        return dist[T] != inf;
    }

    int dfs(int cur, int flow) {
        if (cur == T) return flow;
        vis[cur] = 1;
        for (int &i=work[cur]; i<sz(adj[cur]); i++) {
            auto &[nxt,cap,cost,ridx] = adj[cur][i];
            if (vis[nxt] || cap == 0 || dist[nxt] != dist[cur] + cost) continue;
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

    int solve(int need) {
        pi ret = pi(0,0);
        while (spfa()) {
            fill(all(work), 0);
            for (int flow = dfs(S, inf); flow; flow = dfs(S, inf)) {
                ret.first += flow;
                ret.second += flow * dist[T];
                if (ret.second <= -need) break;
            }
            if (ret.second <= -need) break;
        }
        if (ret.second < -need) {
            ret.first -= (ret.second + need) / dist[T];
        }
        return ret.first;
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cout<<"Case "<<tc<<": ";

        int n,cap; cin>>n>>cap;

        vector<pi> course(n);

        MCMF mcmf(2*n+2, 2*n+3, 2*n+5);

        int need = 0;

        for (int i=0; i<n; i++) {
            cin>>course[i].first>>course[i].second;
            int k; cin>>k;
            k = (k + cap-1) / cap;
            need += k;
            mcmf.addedge(i<<1, i<<1|1, k, -1);
            mcmf.addedge(mcmf.S, i<<1, inf, 0);
            mcmf.addedge(i<<1|1, mcmf.T, inf, 0);
        }

        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                int a; cin>>a;
                if (i == j) continue;
                if (course[i].second + a < course[j].first) {
                    mcmf.addedge(i<<1|1, j<<1, inf, 0);
                }
            }
        }

        cout<<mcmf.solve(need)<<'\n';
    }

    return 0;
}