#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 4100;
const int mod = int(1e9) + 7;

vector<int> dp[N];
vector<int> mn[N];
vector<int> adj[N];
int sub[N];

void dfs(int cur, int par = -1) {
    dp[cur].resize(2);
    mn[cur].resize(2, inf);

    dp[cur][1] = sub[cur] = 1; mn[cur][1] = 0;

    for (auto nxt : adj[cur]) {
        if (nxt == par) continue;
        dfs(nxt, cur);

        vector<int> dp_nxt(sub[cur] + sub[nxt] + 1);
        vector<int> mn_nxt(sub[cur] + sub[nxt] + 1, inf);

        for (int i=1; i<=sub[cur]; i++) {
            if (dp[cur][i] == 0) continue;

            for (int j=0; j<=sub[nxt]; j++) {
                if (j != 0 && dp[nxt][j] == 0) continue;

                if (j == 0) {
                    for (int k=1; k<=sub[nxt]; k<<=1) {
                        if (mn_nxt[i] > mn[cur][i] + mn[nxt][k] + 1) {
                            dp_nxt[i] = ll(dp[cur][i]) * dp[nxt][k] % mod;
                            mn_nxt[i] = mn[cur][i] + mn[nxt][k] + 1;
                        }
                        else if (mn_nxt[i] == mn[cur][i] + mn[nxt][k] + 1) {
                            dp_nxt[i] += ll(dp[cur][i]) * dp[nxt][k] % mod;
                            if (dp_nxt[i] >= mod) dp_nxt[i] -= mod;
                        }
                    }
                }
                else {
                    if (mn_nxt[i+j] > mn[cur][i] + mn[nxt][j]) {
                        dp_nxt[i+j] = ll(dp[cur][i]) * dp[nxt][j] % mod;
                        mn_nxt[i+j] = mn[cur][i] + mn[nxt][j];
                    }
                    else if (mn_nxt[i+j] == mn[cur][i] + mn[nxt][j]) {
                        dp_nxt[i+j] += ll(dp[cur][i]) * dp[nxt][j] % mod;
                        if (dp_nxt[i+j] >= mod) dp_nxt[i+j] -= mod;
                    }
                }
            }
        }

        swap(dp[cur], dp_nxt);
        swap(mn[cur], mn_nxt);
        sub[cur] += sub[nxt];
    }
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

    int res = 0;
    int chk = inf;

    for (int i=1; i<=n; i<<=1) {
        chk = min(chk, mn[1][i]);
    }

    for (int i=1; i<=n; i<<=1) {
        if (mn[1][i] == chk) {
            res += dp[1][i];
            if (res >= mod) res -= mod;
        }
    }

    cout<<res<<'\n';

    return 0;
}