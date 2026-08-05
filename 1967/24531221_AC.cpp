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

vector<pii> adj[10010];
int d,t;

void dfs(int cur, int par, int w) {
    if (w > d) {
        d = w;
        t = cur;
    }
    for (auto &nxt : adj[cur]) {
        if (nxt.fi == par) continue;
        dfs(nxt.fi, cur, w+nxt.se);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(mp(b,c));
        adj[b].pb(mp(a,c));
    }
    dfs(1, 0, 0);
    dfs(t, 0, 0);
    cout<<d<<'\n';
    return 0;
}