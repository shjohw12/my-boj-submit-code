#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int A[10010];
vector<int> adj[10010];
int dp[10010][2];
vector<int> res;

void dfs(int cur, int p) {
    dp[cur][0] = A[cur];

    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur);
    }

    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dp[cur][0] += dp[nxt][1];
        dp[cur][1] += max(dp[nxt][0], dp[nxt][1]);
    }
}

void dfs2(int cur, int p, bool down) {
    if (!down) res.pb(cur);
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dfs2(nxt, cur, down ? (dp[nxt][1]>dp[nxt][0]?1:0) : 1);
    }

}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfs(1,0);
    cout<<max(dp[1][1], dp[1][0]) << '\n';
    dfs2(1, 0, dp[1][1]>dp[1][0]?true:false);
    sort(ahen(res));
    for (auto &cur: res) {
        cout<<cur<<' ';
    }
    cout<<'\n';
    return 0;
}