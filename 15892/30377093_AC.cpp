#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Dinic {
    struct edge {
        int nxt,cap,ridx;
    };

    int S,T;
    vector<int> lv,work;
    vector<vector<edge>> adj;

    Dinic(int S, int T, int n) : S(S), T(T) {
        lv.resize(n+5); work.resize(n+5); adj.resize(n+5);
    }

    void addedge(int st, int en, int cap) {
        adj[st].push_back({en, cap, sz(adj[en])});
        adj[en].push_back({st, cap, sz(adj[st])-1});
    }

    bool bfs() {
        fill(all(lv), -1);
        queue<int> que;
        lv[S] = 0; que.push(S);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            for (auto &[nxt,cap,ridx] : adj[cur]) {
                if (lv[nxt] != -1 || cap == 0) continue;
                lv[nxt] = lv[cur] + 1;
                que.push(nxt);
            }
        }
        return lv[T] != -1;
    }

    int dfs(int cur, int flow) {
        if (cur == T) return flow;
        for (int &i=work[cur]; i<sz(adj[cur]); i++) {
            auto &[nxt,cap,ridx] = adj[cur][i];
            if (lv[nxt] != lv[cur] + 1 || cap == 0) continue;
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
            for (int flow = dfs(S, inf); flow; flow = dfs(S, inf)) {
                ret += flow;
            }
        }
        return ret;
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    Dinic dinic(1,n,n);
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        dinic.addedge(a,b,c);
    }

    cout<<dinic.solve()<<'\n';

    return 0;
}