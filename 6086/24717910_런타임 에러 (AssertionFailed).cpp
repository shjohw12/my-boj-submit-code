#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int S = 0, T = 25, inf = 1e9;

struct edge {
    int idx, cap, ridx;
};

vector<edge> adj[52];
int lv[52], work[52];

bool bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    lv[S] = 0; q.push(S);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int idx = nxt.idx, cap = nxt.cap;
            if (lv[idx] != -1 || !cap) continue;
            lv[idx] = lv[cur] + 1;
            q.push(idx);
        }
    }
    return lv[T] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == T) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int idx = adj[cur][i].idx;
        int &cap = adj[cur][i].cap;
        int &rcap = adj[idx][adj[cur][i].ridx].cap;
        if (!cap || lv[idx] != lv[cur] + 1) continue;
        int ret = dfs(idx, min(curflow, cap));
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
    int n; cin>>n;
    while (n--) {
        char a,b; int c; cin>>a>>b>>c;
        if (a <= 'a' && a <= 'z') a = a-'a'+26;
        else a-='A';
        if (b <= 'a' && b <= 'z') b = b-'a'+26;
        else b-='A';
        assert(a>=0 && a<=51 && b>=0 && b<=51);
        adj[a].pb({b, c, zmrl(adj[b])});
        adj[b].pb({a, c, zmrl(adj[a])-1});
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