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

int n;
vector<short> adj[10010];
int lv[10010], work[10010];
char cap[10010][10010];

bool bfs() {
    memset(lv, -1, sizeof(int)*(2*n+5));
    queue<int> q;
    lv[2] = 0; q.push(2);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = abs(nxt);
            if (lv[vtx] != -1 || cap[cur][vtx] == 0) continue;
            lv[vtx] = lv[cur]+1;
            q.push(vtx);
        }
    }
    return lv[5] != -1;
}

int dfs(int cur, char curflow) {
    if (cur == 5) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int nxt = abs(adj[cur][i]);
        if (lv[nxt] != lv[cur]+1 || cap[cur][nxt] == 0) continue;
        int ret = dfs(nxt, min(curflow, cap[cur][nxt]));
        if (ret > 0) {
            cap[cur][nxt] -= ret;
            cap[nxt][cur] += ret;
            return ret;
        }
    }
    return 0;
}

void dfs2(int cur, vector<int> &v) {
    if (cur & 1) v.pb(cur>>1);
    if (cur == 5) {
        for (auto &a : v) {
            cout<<a<<' ';
        }
        cout<<'\n';
        v.pop_back();
        return;
    }
    for (auto &nxt : adj[cur]) {
        if (nxt > 0 && cap[cur][nxt] == 0) dfs2(nxt, v);
    }
    if (cur & 1) v.pop_back();
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int tc=1;; tc++) {
        int k; cin>>k>>n;
        if (!k) break;
        cout<<"Case "<<tc<<":\n";
        for (int i=2; i<=2*n+1; i++) {
            adj[i].clear();
            memset(cap[i], 0, sizeof(char)*(2*n+5));
        }
        for (int i=1; i<=n; i++) {
            int st = i<<1;
            adj[st].pb(st^1);
            adj[st^1].pb(-st);
            cap[st][st^1] = i<=2 ? k : 1;
            vector<bool> flag(n+5, false);
            while (1) {
                int en; cin>>en;
                if (flag[en]) continue;
                flag[en] = true;
                en<<=1;
                adj[st^1].pb(en);
                adj[en].pb(-(st^1));
                cap[st^1][en] = 1;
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
            continue;
        }
        vector<int> v;
        dfs2(2, v);
        cout<<'\n';
    }
    return 0;
}