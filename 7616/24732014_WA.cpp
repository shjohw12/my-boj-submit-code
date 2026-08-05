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
    bool real;
};

int n;
vector<edge> adj[10010];
int lv[10010], work[10010];
vector<vector<int> > resv;

bool bfs() {
    memset(lv, -1, sizeof(int)*(2*n+5));
    queue<int> q;
    lv[2] = 0; q.push(2);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = nxt.vtx, cap = nxt.cap;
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

void dfs2(int cur, vector<int> v) {
    if (cur%2==0) v.pb(cur>>1);
    if (cur == 5) {
        resv.pb(v);
        return;
    }
    for (auto &nxt : adj[cur]) {
        if (!nxt.cap && nxt.real) dfs2(nxt.vtx, v);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int tc=1;; tc++) {
        int k; cin>>k>>n;
        if (!k) break;
        cout<<"Case "<<tc<<":\n";
        for (int i=1; i<=2*n+1; i++) adj[i].clear();
        resv.clear();
        string s; getline(cin, s);
        for (int i=1; i<=n; i++) {
            if (i<=2) {
                adj[i<<1].pb({i<<1|1, k, zmrl(adj[i<<1|1]), true});
                adj[i<<1|1].pb({i<<1, 0, zmrl(adj[i<<1])-1, false});
            }
            else {
                adj[i<<1].pb({i<<1|1, 1, zmrl(adj[i<<1|1]), true});
                adj[i<<1|1].pb({i<<1, 0, zmrl(adj[i<<1])-1, false});
            }
            getline(cin, s);
            vector<bool> flag(n+5, false);
            for (auto &c : s) {
                if (c==' ' || c-'0' < i || flag[c-'0']) continue;
                flag[c-'0'] = true;
                int en = c-'0';
                adj[en<<1|1].pb({i<<1, 1, zmrl(adj[i<<1]), true});
                adj[i<<1].pb({en<<1|1, 0, zmrl(adj[en<<1|1])-1, false});
                adj[i<<1|1].pb({en<<1, 1, zmrl(adj[en<<1]), true});
                adj[en<<1].pb({i<<1|1, 0, zmrl(adj[i<<1|1])-1, false});
            }
        }
        int res = 0;
        while (bfs()) {
            memset(work, 0, sizeof(int)*(2*n+5));
            while (1) {
                int ret = dfs(2, k);
                if (!ret) break;
                res += ret;
            }
        }
        if (res < k) {
            cout<<"Impossible\n\n";
            continue;
        }
        dfs2(2, vector<int>());
        if (zmrl(resv) < k) {
            cout<<"Impossible\n\n";
            continue;
        }
        for (int i=0; i<k; i++) {
            for (auto &a : resv[i]) {
                cout<<a<<' ';
            }
            cout<<'\n';
        }
        cout<<'\n';
    }
    return 0;
}