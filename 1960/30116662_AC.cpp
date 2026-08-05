#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct Maxflow {
    struct edge {
        int nxt,flow,cap,ridx;
    };

    int S,T;
    vector<int> par;
    vector<edge*> path;
    vector<vector<edge>> adj;

    Maxflow(int S, int T, int n) : S(S), T(T) {
        par.resize(n+5); path.resize(n+5);
        adj.resize(n+5);
    }

    void addedge(int st, int en, int cap) {
        adj[st].push_back({en, 0, cap, sz(adj[en])});
        adj[en].push_back({st, 0, 0, sz(adj[st])-1});
    }

    int solve() {
        int ret = 0;

        while (1) {
            fill(all(par), -1);

            queue<int> que;
            que.push(S);
            par[S] = 0;

            while (sz(que)) {
                int cur = que.front(); que.pop();
                for (int i=0; i<sz(adj[cur]); i++) {
                    auto &[nxt,flow,cap,ridx] = adj[cur][i];
                    if (par[nxt] == -1 && cap > flow) {
                        que.push(nxt);
                        par[nxt] = cur;
                        path[nxt] = &adj[cur][i];
                    }
                }
            }

            if (par[T] == -1) break;

            int flow = inf;
            for (int i=T; i!=S; i=par[i]) {
                flow = min(flow, path[i]->cap - path[i]->flow);
            }
            for (int i=T; i!=S; i=par[i]) {
                path[i]->flow += flow;
                adj[i][path[i]->ridx].flow -= flow;
            }
            ret += flow;
        }

        return ret;
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> r(n), c(n);
    for (int i=0; i<n; i++) cin>>r[i];
    for (int i=0; i<n; i++) cin>>c[i];

    int sum = accumulate(all(r), 0LL);

    if (sum != accumulate(all(c), 0LL)) {
        cout<<-1<<'\n';
        return 0;
    }

    Maxflow maxflow(0, 2*n+1, 2*n+5);

    for (int i=1; i<=n; i++) {
        maxflow.addedge(0, i, r[i-1]);
        maxflow.addedge(n+i, 2*n+1, c[i-1]);
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            maxflow.addedge(i, n+j, 1);
        }
    }

    if (maxflow.solve() != sum) {
        cout<<-1<<'\n';
        return 0;
    }

    cout<<1<<'\n';
    vector<vector<int>> res(n+5, vector<int>(n+5));
    for (int i=1; i<=n; i++) {
        for (auto [nxt,flow,cap,ridx] : maxflow.adj[i]) {
            if (nxt > n) {
                res[i][nxt-n] = flow;
            }
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cout<<res[i][j];
        cout<<'\n';
    }

    return 0;
}