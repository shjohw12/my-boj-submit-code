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

struct node {
    int le,ri,val;
};

int root[N];
node tree[N*__lg(N<<4)];
// 0번 tree의 root = tree[0]

int sz = 1;

int A[N];

vector<int> adj[N];
int par[20][N];
int lv[N];

int cnt;


void init(int nidx, int st, int en) {
    if (st == en) return;
    init(tree[nidx].le = sz++, st, st+en>>1);
    init(tree[nidx].ri = sz++, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx, int val) {
    tree[nidx].val += val;
    if (st == en) return;

    if (uidx <= (st+en>>1)) {
        int lidx = tree[nidx].le;
        tree[tree[nidx].le = sz] = tree[lidx];
        update(sz++, st, st+en>>1, uidx, val);
    }
    else {
        int ridx = tree[nidx].ri;
        tree[tree[nidx].ri = sz] = tree[ridx];
        update(sz++, (st+en>>1)+1, en, uidx, val);
    }
}

int sumq(int nidx, int st, int en, int le, int ri) {
    if (ri < st || le > en || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return sumq(tree[nidx].le, st, st+en>>1, le, ri) + sumq(tree[nidx].ri, (st+en>>1)+1, en, le, ri);
}

void dfs(int cur) {
    tree[root[cur] = sz] = tree[root[par[0][cur]]];
    update(sz++, 0, cnt-1, A[cur], 1);

    for (auto &nxt : adj[cur]) {
        if (nxt == par[0][cur]) continue;
        par[0][nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }
}

int lca(int a, int b) {
    if (lv[a] > lv[b]) swap(a,b);
    for (int d = lv[b] - lv[a]; d; d^=d&-d) {
        a = par[__builtin_ctz(d)][a];
    }
    if (a == b) return a;

    for (int i=19; ~i; i--) {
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
    cnt = sz(zip);
    init(0, 0, cnt-1);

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
    while (q--) {
        int a,b,k; cin>>a>>b>>k;
        int l = lca(a,b);
        int here = -1;
        for (int le=0, ri=cnt-1; le<=ri;) {
            int mid = (le+ri)/2;
            int sum = sumq(root[a], 0, cnt-1, 0, mid) +
            sumq(root[b], 0, cnt-1, 0, mid) +
            sumq(root[l], 0, cnt-1, 0, mid) +
            sumq(root[par[0][l]], 0, cnt-1, 0, mid);
            if (sum >= k) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }
        assert(~here);
        cout<<zip[here]<<'\n';
    }

    return 0;
}