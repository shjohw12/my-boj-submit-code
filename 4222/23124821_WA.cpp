#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
int low[100100], pre[100100];
int pre_cnt, bcc_cnt;
vector<pii> edge;
vector<pii> bcc[100100];
bool spr[100100];

void dfs(int cur, int par) {
    int chd = 0;
    bool flag = false;
    low[cur] = pre[cur] = ++pre_cnt;
    for (auto &nxt : adj[cur]) {
        if (nxt == par) continue;
        edge.push_back({cur, nxt});
        // tree edge
        if (!pre[nxt]) {
            chd++;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);
            if (pre[cur] <= low[nxt]) {
                flag = true;
                bcc_cnt++;
                while (edge.back() != make_pair(cur, nxt)) {
                    bcc[bcc_cnt].pb(edge.back());
                    edge.pop_back();
                }
                bcc[bcc_cnt].pb(edge.back());
                edge.pop_back();
            }
        }
        // back edge
        else {
            low[cur] = min(low[cur], pre[nxt]);
        }
    }
    if (par < 0 && chd >= 2) spr[cur] = true;
    else if (par > 0 && flag) spr[cur] = true;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC = 0;
    while (++TC) {
        int m; cin>>m;
        if (!m) break;
        cout << "Case " << TC << ": ";
        pre_cnt = bcc_cnt = 0;
        edge.clear();
        for (int i=1; i<=(m<<1); i++){
            adj[i].clear();
            bcc[i].clear();
            spr[i] = false;
            pre[i] = low[i] = 0;
        }
        int mmax = 0;
        for (int i=1; i<=m; i++) {
            int a,b; cin>>a>>b;
            mmax = max(mmax, max(a,b));
            adj[a].pb(b); adj[b].pb(a);
        }
        dfs(1, -1);
        int res1 = 0, res2 = 1;
        for (int i=1; i<=bcc_cnt; i++) {
            int cnt = 0;
            set<int> s;
            for (auto &cur : bcc[i]) {
                s.insert(cur.fi); s.insert(cur.se);
            }
            for (auto &cur : s) {
                if (spr[cur]) cnt++;
            }
            if (cnt == 1) {
                res1++;
                res2 *= zmrl(s)-1;
            }
        }
        if (res1) cout << res1 << ' ' << res2 << '\n';
        else cout << 2 << ' ' << mmax*(mmax-1)/2 << '\n';
    }
    return 0;
}