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
const int inf = 1e9, S = 0;

struct edge {
    int vtx, cap, ridx;
};

int T;
vector<edge> adj[101010];
int lv[101010], work[101010];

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
    int m,n; cin>>m>>n;
    T = n*m+n+1;
    for (int i=1; i<=m; i++) {
        int a; cin>>a;
        adj[0].pb({ i*n+1, a, zmrl(adj[i*n+1]) });
        adj[i*n+1].pb({ 0, 0, zmrl(adj[0])-1 });
    }
    for (int it=1; it<=n; it++) {
        int k; cin>>k;
        if (it<n) {
            for (int i=1; i<=m; i++) {
                adj[i*n+it].pb({ i*n+it+1, inf, zmrl(adj[i*n+it+1]) });
                adj[i*n+it+1].pb({ i*n+it, 0, zmrl(adj[i*n+it])-1 });
            }
        }
        vector<int> v(k);
        for (int i=0; i<k; i++) cin>>v[i];
        for (int i=0; i<k; i++) {
            int st = n*v[i]+it;
            adj[st].pb({ it, inf, zmrl(adj[it]) });
            adj[it].pb({ st, 0, zmrl(adj[st])-1 });
            for (int j=0; it<n&&j<k; j++) {
                if (i==j) continue;
                int en = n*v[j]+it+1;
                adj[st].pb({ en, inf, zmrl(adj[en]) });
                adj[en].pb({ st, 0, zmrl(adj[st])-1 });
            }
        }
        int a; cin>>a;
        adj[it].pb({ T, a, zmrl(adj[T]) });
        adj[T].pb({ it, 0, zmrl(adj[it])-1 });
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