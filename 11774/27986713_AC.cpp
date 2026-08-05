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

void dfs(int cur, bool lv, int p=-1) {
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        auto it = ma.find(pi(cur,nxt));
        if (it != ma.end()) {
            res[it->y] = lv&1;
        }
        else {
            it = ma.find(pi(nxt,cur));
            assert(it != ma.end());
            res[it->y] = ~lv&1;
        }
        dfs(nxt, lv^1, cur);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b);
        adj[b].pb(a);
        ma[pi(a,b)] = i;
    }
    dfs(1,0);
    for (int i=1; i<n; i++) cout<<res[i]<<'\n';
    return 0;
}