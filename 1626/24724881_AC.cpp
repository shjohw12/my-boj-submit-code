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
using pp = pair<int, pii>;

int lgn;
int root[50050];
vector<pii> adj[50050];
int lv[50050], par[50050][20];
pii maxpar[50050][20];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur, int p) {
    for (auto &nxt : adj[cur]) {
        if (nxt.se == p) continue;
        lv[nxt.se] = lv[cur]+1;
        maxpar[nxt.se][0] = mp(nxt.fi, -1);
        dfs(nxt.se, par[nxt.se][0] = cur);
    }
}

int maxquery(int x, int y, int val) {
    if (lv[x] > lv[y]) swap(x, y);
    int ret = -1;
    for (int j=lgn; j>=0; j--) {
        if (lv[x] <= lv[par[y][j]]) {
            if (maxpar[y][j].fi == val) ret = max(ret, maxpar[y][j].se);
            else ret = max(ret, maxpar[y][j].fi);
            y = par[y][j];
        }
    }
    if (x == y) return ret;
    for (int j=lgn; j>=0; j--) {
        if (par[x][j] != par[y][j]) {
            if (maxpar[x][j].fi == val) ret = max(ret, maxpar[x][j].se);
            else ret = max(ret, maxpar[x][j].fi);
            x = par[x][j];
            if (maxpar[y][j].fi == val) ret = max(ret, maxpar[y][j].se);
            else ret = max(ret, maxpar[y][j].fi);
            y = par[y][j];
        }
    }
    if (maxpar[x][0].fi == val) ret = max(ret, maxpar[x][0].se);
    else ret = max(ret, maxpar[x][0].fi);
    if (maxpar[y][0].fi == val) ret = max(ret, maxpar[y][0].se);
    else ret = max(ret, maxpar[y][0].fi);
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1;; i++) {
        if (1<<i >= n) {
            lgn = i-1;
            break;
        }
    }
    for (int i=1; i<=n; i++) root[i] = i;
    vector<pp> edge;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        assert(a != b);
        edge.pb(mp(c, mp(a,b)));
    }
    sort(ahen(edge));
    vector<pp> unused;
    int cnt = 0, sum = 0;
    auto it = edge.begin();
    while (it != edge.end()) {
        int a = it->se.fi, b = it->se.se;
        int fa = Find(a), fb = Find(b);
        if (fa == fb) {
            unused.pb(*it);
            ++it;
            continue;
        }
        adj[a].pb(mp(it->fi, b));
        adj[b].pb(mp(it->fi, a));
        root[fa] = fb;
        sum += it->fi;
        ++it;
        ++cnt;
        if (cnt == n-1) break;
    }
    if (cnt != n-1) {
        cout<<-1<<'\n';
        return 0;
    }
    while (it != edge.end()) {
        unused.pb(*it);
        ++it;
    }
    if (!zmrl(unused)) {
        cout<<-1<<'\n';
        return 0;
    }
    lv[1] = 1;
    dfs(1, 0);
    for (int j=1; j<=lgn; j++) {
        for (int i=1; i<=n; i++) {
            maxpar[i][j].fi = max(maxpar[i][j-1].fi, maxpar[par[i][j-1]][j-1].fi);
            if (maxpar[i][j-1].fi == maxpar[par[i][j-1]][j-1].fi) {
                maxpar[i][j].se = max(maxpar[i][j-1].se, maxpar[par[i][j-1]][j-1].se);
            }
            else {
                maxpar[i][j].se = min(maxpar[i][j-1].fi, maxpar[par[i][j-1]][j-1].fi);
                maxpar[i][j].se = max(maxpar[i][j].se,  max(maxpar[i][j-1].se, maxpar[par[i][j-1]][j-1].se));
            }
            par[i][j] = par[par[i][j-1]][j-1];
        }
    }
    int res = 1LL<<31;
    for (auto &e : unused) {
        int a = e.se.fi, b = e.se.se;
        int ret = maxquery(a, b, e.fi);
        if (ret == -1) continue;
        res = min(res, sum-ret+e.fi);
    }
    if (res == 1LL<<31) res = -1;
    cout<<res<<'\n';
    return 0;
}