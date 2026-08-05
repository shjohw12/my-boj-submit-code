#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 100100;

vector<pi> adj[N];
int par[N], lv[N], dist[N];

pi table[20][N<<1];
int in[N<<1];
int out[N<<1];
int num;

void dfs(int cur) {
    table[0][++num] = pi(lv[cur], cur);
    in[cur] = num;

    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dist[nxt] = dist[cur] + w;
        dfs(nxt);
    }

    table[0][++num] = pi(lv[cur], cur);
    out[cur] = num;
}

int lca(int a, int b) {
    if (in[a] > in[b]) swap(a,b);

    if (out[a] >= out[b]) return a;

    a = out[a], b = in[b];

    int lg = __lg(b-a);

    int ret = par[min(table[lg][a], table[lg][b-(1<<lg)+1]).y];

    if (ret == 0) ret = 1;

    return ret;
}

int getdist(int a, int b) {
    return dist[a] + dist[b] - dist[lca(a,b)]*2;
}

int sub[N];
int cap;

bool vis[N];

int cent_par[N];

vector<int> cent_adj[N];

int myidx[N];

vector<multiset<int,greater<int>>> se[N];
multiset<int,greater<int>> mxse[N];

int tree[N<<1];


void getsub(int cur, int p=-1) {
    sub[cur] = 1;
    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == p || vis[nxt]) continue;
        getsub(nxt, cur);
        sub[cur] += sub[nxt];
    }
}

int getcent(int cur, int p=-1) {
    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == p || vis[nxt]) continue;
        if (sub[nxt]*2 > cap) return getcent(nxt, cur);
    }
    return cur;
}


void make_tree(int cur, int p=-1) {
    getsub(cur);
    cap = sub[cur];
    int cent = getcent(cur);

    cent_par[cent] = p;
    vis[cent] = 1;

    for (auto &[w,nxt] : adj[cent]) {
        if (vis[nxt]) continue;
        make_tree(nxt, cent);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(pi(w,b));
        adj[b].push_back(pi(w,a));
    }

    dfs(1);

    for (int i=1; i<20; i++) {
        for (int j=1; j+(1<<i-1)<=num; j++) {
            table[i][j] = min(table[i-1][j], table[i-1][j+(1<<i-1)]);
        }
    }

    // cent_par[root] is -1
    make_tree(1);

    memset(tree, 0xc0, sizeof tree);

    auto update = [&](int idx, int val) {
        tree[idx+=n-1] = val;
        for (idx>>=1; idx; idx>>=1) {
            tree[idx] = max(tree[idx<<1], tree[idx<<1|1]);
        }
    };

    for (int i=1; i<=n; i++) {
        if (cent_par[i] == -1) continue;
        int p = cent_par[i];
        myidx[i] = sz(cent_adj[p]);
        cent_adj[p].push_back(i);
    }

    for (int i=1; i<=n; i++) {
        int sz = sz(cent_adj[i]);
        se[i].resize(sz+1);
    }


    auto white = [&](int x) {
        int sz = sz(cent_adj[x]);
        se[x][sz].insert(0);
        mxse[x].insert(0);

        int mx = sz(mxse[x]) == 1 ? 0 : ( *mxse[x].begin() + *next(mxse[x].begin()) );

        if (tree[x+n-1] < mx) update(x, mx);

        for (int i=cent_par[x], idx=myidx[x]; ~i; idx=myidx[i], i=cent_par[i]) {
            int d = getdist(x, i);

            if (sz(se[i][idx]) == 0) {
                mxse[i].insert(d);
            }
            else {
                int prvmx = *se[i][idx].begin();
                if (d > prvmx) {
                    mxse[i].erase(mxse[i].find(prvmx));
                    mxse[i].insert(d);
                }
            }

            se[i][idx].insert(d);

            int mx = sz(mxse[i]) == 1 ? 0 : ( *mxse[i].begin() + *next(mxse[i].begin()) );


            if (tree[i+n-1] < mx) update(i, mx);
        }
    };

    auto black = [&](int x) {
        int sz = sz(cent_adj[x]);
        se[x][sz].erase(se[x][sz].find(0));
        mxse[x].erase(mxse[x].find(0));

        int mx;
        if (sz(mxse[x]) == 0) mx = minf;
        else if (sz(mxse[x]) == 1) mx = 0;
        else {
            mx = *mxse[x].begin() + *next(mxse[x].begin());
        }

        update(x, mx);


        for (int i=cent_par[x], idx=myidx[x]; ~i; idx=myidx[i], i=cent_par[i]) {
            int d = getdist(x, i);

            int mx = *se[i][idx].begin();

            assert(mxse[i].find(mx) != mxse[i].end());

            mxse[i].erase(mxse[i].find(mx));

            assert(se[i][idx].find(d) != se[i][idx].end());

            se[i][idx].erase(se[i][idx].find(d));

            if (sz(se[i][idx])) {
                mx = *se[i][idx].begin();
                mxse[i].insert(mx);
            }

            if (sz(mxse[i]) == 0) {
                mx = minf;
            }
            else if (sz(mxse[i]) == 1) {
                mx = 0;
            }
            else {
                mx = *mxse[i].begin() + *next(mxse[i].begin());
            }

            update(i, mx);
        }
    };

    for (int i=1; i<=n; i++) {
        white(i);
    }

    vector<bool> chk(n+5, 0);

    int q; cin>>q;
    while (q--) {
        int type; cin>>type;
        if (type == 1) {
            int x; cin>>x;
            // black -> white
            if (chk[x]) {
                white(x);
            }
            // white -> black
            else {
                black(x);
            }
            chk[x] = !chk[x];
        }
        else {
            int res = tree[1];
            if (res == minf) res = -1;
            cout<<res<<'\n';
        }
    }


    return 0;
}