#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int V[200200];
vector<pi> adj[200200];
int dp[200200];
int chd[200200];
vector<bool> visited(200200);

int dfs(int cur) {
    if (dp[cur] != -1) return dp[cur];
    visited[cur] = 1;
    int &ret = dp[cur];
    ret = 0;
    chd[cur] = -1;
    for (auto &[nxt, cost] : adj[cur]) {
        if (visited[nxt]) continue;
        if (dfs(nxt) + V[nxt] - cost > ret) {
            ret = dfs(nxt) + V[nxt] - cost;
            chd[cur] = nxt;
        }
    }
    visited[cur] = 0;
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int TC; cin>>TC;
    int n,m;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>m;
        for (int i=1; i<=n; i++) cin>>V[i];
        for (int i=1; i<=n; i++) adj[i].clear();
        while (m--) {
            int st,en,cost; cin>>st>>en>>cost;
            adj[st].pb(pi(en,cost));
        }
        memset(dp, -1, sizeof(int)*(n+5));
        cout<<dfs(1)+V[1]<<' ';
        vector<int> res;
        res.pb(1);
        while (chd[res.back()] != -1) {
            res.pb(chd[res.back()]);
        }
        cout<<sz(res)<<'\n';
        for (auto &i : res) cout<<i<<' ';
        cout<<'\n';
    }
    return 0;
}