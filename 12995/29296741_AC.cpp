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

const int mod = int(1e9) + 7;

int n,k;
int dp[55][55];
vector<int> adj[55];

void dfs(int cur, int p=-1) {
    dp[cur][1] = 1;
    int x = 1;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur);
        int nx = x;
        for (int i=x; i; i--) {
            for (int j=1;; j++) {
                if (dp[nxt][j] == 0) break;
                nx = max(nx, i+j);
                dp[cur][i+j] += dp[cur][i] * dp[nxt][j] % mod;
                if (dp[cur][i+j] >= mod) dp[cur][i+j] -= mod;
            }
        }
        x = nx;
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n>>k;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);
    int res = dp[1][k];
    for (int i=2; i<=n; i++) {
        res += dp[i][k];
        if (res >= mod) res -= mod;
    }
    cout<<res<<'\n';

    return 0;
}