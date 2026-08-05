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
bitset<10010> cap[10010];
bool visited[10010];

bool bfs() {
    memset(lv, -1, sizeof(int)*(2*n+5));
    queue<int> q;
    lv[3] = 0; q.push(3);
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            int vtx = abs(nxt);
            if (lv[vtx] != -1 || !cap[cur][vtx]) continue;
            lv[vtx] = lv[cur]+1;
            q.push(vtx);
        }
    }
    return lv[4] != -1;
}

int dfs(int cur) {
    if (cur == 4) return 1;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int nxt = abs(adj[cur][i]);
        if (lv[nxt] != lv[cur]+1 || !cap[cur][nxt]) continue;
        int ret = dfs(nxt);
        if (ret > 0) {
            cap[cur][nxt] = false;
            cap[nxt][cur] = true;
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
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        if (nxt > 0 && !visited[nxt] && !cap[cur][nxt]) dfs2(nxt, v);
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
            cap[i].reset();
        }
        for (int i=1; i<=n; i++) {
            int st = i<<1;
            if (i>2) {
                adj[st].pb(st^1);
                adj[st^1].pb(-st);
                cap[st][st^1] = true;
            }
            vector<bool> flag(n+5, false);
            while (1) {
                int en; cin>>en;
                if (flag[en]) continue;
                flag[en] = true;
                en<<=1;
                adj[st^1].pb(en);
                adj[en].pb(-(st^1));
                cap[st^1][en] = true;
                if (cin.get() == '\n') break;
            }
        }
        int cnt = 0;
        while (bfs()) {
            memset(work, 0, sizeof(int)*(2*n+5));
            while (1) {
                int ret = dfs(3);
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
        dfs2(3, v);
        cout<<'\n';
    }
    return 0;
}