#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
vector<pi> adj[10010];
int sub[10010];
int dist[10010];
int res;

void dfs(int cur, int p=-1) {
    sub[cur] = 1;
    dist[cur] = 0;
    for (auto &[nxt, w] : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur);
        sub[cur] += sub[nxt];
        dist[cur] += dist[nxt] + sub[nxt]*w;
    }
}

void dfs2(int cur, int curd, int p=-1) {
    res = min(res, curd);
    for (auto &[nxt, w] : adj[cur]) {
        if (nxt == p) continue;
        dfs2(nxt, curd + w*(n-2*sub[nxt]), cur);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    while (1) {
        cin>>n;
        if (n==0) break;
        for (int i=0; i<n; i++) adj[i].clear();
        for (int i=1; i<n; i++) {
            int a,b,w; cin>>a>>b>>w;
            adj[a].pb(pi(b, w));
            adj[b].pb(pi(a, w));
        }
        dfs(0);
        res = inf;
        dfs2(0, dist[0]);
        cout<<res<<'\n';
    }

    return 0;
}