#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 505;

int n;
int mA[N], mB[N], lv[N], work[N];
int wA[N];
vector<pi> adj[N];
vector<pi> adj2[N<<1];
int pre[N<<1], post[N<<1];
pi par[N<<1];
int num;
bool fin;

void bfs() {
    memset(lv, -1, sizeof lv);
    queue<int> q;
    for (int i=1; i<=n; i++) {
        if (mA[i] != -1) continue;
        lv[i] = 0;
        q.push(i);
    }
    while (sz(q)) {
        int cur = q.front(); q.pop();
        for (auto &[nxt,_] : adj[cur]) {
            if (mB[nxt] == -1 || lv[mB[nxt]] != -1) continue;
            lv[mB[nxt]] = lv[cur] + 1;
            q.push(mB[nxt]);
        }
    }
}

bool dfs(int cur) {
    for (int &i=work[cur]; i<sz(adj[cur]); i++) {
        auto [nxt, w] = adj[cur][i];
        if ( mB[nxt] == -1 || ( lv[mB[nxt]] == lv[cur]+1 && dfs(mB[nxt]) ) ) {
            mA[cur] = nxt;
            mB[nxt] = cur;
            wA[cur] = w;
            return true;
        }
    }
    return false;
}

void dfs2(int cur) {
    pre[cur] = ++num;
    for (auto &[nxt, w] : adj2[cur]) {
        if (!pre[nxt]) {
            par[nxt] = mp(cur, w);
            dfs2(nxt);
        }
        else if (pre[nxt] && !post[nxt]) {
            int W = w;
            for (int i=cur; i!=nxt; i=par[i].x) {
                W += par[i].y;
            }
            if (W & 1) {
                if (cur > n) {
                    mA[nxt] = cur - n;
                    for (int i=par[cur].x; i!=nxt; i=par[i].x) {
                        mA[i] = par[i].x - n;
                        i = par[i].x;
                    }
                }
                else {
                    for (int i=cur;; i=par[i].x) {
                        mA[i] = par[i].x - n;
                        i = par[i].x;
                        if (i == nxt) break;
                    }
                }
                fin = true;
                return;
            }
        }
        if (fin) return;
    }
    post[cur] = ++num;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int m; cin>>n>>m;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(mp(b,c));
    }
    memset(mA, -1, sizeof mA);
    memset(mB, -1, sizeof mB);
    int res = 0;
    while (1) {
        bfs();
        int ret = 0;
        memset(work, 0, sizeof work);
        for (int i=1; i<=n; i++) {
            if (mA[i] != -1) continue;
            if (dfs(i)) ++ret;
        }
        if (!ret) break;
        res += ret;
    }
    if (res != n) {
        cout<<-1<<'\n'<<-1<<'\n';
        return 0;
    }
    vector<pi> od, ev;
    if (accumulate(wA+1, wA+n+1, 0LL) & 1) {
        for (int i=1; i<=n; i++) {
            od.pb(mp(i, mA[i]));
        }
    }
    else {
        for (int i=1; i<=n; i++) {
            ev.pb(mp(i, mA[i]));
        }
    }
    for (int i=1; i<=n; i++) {
        for (auto &[nxt, w] : adj[i]) {
            if (nxt == mA[i]) {
                adj2[i].pb(mp(nxt+n, w));
            }
            else {
                adj2[nxt+n].pb(mp(i, w));
            }
        }
    }
    for (int i=1; i<=n<<1&&!fin; i++) {
        if (!pre[i]) dfs2(i);
    }
    if (fin) {
        if (!sz(ev)) {
            for (int i=1; i<=n; i++) {
                ev.pb(mp(i, mA[i]));
            }
        }
        else {
            for (int i=1; i<=n; i++) {
                od.pb(mp(i, mA[i]));
            }
        }
    }
    if (sz(ev)) {
        for (auto &[i,j] : ev) cout<<i<<' '<<j<<'\n';
    }
    else {
        cout<<-1<<'\n';
    }
    if (sz(od)) {
        for (auto &[i,j] : od) cout<<i<<' '<<j<<'\n';
    }
    else {
        cout<<-1<<'\n';
    }
    return 0;
}