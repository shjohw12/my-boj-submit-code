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

vector<int> adj[100100];
int sub[100100], par[100100];

vector<int> chain[100100];
// 각 노드가 속한 체인의 깊이
int depth[100100];
// 각 노드의 <체인 번호, 체인 내 인덱스>
pi inv[100100];

void dfs(int cur) {
    sub[cur] = 1;
    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        dfs(nxt);
        sub[cur] += sub[nxt];
    }
}

void hld(int cur) {

    inv[cur].y = sz(chain[inv[cur].x]);
    chain[inv[cur].x].push_back(cur);

    int heavy = -1;
    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        if (heavy == -1 || sub[nxt] > sub[heavy]) {
            heavy = nxt;
        }
    }

    if (~heavy) {
        depth[heavy] = depth[cur];
        inv[heavy].x = inv[cur].x;
        hld(heavy);
    }

    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur] || nxt == heavy) continue;
        depth[nxt] = depth[cur] + 1;
        inv[nxt].x = nxt;
        hld(nxt);
    }
}

int lca(int a, int b) {
    while (inv[a].x != inv[b].x) {
        if (depth[a] > depth[b]) {
            a = par[inv[a].x];
        }
        else {
            b = par[inv[b].x];
        }
    }
    return inv[a].y < inv[b].y ? a : b;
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
    hld(1);
    int m; cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        cout<<lca(a,b)<<'\n';
    }
    return 0;
}