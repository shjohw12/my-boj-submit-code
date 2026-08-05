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

int n,k;
vector<pi> adj[200200];
int sub[200200];
bool vis[200200];
int res = inf;

int prv_map[1001001];
map<int,int> cur_map;


void getsub(int cur, int par=-1) {
    sub[cur] = 1;
    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == par || vis[nxt]) continue;
        getsub(nxt, cur);
    }
}

int getcent(int cur, int cap, int par=-1) {
    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == par || vis[nxt]) continue;
        if (sub[nxt]*2 > cap) return getcent(nxt, cap, cur);
    }
    return cur;
}

void dfs(int cur, int len, int dep, int par=-1) {
    auto it = cur_map.find(len);
    if (it == cur_map.end()) cur_map[len] = dep;
    else {
        it->y = min(it->y, dep);
    }

    if (len <= k) {
        res = min(res, prv_map[k-len] + dep);
    }

    sub[cur] = 1;
    for (auto &[w,nxt] : adj[cur]) {
        if (nxt == par || vis[nxt]) continue;
        dfs(nxt, len+w, dep+1, cur);
        sub[cur] += sub[nxt];
    }
}

void solve(int cur, int cap) {
    getsub(cur);
    int cent = getcent(cur, cap);

    memset(prv_map, 0x3f, sizeof prv_map);
    prv_map[0] = 0;

    for (auto &[w,nxt] : adj[cent]) {
        if (vis[nxt]) continue;
        cur_map.clear();
        dfs(nxt, w, 1, cent);
        for (auto &[x,y] : cur_map) {
            prv_map[x] = min(prv_map[x], y);
        }
    }

    vis[cent] = 1;

    for (auto &[w,nxt] : adj[cent]) {
        if (vis[nxt]) continue;
        solve(nxt, sub[nxt]);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n>>k;
    for (int i=1; i<n; i++) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(pi(w, b));
        adj[b].push_back(pi(w, a));
    }

    solve(1,n);

    cout<<res<<'\n';
    return 0;
}