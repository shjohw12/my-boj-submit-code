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

struct edge {
    int vtx, cap, ridx;
};

int n;
vector<edge> adj[303];
int lv[303], work[303];

bool bfs() {
    memset(lv, -1, sizeof(int)*(n+3));
    queue<int> q;
    q.push(1); lv[1] = 0;
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (lv[nxt.vtx] != -1 || !nxt.cap) continue;
            lv[nxt.vtx] = lv[cur]+1;
            q.push(nxt.vtx);
        }
    }
    return lv[n] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == n) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int vtx = adj[cur][i].vtx;
        int &cap = adj[cur][i].cap;
        int &rcap = adj[vtx][adj[cur][i].ridx].cap;
        if (!cap || lv[vtx] != lv[cur]+1) continue;
        int ret = dfs(vtx, min(curflow, cap));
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
    int TC; cin>>TC;
    pii eidx[5050];
    for (int tc=1; tc<=TC; tc++) {
        int m; cin>>n>>m;
        for (int i=1; i<=n; i++) {
            adj[i].clear();
        }
        for (int i=1; i<=m; i++) {
            int a,b,c; cin>>a>>b>>c;
            eidx[i] = mp(a, zmrl(adj[a]));
            adj[a].pb({b, c, zmrl(adj[b])});
            adj[b].pb({a, 0, zmrl(adj[a])-1});
        }
        while (bfs()) {
            memset(work, 0, sizeof(int)*(n+3));
            while (1) {
                int ret = dfs(1, 20000);
                if (!ret) break;
            }
        }
        vector<vector<bool> > reach(n+3, vector<bool>(n+3, false));
        for (int i=1; i<=n; i++) {
            for (auto &e : adj[i]) {
                if (e.cap > 0) reach[i][e.vtx] = true;
            }
        }
        for (int k=1; k<=n; k++) {
            for (int i=1; i<=n; i++) {
                for (int j=1; j<=n; j++) {
                    if (reach[i][k] && reach[k][j]) reach[i][j] = true;
                }
            }
        }
        int res = 0;
        for (int i=1; i<=m; i++) {
            if (adj[eidx[i].fi][eidx[i].se].cap) continue;
            int vtx = adj[eidx[i].fi][eidx[i].se].vtx;
            if (!reach[eidx[i].fi][vtx]) res++;
        }
        cout<<res<<'\n';
    }
    return 0;
}