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
const int S = 0, T = 3002, inf = 1e9;

struct edge {
    int vtx,cap,ridx;
};

vector<edge> adj[3030];
int lv[3030], work[3030];

bool bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    lv[S] = 0; q.push(S);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = nxt.vtx, cap = nxt.cap;
            if (lv[vtx] != -1 || !cap) continue;
            lv[vtx] = lv[cur] + 1;
            q.push(vtx);
        }
    }
    return lv[T] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == T) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int vtx = adj[cur][i].vtx;
        int &cap = adj[cur][i].cap;
        int &rcap = adj[vtx][adj[cur][i].ridx].cap;
        if (!cap || lv[vtx] != lv[cur] + 1) continue;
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
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=n; i++) {
        adj[0].pb({i, 1, zmrl(adj[i])});
        adj[i].pb({0, 0, zmrl(adj[0])-1});
    }
    adj[0].pb({3001, k, zmrl(adj[3001])});
    adj[3001].pb({0, 0, zmrl(adj[0])-1});
    for (int i=n+1; i<=2*n; i++) {
        adj[3001].pb({i, 1, zmrl(adj[i])});
        adj[i].pb({3001, 0, zmrl(adj[3001])-1});
    }
    for (int i=1; i<=n; i++) {
        int cnt; cin>>cnt;
        while (cnt--) {
            int a; cin>>a;
            adj[i].pb({2*n+a, 1, zmrl(adj[2*n+a])});
            adj[2*n+a].pb({i, 0, zmrl(adj[i])-1});
            adj[n+i].pb({2*n+a, 1, zmrl(adj[2*n+a])});
            adj[2*n+a].pb({n+i, 0, zmrl(adj[n+i])-1});
        }
    }
    for (int i=2*n+1; i<=2*n+m; i++) {
        adj[i].pb({T, 1, zmrl(adj[T])});
        adj[T].pb({i, 0, zmrl(adj[i])-1});
    }
    int res = 0;
    while (bfs()) {
        memset(work, 0, sizeof(work));
        while (1) {
            int ret = dfs(S, inf);
            if (!ret) break;
            res += ret;
        }
    }
    cout<<res<<'\n';
    return 0;
}