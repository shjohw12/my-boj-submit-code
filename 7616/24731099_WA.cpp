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
vector<edge> adj[5050];
int lv[5050], work[5050];
vector<vector<int> > resv;

bool bfs() {
    memset(lv, -1, sizeof(lv));
    queue<int> q;
    lv[0] = 0; q.push(0);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = nxt.vtx, cap = nxt.cap;
            if (lv[vtx] != -1 || !cap) continue;
            lv[vtx] = lv[cur] + 1;
            q.push(vtx);
        }
    }
    return lv[n+1] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == n+1) return curflow;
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
    v.pb(cur);
    if (cur == 2) {
        resv.pb(v);
        return;
    }
    for (auto &nxt : adj[cur]) {
        if (!nxt.cap) dfs2(nxt.vtx, v);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int tc=1;; tc++) {
        int k; cin>>k>>n;
        if (!k) break;
        cout<<"Case "<<tc<<":\n";
        for (int i=0; i<=n+1; i++) adj[i].clear();
        resv.clear();
        string s; getline(cin, s);
        for (int i=1; i<=n; i++) {
            getline(cin, s);
            vector<bool> flag(n+5, false);
            for (auto &c : s) {
                if (c==' ' || c-'0' < i || flag[c-'0']) continue;
                flag[c-'0'] = true;
                adj[i].pb({c-'0', 1, zmrl(adj[c-'0'])});
                adj[c-'0'].pb({i, 1, zmrl(adj[i])-1});
            }
        }
        adj[0].pb({1, k, zmrl(adj[1])});
        adj[1].pb({0, 0, zmrl(adj[0])-1});
        adj[2].pb({n+1, k, zmrl(adj[n+1])});
        adj[n+1].pb({2, 0, zmrl(adj[2])-1});
        int res = 0;
        while (bfs()) {
            memset(work, 0, sizeof(int)*(n+5));
            while (1) {
                int ret = dfs(0, k);
                if (!ret) break;
                res += ret;
            }
        }
        if (res < k) {
            cout<<"Impossible\n\n";
            continue;
        }
        dfs2(1, vector<int>());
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