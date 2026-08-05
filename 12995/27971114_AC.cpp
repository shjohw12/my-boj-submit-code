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
const int mod = 1e9+7;

int n,k;
vector<int> adj[55];
int dp[55][55][55];
int chd[55];
int sub[55];

void dfs(int cur, int p=-1) {
    dp[cur][0][1] = 1;
    sub[cur] = 1;
    int sz = 0;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur);
        sub[cur] += sub[nxt];
        ++sz;
        for (int cnt=1; cnt<=sub[cur]; cnt++) {
            for (int curcnt=1; curcnt<=cnt; curcnt++) {
                dp[cur][sz][cnt] += dp[cur][sz-1][curcnt]*(cnt==curcnt ? 1 : dp[nxt][chd[nxt]][cnt-curcnt])%mod;
                if (dp[cur][sz][cnt] >= mod) dp[cur][sz][cnt] -= mod;
            }
            // printf("dp[%lld][%lld][%lld] : %lld\n",cur,j,cnt, dp[cur][][cnt]);
        }
    }
    chd[cur] = sz;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>k;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    dfs(1);
    int res = 0;
    for (int i=1; i<=n; i++) {
        res += dp[i][chd[i]][k];
        if (res >= mod) res -= mod;
    }
    cout<<res<<'\n';
    return 0;
}