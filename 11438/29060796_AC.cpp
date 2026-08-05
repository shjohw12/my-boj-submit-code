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

vector<int> adj[N];
int par[N], sub[N];

int pre[N], top[N], dep[N];
int num;

// v를 루트로 하는 서브트리
// pre[v] ~ pre[v] + sub[v] - 1

// v를 포함하는 체인의 꼭대기 정점 ~ v
// pre[top[v]] ~ pre[v]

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
    pre[cur] = ++num;

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        top[nxt] = nxt == adj[cur][0] ? top[cur] : nxt;
        dep[nxt] = dep[cur] + (nxt != adj[cur][0]);
        hld(nxt);
    }
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) swap(a,b);
        a = par[top[a]];
    }
    return pre[a] < pre[b] ? a : b;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);
    top[1] = 1;
    hld(1);

    int m; cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        cout<<lca(a,b)<<'\n';
    }
    return 0;
}