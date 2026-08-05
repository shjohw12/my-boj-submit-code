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

const int N = 200200;

int n;
vector<int> adj[N];
int par[N], sub[N];

int in[N], top[N], dep[N];
int num;

bool tree[N<<1];

void dfs(int cur) {
    sub[cur] = 1;

    for (auto &nxt : adj[cur]) {
        dfs(nxt);
        sub[cur] += sub[nxt];
        if (sub[nxt] > sub[adj[cur][0]]) swap(nxt, adj[cur][0]);
    }
}

void hld(int cur) {
    in[cur] = ++num;

    for (auto &nxt : adj[cur]) {
        top[nxt] = nxt == adj[cur][0] ? top[cur] : nxt;
        dep[nxt] = dep[cur] + (nxt != adj[cur][0]);
        hld(nxt);
    }
}

bool query(int a, int b) {
    for (int le=a+n-1, ri=b+n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            if (tree[le] == 0) return 0;
            le++;
        }
        if (~ri&1) {
            if (tree[ri] == 0) return 0;
            ri--;
        }
    }
    return 1;
}

void update(int idx) {
    if (tree[idx+n-1] == 0) return;
    tree[idx+=n-1] = 0;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = tree[idx<<1] & tree[idx<<1|1];
    }
}

bool solve(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) swap(a,b);
        if (query(in[top[a]], in[a]) == 0) return 0;
        a = par[top[a]];
    }
    if (in[a] > in[b]) swap(a,b);

    return query(in[a]+1, in[b]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int q; cin>>n>>q;
    for (int i=2; i<=n; i++) {
        cin>>par[i];
        adj[par[i]].push_back(i);
    }

    dfs(1);
    top[1] = 1;
    hld(1);

    memset(tree, -1, sizeof tree);

    while (q--) {
        int a,b,type; cin>>a>>b>>type;
        bool ret = solve(a,b);
        cout<<(ret ? "YES" : "NO")<<'\n';
        if (type) {
            if (ret) {
                update(in[a]);
            }
            else {
                update(in[b]);
            }
        }
    }

    return 0;
}