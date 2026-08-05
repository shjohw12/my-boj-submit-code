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

vector<int> adj[100100];
map<pi,int> ma;
int res[100100];

void dfs(int cur, int lv, int p=-1) {
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        int idx = ma[pi(min(cur,nxt), max(cur,nxt))];
        res[abs(idx)] = lv&1;
        if (idx < 0) res[-idx] ^= 1;
        dfs(nxt, lv+1, cur);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b);
        adj[b].pb(a);
        ma[pi(min(a,b), max(a,b))] = i*(a>b ? -1 : 1);
    }
    dfs(1,0);
    for (int i=1; i<n; i++) cout<<res[i]<<'\n';
    return 0;
}