#include<bits/stdc++.h>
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

int n,k;
vector<edge> adj[10010];
int lv[10010], work[10010];

bool bfs() {
    memset(lv, -1, sizeof(int)*(2*n+5));
    queue<int> q;
    lv[2] = 0; q.push(2);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = abs(nxt.vtx), cap = nxt.cap;
            if (lv[vtx] != -1 || !cap) continue;
            lv[vtx] = lv[cur] + 1;
            q.push(vtx);
        }
    }
    return lv[5] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == 5) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int vtx = abs(adj[cur][i].vtx);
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

void dfs2(int cur, vector<int> &v) {
    if (cur & 1) v.pb(cur>>1);
    if (cur == 4) {
        for (auto &a : v) {
            cout<<a<<' ';
        }
        cout<<"2\n";
        return;
    }
    for (auto &nxt : adj[cur]) {
        if (!nxt.cap && nxt.vtx > 0) {
            dfs2(nxt.vtx, v);
        }
    }
    if (cur & 1) v.pop_back();
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int tc=1;; tc++) {
        cin>>k>>n;
        if (!k) break;
        cout<<"Case "<<tc<<":\n";
        for (int i=1; i<=n; i++) {
            int st = i<<1;
            adj[st].pb({st^1, i<=2?k:1, zmrl(adj[st^1])});
            adj[st^1].pb({-st, 0, zmrl(adj[st])-1});
            vector<bool> flag(n+5, false);
            while (1) {
                int en; cin>>en;
                if (flag[en]) continue;
                flag[en] = true;
                en<<=1;
                adj[st^1].pb({en, 1, zmrl(adj[en])});
                adj[en].pb({-(st^1), 0, zmrl(adj[st^1])-1});
                if (cin.get() == '\n') break;
            }
        }
        int cnt = 0;
        while (bfs()) {
            memset(work, 0, sizeof(int)*(2*n+5));
            while (1) {
                int ret = dfs(2, 1);
                if (!ret) break;
                cnt+=ret;
                if (cnt == k) break;
            }
            if (cnt == k) break;
        }
        if (cnt < k) {
            cout<<"Impossible\n\n";
            for (int i=2; i<=2*n+1; i++) {
                vector<edge>().swap(adj[i]);
            }
            continue;
        }
        vector<int> v;
        dfs2(3, v);
        cout<<'\n';
        for (int i=2; i<=2*n+1; i++) {
            vector<edge>().swap(adj[i]);
        }
    }
    return 0;
}