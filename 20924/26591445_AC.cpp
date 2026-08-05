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

vector<pi> adj[200200];
int res1,res2;


void dfs(int cur, int D, bool flag, int p=-1) {
    int chd = sz(adj[cur]) - (p == -1 ? 0 : 1);
    if (!flag) {
        if (chd != 1) {
            flag = true;
            res1 = D;
            D = 0;
        }
    }
    for (auto &[nxt, d] : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, D+d, flag, cur);
    }
    if (flag) {
        res2 = max(res2, D);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,root; cin>>n>>root;
    for (int i=1; i<n; i++) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(mp(b,c));
        adj[b].pb(mp(a,c));
    }
    dfs(root, 0, false);
    cout<<res1<<' '<<res2<<'\n';
    return 0;
}