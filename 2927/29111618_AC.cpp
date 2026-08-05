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

int n;

int A[30030];
int root[30030];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

vector<int> adj[30030];
int par[30030], sub[30030];

int in[30030], top[30030], dep[30030];
int num;

int tree[30030<<1];
bool etree[30030<<1];

void dfs(int cur) {
    sub[cur] = 1;

    if (sz(adj[cur]) >= 2 && adj[cur][0] == par[cur]) swap(adj[cur][0], adj[cur][1]);

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        dfs(nxt);
        sub[cur] += sub[nxt];
        if (sub[nxt] > sub[adj[cur][0]]) swap(nxt, adj[cur][0]);
    }
}

void hld(int cur) {
    in[cur] = ++num;

    tree[num+n-1] = A[cur];

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        top[nxt] = nxt == adj[cur][0] ? top[cur] : nxt;
        dep[nxt] = dep[cur] + (nxt != adj[cur][0]);
        hld(nxt);
    }
}

void eupdate(int idx) {
    etree[idx+=n-1] = 1;
    for (idx>>=1; idx; idx>>=1) {
        etree[idx] = etree[idx<<1] && etree[idx<<1|1];
    }
}

void update(int idx, int val) {
    tree[idx+=n-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = tree[idx<<1] + tree[idx<<1|1];
    }
}

int sumq(int a, int b) {
    int ret = 0;
    for (int le=a+n-1, ri=b+n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            if (etree[le] == 0) return -1;
            ret += tree[le++];
        }
        if (~ri&1) {
            if (etree[ri] == 0) return -1;
            ret += tree[ri--];
        }
    }
    return ret;
}

int solve(int a, int b) {
    int ret = 0;
    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) swap(a,b);
        int r = sumq(in[top[a]], in[a]);
        if (r == -1) return -1;
        ret += r;
        a = par[top[a]];
    }
    if (in[a] > in[b]) swap(a,b);

    int r = sumq(in[a]+1, in[b]);

    if (r == -1) return -1;

    return ret + r + tree[in[a]+n-1];
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];

    int q; cin>>q;
    using ti = tuple<int,int,int>;
    vector<ti> query(q);

    iota(root+1, root+n+1, 1);
    vector<bool> bridge;
    for (int i=0; i<q; i++) {
        string t; int a,b;
        cin>>t>>a>>b;
        int tt;
        if (t[0] == 'b') {
            int f = Find(a), g = Find(b);
            if (f != g) {
                adj[a].push_back(b);
                adj[b].push_back(a);
                root[f] = g;
                bridge.push_back(1);
            }
            else bridge.push_back(0);
            tt = 1;
        }
        else if (t[0] == 'p') tt = 2;
        else tt = 3;
        query[i] = ti(tt, a, b);
    }

    for (int i=1; i<=n; i++) {
        if (sub[i] == 0) {
            dfs(i);
            top[i] = i;
            hld(i);
        }
    }

    for (int i=n-1; i; i--) {
        tree[i] = tree[i<<1] + tree[i<<1|1];
    }

    reverse(all(bridge));
    for (auto &[tt,a,b] : query) {
        if (tt == 1) {
            cout<<(bridge.back() ? "yes" : "no")<<'\n';
            if (bridge.back()) {
                if (par[a] != b) swap(a,b);
                assert(par[a] == b);
                eupdate(in[a]);
            }
            bridge.pop_back();
        }
        else if (tt == 2) {
            update(in[a], b);
        }
        else {
            int f = Find(a), g = Find(b);
            if (f != g) {
                cout<<"impossible"<<'\n';
            }
            else {
                int ret = solve(a,b);
                if (ret == -1) cout<<"impossible"<<'\n';
                else cout<<ret<<'\n';
            }
        }
    }

    return 0;
}