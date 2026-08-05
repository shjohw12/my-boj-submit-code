#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[100100];
// i를 거치는
int dp1[100100];
// i에서 끝나는
int dp2[100100];

const int mod = int(1e9) + 7;


void dfs(int cur, int p = -1) {
    for (auto [w, nxt] : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur);
        dp1[cur] += (1 + dp2[nxt]) * w % mod * dp2[cur] % mod;
        if (dp1[cur] >= mod) dp1[cur] -= mod;

        dp2[cur] += (1 + dp2[nxt]) * w % mod;
        if (dp2[cur] >= mod) dp2[cur] -= mod;
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int tt=n-1; tt; tt--) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(pi(w, b));
        adj[b].push_back(pi(w, a));
    }

    dfs(1);

    int res = 0;
    for (int i=1; i<=n; i++) {
        res += dp1[i] + dp2[i];
        res %= mod;
    }

    cout<<res<<'\n';

    return 0;
}