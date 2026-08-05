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

int A[100100];
vector<int> adj[100100];
int par[20][100100];
int lv[100100];

int in[100100];
int out[100100];
int euler[100100<<1];
int num;

void dfs(int cur) {
    euler[++num] = cur;
    in[cur] = num;
    for (auto &nxt : adj[cur]) {
        if (nxt == par[0][cur]) continue;
        par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }
    euler[++num] = cur;
    out[cur] = num;
}

const int sq = sqrt(200200);

struct _query {
    int l,r,idx,top;
    bool operator<(_query &O) {
        return l/sq != O.l/sq ? l/sq < O.l/sq : r < O.r;
    }
};

int lca(int a, int b) {
    if (lv[a] < lv[b]) swap(a,b);

    for (int d=lv[a]-lv[b]; d; d^=d&-d) {
        a = par[__builtin_ctz(d)][a];
    }

    if (a == b) return a;

    for (int i=__lg(lv[a]); ~i; i--) {
        if (par[i][a] != par[i][b]) {
            a = par[i][a];
            b = par[i][b];
        }
    }

    return par[0][a];
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> zip(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        zip[i-1] = A[i];
    }
    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());
    for (int i=1; i<=n; i++) {
        A[i] = lower_bound(all(zip), A[i]) - zip.begin();
    }

    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);

    for (int i=1; i<=19; i++) {
        for (int j=1; j<=n; j++) {
            par[i][j] = par[i-1][par[i-1][j]];
        }
    }

    int q; cin>>q;
    vector<int> res(q);
    vector<_query> query(q);
    for (int i=0; i<q; i++) {
        int a,b; cin>>a>>b;
        if (in[a] > in[b]) swap(a,b);
        int top = lca(a,b);
        if (top == a) {
            query.push_back({in[a], in[b], i, 0});
        }
        else {
            query.push_back({out[a], in[b], i, top});
        }
    }
    sort(all(query));

    int lp=1, rp=0;

    int sz = sz(zip);


    vector<int> Cnt(sz);
    vector<bool> chk(n+5, 0);
    int cnt = 0;
    for (auto &[le,ri,idx,top] : query) {
        while (ri > rp) {
            int nxt = euler[rp+1];
            int val = A[nxt];
            if (chk[nxt]) {
                if (--Cnt[val] == 0) --cnt;
            }
            else {
                if (++Cnt[val] == 1) ++cnt;
            }
            chk[nxt] = !chk[nxt];
            ++rp;
        }
        while (ri < rp) {
            int cur = euler[rp];
            int val = A[cur];
            if (chk[cur]) {
                if (--Cnt[val] == 0) --cnt;
            }
            else {
                if (++Cnt[val] == 1) ++cnt;
            }
            chk[cur] = !chk[cur];
            --rp;
        }
        while (le < lp) {
            int nxt = euler[lp-1];
            int val = A[nxt];
            if (chk[nxt]) {
                if (--Cnt[val] == 0) --cnt;
            }
            else {
                if (++Cnt[val] == 1) ++cnt;
            }
            chk[nxt] = !chk[nxt];
            --lp;
        }
        while (le > lp) {
            int cur = euler[lp];
            int val = A[cur];
            if (chk[cur]) {
                if (--Cnt[val] == 0) --cnt;
            }
            else {
                if (++Cnt[val] == 1) ++cnt;
            }
            chk[cur] = !chk[cur];
            ++lp;
        }
        res[idx] = cnt;

        if (top && Cnt[A[top]] == 0) res[idx]++;
    }

    for (int i=0; i<q; i++) cout<<res[i]<<'\n';

    return 0;
}