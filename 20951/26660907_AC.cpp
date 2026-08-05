#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

vector<int> adj[100100];
int dp[100100][8];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    for (int i=1; i<=n; i++) dp[i][0] = 1;
    for (int j=1; j<=7; j++) {
        for (int i=1; i<=n; i++) {
            for (auto &nxt : adj[i]) {
                dp[i][j] += dp[nxt][j-1];
                if (dp[i][j] >= mod) dp[i][j] -= mod;
            }
        }
    }
    int res = dp[1][7];
    for (int i=2; i<=n; i++) {
        res += dp[i][7];
        if (res >= mod) res -= mod;
    }
    cout<<res<<'\n';
    return 0;
}