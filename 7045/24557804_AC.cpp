#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

vector<int> adj[10010];
int dp[10010];
int par[10010];

int dfs(int cur) {
    int ret = 1;
    for (auto &nxt : adj[cur]) {
        if (nxt == par[cur]) continue;
        par[nxt] = cur;
        ret += dfs(nxt);
    }
    return dp[cur] = ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    dfs(1);
    vector<int> res;
    for (int i=1; i<=n; i++) {
        if (dp[1]-dp[i] > n/2) continue;
        bool flag = true;
        for (auto &nxt : adj[i]) {
            if (nxt == par[i]) continue;
            if (dp[nxt] > n/2) {
                flag = false;
                break;
            }
        }
        if (flag) res.pb(i);
    }
    if (!zmrl(res)) cout<<"NONE\n";
    else {
        for (auto &a : res) cout<<a<<'\n';
    }
    return 0;
}